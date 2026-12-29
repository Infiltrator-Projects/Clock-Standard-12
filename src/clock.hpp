// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <cstdint>
#include <infiltratr/temporal.h>

namespace clock12 {

// Common reduces the instant and the supplied civil offset separately.
// Adding offset * 1'000'000 directly to an extreme instant could overflow.
[[nodiscard]] inline std::uint64_t local_phase(std::int64_t us,
                                                std::int32_t offset) noexcept
{
    return static_cast<std::uint64_t>(
        infiltratr_temporal_local_microseconds_of_day(us, offset));
}

struct Face {
    unsigned hour;
    unsigned minute;
    unsigned second;
    bool pm;
};

[[nodiscard]] constexpr Face face(std::uint64_t phase) noexcept
{
    const auto whole = static_cast<unsigned>(phase / 1'000'000);
    const auto h = whole / 3600;
    return {1 + (h + 11) % 12, whole / 60 % 60, whole % 60, h >= 12};
}

// For an integral interval, ceil(interval - elapsed) = interval - floor(elapsed).
// The result is in [1, interval], including a full interval at a boundary.
// Phase must be nonnegative and reduced to at most one local day.
[[nodiscard]] constexpr std::uint32_t delay_ms(std::uint64_t phase,
                                               bool seconds) noexcept
{
    const std::uint32_t interval = seconds ? 1000 : 60'000;
    return interval - static_cast<std::uint32_t>(phase / 1000) % interval;
}

// Whole-second offsets preserve second boundaries. A whole-minute offset
// also preserves minute boundaries. Only historical sub-minute offsets
// require the full local-day conversion when the display hides seconds.
[[nodiscard]] inline std::uint32_t next_tick(std::int64_t us, std::int32_t offset,
                                             bool seconds) noexcept
{
    if (!seconds && offset % 60 != 0) return delay_ms(local_phase(us, offset), false);
    const auto remainder = seconds ? us % 1'000'000 : us % 60'000'000;
    const auto phase = remainder < 0 ? remainder + (seconds ? 1'000'000 : 60'000'000)
                                     : remainder;
    return (seconds ? 1000U : 60'000U) - static_cast<std::uint32_t>(phase) / 1000;
}

static_assert(face(0).hour == 12 && !face(0).pm);
static_assert(face(43'200'000'000).hour == 12 && face(43'200'000'000).pm);
static_assert(face(86'399'999'999).second == 59);
static_assert(delay_ms(59'999'999, false) == 1 && delay_ms(60'000'000, false) == 60'000);
static_assert(delay_ms(998'999, true) == 2 && delay_ms(999'000, true) == 1);

} // namespace clock12
