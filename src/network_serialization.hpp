// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef NETWORK_SERIALIZATION
#define NETWORK_SERIALIZATION

#include <algorithm>
#include <array>
#include <bit>
#include <cstdint>

namespace NetworkSerialization
{
    template<typename T>
    [[gnu::const]] constexpr std::array<std::byte, sizeof(T)>
        to_byte_array(const T i)
        requires(std::is_trivially_copyable_v<T>)
    {
        return std::bit_cast<std::array<std::byte, sizeof(T)>>(i);
    }
} // namespace NetworkSerialization

#endif
