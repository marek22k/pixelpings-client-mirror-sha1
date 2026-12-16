// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "pixelpings_client.hpp"

pixelpingsclient::PixelpingsClient::PixelpingsClient(
    const boost::asio::any_io_executor ex,
    const IPAddressBuilder iba,
    uint32_t rate_limit,
    bool loop,
    std::function<void(boost::system::error_code)> ping_error_handler,
    std::function<void(boost::system::error_code)> timer_error_handler) :
    _owp(ex, ping_error_handler),
    _iba(iba),
    _timer_error_handler(std::move(timer_error_handler)),
    _ex(ex),
    _timer(ex),
    _rate(boost::asio::chrono::nanoseconds(boost::asio::chrono::seconds(1)) / rate_limit),
    _loop(loop),
    _pixel_counter(0)
{
}

void pixelpingsclient::PixelpingsClient::ping()
{
    boost::asio::post(this->_ex,
                      [this]
                      {
                          this->tick();
                      });
}

void pixelpingsclient::PixelpingsClient::tick()
{
    BOOST_LOG_TRIVIAL(trace) << "tick()";
    this->_timer.expires_after(this->_rate);
    const auto addresses = this->_iba.get_addresses();
    this->_owp.send_ping(addresses.at(this->_pixel_counter));
    this->_pixel_counter++;

    if (this->has_transmitted_image_this_round()) [[unlikely]]
    {
        BOOST_LOG_TRIVIAL(info) << "The image was transmitted.";
        /* image was transmitted one time */
        if (this->_loop)
        {
            BOOST_LOG_TRIVIAL(debug) << "Retransmit image.";
            this->_pixel_counter = 0;
        }
        else
        {
            this->_timer.cancel();
            return;
        }
    }

    this->_timer.async_wait(
        [this](const boost::system::error_code& ec)
        {
            if (ec) [[unlikely]]
            {
                BOOST_LOG_TRIVIAL(fatal) << "Failed to schedule timer.";
                this->_timer_error_handler(ec);
            }
            else [[likely]]
            {
                this->tick();
            }
        });
}

bool pixelpingsclient::PixelpingsClient::has_transmitted_image_this_round()
    const noexcept
{
    return this->_pixel_counter >= this->_iba.get_addresses().size();
}
