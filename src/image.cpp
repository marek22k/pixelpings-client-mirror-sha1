// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#include "image.hpp"

pixelpingsclient::Image::Image(const std::string& path_to_image)
{
    Magick::Image mimage(path_to_image);

    const safe_size w = mimage.columns();
    const safe_size h = mimage.rows();

    this->_pixels.resize(w * h * 3);

    mimage.write(0, 0, w, h, "RGB", Magick::CharPixel, this->_pixels.data());

    this->_width = w;
    this->_height = h;
}

pixelpingsclient::pixel pixelpingsclient::Image::get_pixel(
    const pixelpingsclient::position pos) const
{
    INVARIANT(std::get<0>(pos) < this->_width);
    INVARIANT(std::get<1>(pos) < this->_height);
    const size_t pixel_number =
        3 * ((std::get<1>(pos) * this->_width) + std::get<0>(pos));

    BOOST_LOG_TRIVIAL(trace) << "get_pixal pixel_number: " << pixel_number;
    return std::make_tuple(this->_pixels.at(pixel_number + 0),
                           this->_pixels.at(pixel_number + 1),
                           this->_pixels.at(pixel_number + 2));
}

std::size_t pixelpingsclient::Image::get_width() const noexcept
{
    return this->_width;
}

std::size_t pixelpingsclient::Image::get_height() const noexcept
{
    return this->_height;
}
