// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef RANDOMGENERATOR_HPP
#define RANDOMGENERATOR_HPP

#include <limits>
#include <random>
#include <type_traits>
#include <cstddef>

template<typename T>
    requires(std::is_integral_v<T>)
class RandomGenerator
{
    public:
        explicit RandomGenerator(T max = std::numeric_limits<T>::max(),
                                 T min = std::numeric_limits<T>::min()) noexcept
            :
            _rng(std::random_device()()),
            _distribution(min, max)
        {
        }

        [[nodiscard]] T generate() noexcept
        {
            return this->_distribution(this->_rng);
        }

    private:
        std::default_random_engine _rng;
        std::uniform_int_distribution<T> _distribution;
};

#endif
