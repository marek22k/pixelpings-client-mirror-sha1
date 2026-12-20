// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef PIXELPINGS_CLIENT
#define PIXELPINGS_CLIENT

#include <functional>
#include <boost/asio.hpp>
#include "ip_address_builder.hpp"
#include "one_way_pinger.hpp"

namespace pixelpingsclient
{
    class PixelpingsClient
    {
        public:
            explicit PixelpingsClient(
                const boost::asio::any_io_executor& ex,
                IPAddressBuilder iba,
                uint32_t rate_limit,
                bool loop,
                bool sequential,
                std::function<void(boost::system::error_code)>
                    _ping_error_handler,
                std::function<void(boost::system::error_code)>
                    _timer_error_handler);
            void ping();

        private:
            [[nodiscard]] bool
                has_transmitted_image_this_round() const noexcept;
            void start_round();
            void tick();

            IPAddressBuilder _iba;
            OneWayPinger _owp;
            std::function<void(boost::system::error_code)> _timer_error_handler;
            boost::asio::any_io_executor _ex;
            boost::asio::steady_timer _timer;
            boost::asio::chrono::nanoseconds _rate;
            std::size_t _pixel_counter;
            bool _loop;
            bool _sequential;
            bool _running;
    };
} // namespace pixelpingsclient

#endif
