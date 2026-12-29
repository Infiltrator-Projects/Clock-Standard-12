// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include "clock.hpp"
#include "periods.hpp"
#include <array>
#include <cstddef>
#include <span>

namespace clock12 {

inline constexpr auto digits = [] {
    std::array<std::array<char, 2>, 60> pairs{};
    for (unsigned n = 0; n < pairs.size(); ++n)
        pairs[n] = {static_cast<char>('0' + n / 10), static_cast<char>('0' + n % 10)};
    return pairs;
}();

// All sizes are byte counts. Resolve every input and check the final count
// before the first caller-visible store. No truncated UTF-8 or partial length
// is possible. Prefixes touch the digits in horizontal mode.
[[nodiscard]] constexpr bool format(Face f, Periods pair, bool seconds, bool vertical,
                                    std::span<char> out, std::size_t *length) noexcept
{
    const auto marker = f.pm ? pair.pm : pair.am;
    const bool gap = vertical || !pair.leading;
    const std::size_t bytes = (f.hour >= 10 ? 5U : 4U) + (seconds ? 3U : 0U)
                            + marker.size() + (gap ? 1U : 0U);
    if (bytes >= out.size()) return false;

    const char field = vertical ? '\n' : ':';
    char *p = out.data();
    if (pair.leading) {
        for (char c : marker) *p++ = c;
        if (vertical) *p++ = '\n';
    }
    if (f.hour >= 10) *p++ = '1';
    *p++ = digits[f.hour][1];
    *p++ = field;
    *p++ = digits[f.minute][0];
    *p++ = digits[f.minute][1];
    if (seconds) {
        *p++ = field;
        *p++ = digits[f.second][0];
        *p++ = digits[f.second][1];
    }
    if (!pair.leading) {
        *p++ = vertical ? '\n' : ' ';
        for (char c : marker) *p++ = c;
    }
    *p = '\0';
    if (length) *length = bytes;
    return true;
}

} // namespace clock12
