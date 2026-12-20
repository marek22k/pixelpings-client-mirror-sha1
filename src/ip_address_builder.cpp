// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "ip_address_builder.hpp"

pixelpingsclient::IPAddressBuilder::IPAddressBuilder(
    const Image& image,
    const boost::asio::ip::network_v6& server_prefix,
    std::tuple<std::size_t, std::size_t> offset) :
    _rng(std::random_device()())
{
    const safe_size w = image.get_width();
    const safe_size h = image.get_height();

    const auto number_of_addresses = w * h;
    BOOST_LOG_TRIVIAL(trace) << "Number of addresses: " << number_of_addresses;
    this->_addresses.reserve(number_of_addresses);

    // Remove /XX
    const std::string unedited_server_prefix = server_prefix.to_string();
    auto slash_pos = unedited_server_prefix.rfind('/');
    INVARIANT(slash_pos != std::string::npos);
    INVARIANT(slash_pos > 2);

    // Remove all : at the end
    if (unedited_server_prefix.rfind("::") == slash_pos - 2)
    {
        BOOST_LOG_TRIVIAL(trace) << "Remove double colon.";
        slash_pos -= 2;
    }
    else if (unedited_server_prefix.rfind(':') == slash_pos - 1)
    {
        BOOST_LOG_TRIVIAL(trace) << "Remove one colon.";
        slash_pos -= 1;
    }

    const std::string server_prefix_string =
        unedited_server_prefix.substr(0, slash_pos);

    const safe_size offset_x = std::get<0>(offset);
    const safe_size offset_y = std::get<1>(offset);
    for (safe_size y = 0; y < image.get_height(); y++)
    {
        for (safe_size x = 0; x < image.get_width(); x++)
        {
            const auto pixel = image.get_pixel(std::make_tuple(x, y));
            const std::string ip = std::format(
                "{}:{}:{}:{:02x}{:02x}:{:02x}00",
                server_prefix_string,
                boost::safe_numerics::base_value(
                    x +
                    offset_x), // see
                               // https://github.com/boostorg/safe_numerics/issues/146
                boost::safe_numerics::base_value(y + offset_y),
                std::get<0>(pixel),
                std::get<1>(pixel),
                std::get<2>(pixel));
            this->_addresses.push_back(boost::asio::ip::make_address_v6(ip));
        }
    }
}

void pixelpingsclient::IPAddressBuilder::shuffle()
{
    std::ranges::shuffle(this->_addresses, this->_rng);
}

const std::vector<boost::asio::ip::address_v6>&
    pixelpingsclient::IPAddressBuilder::get_addresses() const noexcept
{
    return this->_addresses;
}
