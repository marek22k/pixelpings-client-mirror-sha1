// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "one_way_pinger.hpp"

pixelpingsclient::OneWayPinger::OneWayPinger(
    const boost::asio::any_io_executor& ex,
    std::function<void(boost::system::error_code)> error_handler) :
    _error_handler(std::move(error_handler)),
    _socket(ex, boost::asio::ip::icmp::v6())
{
    this->_socket.set_option(boost::asio::socket_base::receive_buffer_size(0));
}

void pixelpingsclient::OneWayPinger::send_ping(
    const boost::asio::ip::address_v6& address)
{
    std::array<std::byte, 8> request{};

    request.at(0) = std::byte{boost::endian::native_to_big(
        static_cast<std::uint8_t>(128U /* echo request */))}; /* type */
    request.at(1) = std::byte{
        boost::endian::native_to_big(static_cast<std::uint8_t>(0U))}; /* code */

    const auto two_zeros = NetworkSerialization::to_byte_array(
        boost::endian::native_to_big(static_cast<std::uint16_t>(0U)));
    static_assert(two_zeros.size() == 2);

    /* checksum */
    std::copy_n(
        two_zeros.begin(), two_zeros.size(), std::next(request.begin(), 2));

    /* identifier */
    const auto identifier = NetworkSerialization::to_byte_array(
        boost::endian::native_to_big(this->_identifier_generator.generate()));
    static_assert(identifier.size() == 2);
    std::copy_n(
        identifier.begin(), identifier.size(), std::next(request.begin(), 4));

    /* sequence */
    std::copy_n(
        two_zeros.begin(), two_zeros.size(), std::next(request.begin(), 6));

    const boost::asio::ip::icmp::endpoint endpoint(address, 0);
    const auto sdata =
        std::make_shared<const std::array<std::byte, 8>>(request);

    BOOST_LOG_TRIVIAL(trace) << "Send ICMPv6 packet to " << endpoint << ".";
    _socket.async_send_to(
        boost::asio::buffer(*sdata),
        endpoint,
        [this, sdata](const boost::system::error_code ec,
                      [[maybe_unused]] const std::size_t bytes_transferred)
        {
            if (ec) [[unlikely]]
            {
                BOOST_LOG_TRIVIAL(fatal)
                    << "Failed to send packet: " << ec.message();
                this->_error_handler(ec);
            }
            else [[likely]]
            {
                BOOST_LOG_TRIVIAL(trace) << "Packet sendet.";
            }
        });
}
