// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef ONE_WAY_PINGER
#define ONE_WAY_PINGER

#include <algorithm>
#include <functional>
#include <iterator>
#include <cstddef>
#include <cstdint>
#include <boost/asio.hpp>
#include <boost/endian.hpp>
#include <boost/log/trivial.hpp>
#include "network_serialization.hpp"
#include "randomgenerator.hpp"

namespace pixelpingsclient
{
    class OneWayPinger
    {
        public:
            explicit OneWayPinger(
                const boost::asio::any_io_executor& ex,
                std::function<void(boost::system::error_code)> error_handler);
            void send_ping(const boost::asio::ip::address_v6& address);

        private:
            std::function<void(boost::system::error_code)> _error_handler;
            boost::asio::ip::icmp::socket _socket;
            RandomGenerator<uint16_t> _identifier_generator;
    };
} // namespace pixelpingsclient

#endif
