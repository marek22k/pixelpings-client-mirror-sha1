// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef INVARIANT_HPP
#define INVARIANT_HPP

#ifdef INVARIANT_VALIDATION

    #include <stdexcept>

class InvariantException : public std::runtime_error
{
    public:
        explicit InvariantException(const std::string& message) :
            std::runtime_error(message)
        {
        }
};

    #define INVARIANT(statement)                      \
        do                                            \
        {                                             \
            if (!(statement)) [[unlikely]]            \
            {                                         \
                throw InvariantException(#statement); \
            }                                         \
        } while (false)

#else

    #define INVARIANT(statement) [[assume(statement)]]

#endif

#endif
