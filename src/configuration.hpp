// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef CONFIGURATION_HPP
#define CONFIGURATION_HPP

#include <iostream>
#include <span>
#include <string>
#include <cstdint>
#include <cstdlib>
#include <boost/log/core.hpp>
#include <boost/log/expressions.hpp>
#include <boost/log/trivial.hpp>
#include <boost/program_options.hpp>

namespace pixelpingsclient
{
    class Configuration
    {
        public:
            explicit Configuration(const std::span<char *> args);

            [[nodiscard]] bool get_help() const noexcept;
            [[nodiscard]] boost::log::trivial::severity_level
                get_log_level() const noexcept;
            [[nodiscard]] std::string get_path_to_image() const noexcept;
            [[nodiscard]] std::string get_server_prefix() const noexcept;
            [[nodiscard]] uint32_t get_rate_limit() const noexcept;
            [[nodiscard]] bool get_loop() const noexcept;
            [[nodiscard]] bool get_sequential() const noexcept;
            [[nodiscard]] std::size_t get_offset_x() const noexcept;
            [[nodiscard]] std::size_t get_offset_y() const noexcept;

            void apply_log_level() const;

        private:
            bool _help;
            boost::log::trivial::severity_level _log_level;
            std::string _path_to_image;
            std::string _server_prefix;
            uint32_t _rate_limit;
            bool _loop;
            bool _sequential;
            std::size_t _offset_x;
            std::size_t _offset_y;
    };
} // namespace pixelpingsclient

#endif
