// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef IMAGE_HPP
#define IMAGE_HPP

#include <string>
#include <tuple>
#include <cstddef>
#include <cstdint>
#include <boost/log/trivial.hpp>
#include <boost/safe_numerics/safe_integer.hpp>
#include <Magick++.h>
#include "invariant.hpp"
#include "safe_size.hpp"

namespace pixelpingsclient
{
    using pixel = std::tuple<std::uint8_t, std::uint8_t, std::uint8_t>;
    using position = std::tuple<std::size_t, std::size_t>;

    class Image
    {
        public:
            explicit Image(const std::string& path_to_image);
            [[nodiscard]] pixel get_pixel(const position pos) const;
            [[nodiscard]] std::size_t get_width() const noexcept;
            [[nodiscard]] std::size_t get_height() const noexcept;

        private:
            std::vector<std::uint8_t> _pixels;
            std::size_t _width;
            std::size_t _height;
    };
} // namespace pixelpingsclient

#endif
