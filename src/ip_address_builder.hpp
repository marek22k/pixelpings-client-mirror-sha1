// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef IP_ADRESS_BUILDER
#define IP_ADRESS_BUILDER

#include <algorithm>
#include <format>
#include <random>
#include <tuple>
#include <boost/asio.hpp>
#include <boost/log/trivial.hpp>
#include "image.hpp"
#include "safe_size.hpp"

namespace pixelpingsclient
{
    class IPAddressBuilder
    {
        public:
            explicit IPAddressBuilder(
                const Image& image,
                const boost::asio::ip::network_v6& server_prefix,
                std::tuple<std::size_t, std::size_t> offset);
            void shuffle();
            [[nodiscard]] const std::vector<boost::asio::ip::address_v6>&
                get_addresses() const noexcept;

        private:
            std::default_random_engine _rng;
            std::vector<boost::asio::ip::address_v6> _addresses;
    };
} // namespace pixelpingsclient

#endif
