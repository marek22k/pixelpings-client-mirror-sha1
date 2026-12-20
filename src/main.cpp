// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include <boost/asio.hpp>
#include <boost/log/trivial.hpp>
#include <boost/version.hpp>
#include <Magick++.h>
#include "configuration.hpp"
#include "image.hpp"
#include "ip_address_builder.hpp"
#include "pixelpings_client.hpp"

int main(int argc, char * argv[]) // NOLINT(bugprone-exception-escape)
{
    try
    {
        const auto args = std::span(argv, static_cast<std::size_t>(argc));
        Magick::InitializeMagick(args.at(0));

        const pixelpingsclient::Configuration config(args);

        const auto server_prefix =
            boost::asio::ip::make_network_v6(config.get_server_prefix())
                .canonical();
        const auto path_to_image = config.get_path_to_image();
        const auto rate_limit = config.get_rate_limit();
        const auto loop = config.get_loop();
        const auto sequential = config.get_sequential();
        const auto offset =
            std::make_tuple(config.get_offset_x(), config.get_offset_y());

        if (rate_limit == 0)
        {
            throw std::invalid_argument("rate-limit is zero.");
        }

        if (server_prefix.prefix_length() != 64)
        {
            throw std::invalid_argument("Prefix is not a /64.");
        }

        BOOST_LOG_TRIVIAL(info)
            << "Boost version (compile time): " << (BOOST_VERSION / 100'000)
            << "." << (BOOST_VERSION / 100 % 1000) << "."
            << (BOOST_VERSION % 100);

        const pixelpingsclient::Image image(path_to_image);

        const pixelpingsclient::IPAddressBuilder iab(
            image, server_prefix, offset);

        boost::asio::io_context io(
            boost::asio::config_from_string("scheduler.concurrency_hint=1"));

        const std::function<void(boost::system::error_code)>
            error_handler_exit = [](boost::system::error_code)
        {
            throw std::runtime_error("Fatal error");
        };

        const std::function<void(boost::system::error_code)>
            error_handler_noexit = [](boost::system::error_code)
        {
            BOOST_LOG_TRIVIAL(info) << "Error, ignoring and continue.";
        };
        pixelpingsclient::PixelpingsClient ppc(io.get_executor(),
                                               iab,
                                               rate_limit,
                                               loop,
                                               sequential,
                                               error_handler_noexit,
                                               error_handler_exit);

        BOOST_LOG_TRIVIAL(info) << "Start image transmission.";
        ppc.ping();

        io.run();
    }
    catch (const boost::system::system_error& e)
    {
        BOOST_LOG_TRIVIAL(fatal)
            << "Boost system error: " << e.what() << std::endl
            << "Exit program.";
        std::exit(EXIT_FAILURE); // NOLINT(concurrency-mt-unsafe)
    }
    catch (const std::exception& e)
    {
        BOOST_LOG_TRIVIAL(fatal) << "Error: " << e.what() << std::endl
                                 << "Exit program.";
        std::exit(EXIT_FAILURE); // NOLINT(concurrency-mt-unsafe)
    }
    catch (...)
    {
        BOOST_LOG_TRIVIAL(fatal) << "Unknown error caught." << std::endl
                                 << "Exit program.";
        std::exit(EXIT_FAILURE); // NOLINT(concurrency-mt-unsafe)
    }
    return EXIT_SUCCESS;
}
