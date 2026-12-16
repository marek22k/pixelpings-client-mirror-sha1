// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "configuration.hpp"

using namespace pixelpingsclient;

// NOLINTBEGIN(cppcoreguidelines-pro-type-member-init)
pixelpingsclient::Configuration::Configuration(const std::span<char *> args)
{
    boost::program_options::options_description options{"Configuration"};
    // clang-format off
    options.add_options()
      ("help", "Help screen")
#ifndef __clang__
      ("log-level", boost::program_options::value<boost::log::trivial::severity_level>(&this->_log_level)->default_value(boost::log::trivial::info), "Log level. Valid options are trace, debug, info, warning, error and fatal. Defaults to info.")
#endif
      ("image", boost::program_options::value<std::string>(&this->_path_to_image)->required(), "Path to the image to be transmitted. Required.")
      ("offset-x", boost::program_options::value<std::size_t>(&this->_offset_x)->default_value(0U), "X-offset by which the image should be sent to the server. Used to determine the position on the screen where the image should be drawn. Defaults to 0.")
      ("offset-y", boost::program_options::value<std::size_t>(&this->_offset_y)->default_value(0U), "Y-offset by which the image should be sent to the server. Used to determine the position on the screen where the image should be drawn. Defaults to 0.")
      ("server-prefix", boost::program_options::value<std::string>(&this->_server_prefix)->default_value("2001:678:ed0:1225::/64"), "Prefix of the Pixelpings server. Must be a /64 prefix. Defaults to 2001:678:ed0:1225::/64.")
      ("rate-limit", boost::program_options::value<uint32_t>(&this->_rate_limit)->default_value(100U), "Maximum number of pings per second. Defaults to 100.")
      ("loop", boost::program_options::bool_switch(&this->_loop), "By default, the image is sent to the Pixelpings server once. If this option is enabled, the image is sent repeatedly. Defaults to false.")
    ;
    // clang-format on

    boost::program_options::command_line_parser parser{
        static_cast<int>(args.size()), args.data()};
    parser.options(options).allow_unregistered().style(
        boost::program_options::command_line_style::allow_long |
        boost::program_options::command_line_style::allow_sticky |
        boost::program_options::command_line_style::long_allow_next);
    const boost::program_options::parsed_options parsed_options = parser.run();

    boost::program_options::variables_map vm;
    store(parsed_options, vm);

    this->_help = vm.contains("help");
    if (this->_help)
    {
        std::clog << "pixelpings-client" << std::endl
                  << std::endl
                  << "Usage: pixelpings-client [configuration]" << std::endl
                  << std::endl
                  << options << std::endl;
        std::exit(EXIT_SUCCESS); // NOLINT(concurrency-mt-unsafe)
    }

    notify(vm);

#ifdef __clang__
    boost::log::core::get()->set_filter(boost::log::trivial::severity >=
                                        boost::log::trivial::info);
#else
    boost::log::core::get()->set_filter(boost::log::trivial::severity >=
                                        this->_log_level);
#endif
}

// NOLINTEND(cppcoreguidelines-pro-type-member-init)

bool pixelpingsclient::Configuration::get_help() const noexcept
{
    return this->_help;
}

boost::log::trivial::severity_level
    pixelpingsclient::Configuration::get_log_level() const noexcept
{
    return this->_log_level;
}

std::string pixelpingsclient::Configuration::get_path_to_image() const noexcept
{
    return this->_path_to_image;
}

std::string pixelpingsclient::Configuration::get_server_prefix() const noexcept
{
    return this->_server_prefix;
}

uint32_t pixelpingsclient::Configuration::get_rate_limit() const noexcept
{
    return this->_rate_limit;
}

bool pixelpingsclient::Configuration::get_loop() const noexcept
{
    return this->_loop;
}

std::size_t pixelpingsclient::Configuration::get_offset_x() const noexcept
{
    return this->_offset_x;
}

std::size_t pixelpingsclient::Configuration::get_offset_y() const noexcept
{
    return this->_offset_y;
}
