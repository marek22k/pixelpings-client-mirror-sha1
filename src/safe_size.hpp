// SPDX-FileCopyrightText: Copyright (C) 2026 Marek Küthe <m.k@mk16.de>
//
// SPDX-License-Identifier: GPL-3.0-or-later

#ifndef SAFE_SIZE_HPP
#define SAFE_SIZE_HPP

namespace pixelpingsclient
{
    using safe_size = boost::safe_numerics::safe<std::size_t>;
}

#endif
