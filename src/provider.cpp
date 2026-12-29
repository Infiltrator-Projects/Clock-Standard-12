// SPDX-License-Identifier: GPL-3.0-or-later
#include "format.hpp"
#include <infiltratr/temporal_clock_resource.h>

namespace {
using Provider = InfiltratrTemporalClockProvider;
using Metadata = InfiltratrTemporalResourceMetadata;
inline constexpr char id[] = "standard-12";

// Match the Common v1 finite-coordinate precondition even for direct users.
// Neither coordinate participates in conventional civil time.
bool render(const Provider *self, const char *locale, std::int64_t us,
            std::int32_t offset, bool seconds, bool vertical, double lat, double lon,
            char *out, std::size_t capacity, std::size_t *length) noexcept
{
    if (!self || !out || !capacity || !__builtin_isfinite(lat) || !__builtin_isfinite(lon))
        return false;
    const auto value = clock12::face(clock12::local_phase(us, offset));
    return clock12::format(value, clock12::periods(locale), seconds, vertical,
                           {out, capacity}, length);
}

bool tick(const Provider *self, std::int64_t us, std::int32_t offset, bool seconds,
          double lat, double lon, std::uint32_t *milliseconds) noexcept
{
    if (!self || !milliseconds || !__builtin_isfinite(lat) || !__builtin_isfinite(lon))
        return false;
    *milliseconds = clock12::next_tick(us, offset, seconds);
    return true;
}

constexpr Metadata metadata{
    .struct_size = sizeof(Metadata),
    .abi_version = INFILTRATR_TEMPORAL_RESOURCE_METADATA_ABI,
    .kind = INFILTRATR_TEMPORAL_RESOURCE_CLOCK,
    .id = id, .name = "Standard 12-Hour Clock",
    .supports_seconds = true, .requires_latitude = false, .requires_longitude = false
};
constexpr Provider provider{
    .struct_size = sizeof(Provider),
    .abi_version = INFILTRATR_TEMPORAL_CLOCK_PROVIDER_ABI,
    .clock_id = id, .format = render, .next_tick = tick
};
} // namespace

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalResourceMetadata *infiltratr_temporal_resource_metadata_v1() noexcept
{
    return &metadata;
}

extern "C" [[gnu::visibility("default")]]
const InfiltratrTemporalClockProvider *infiltratr_temporal_clock_provider_v1() noexcept
{
    return &provider;
}
