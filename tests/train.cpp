// SPDX-License-Identifier: GPL-3.0-or-later
// Instrument only the disposable trainer. The provider is recompiled at the
// same object path for feedback, and linked without the profiling runtime.
#include <infiltratr/temporal_clock_resource.h>
#include <cstdio>
#include <cstdint>

extern "C" const InfiltratrTemporalClockProvider *infiltratr_temporal_clock_provider_v1() noexcept;

int main()
{
    const auto *p = infiltratr_temporal_clock_provider_v1();
    constexpr const char *languages[]{nullptr, "en_AU", "en_US", "en_GB", "de_DE",
                                      "ar_EG", "ja_JP", "zh_CN", "el_GR", "es_ES",
                                      "hi_IN", "tr_TR", "ko_KR", "nan_TW@latin", "C"};
    constexpr int offsets[]{-43200, 0, 19800, 36000, 39600, 50400, -37};
    char buf[256]{};
    unsigned sum = 0;
    for (int i = 0; i < 86400; ++i) {
        const std::int64_t t = (i - 43200) * INT64_C(1000001);
        const auto offset = offsets[i % 7];
        std::uint32_t delay{};
        std::size_t n{};
        if (!p->format(p, languages[i % 15], t, offset, i & 1, i & 2, 0, 0, buf, sizeof buf, &n)
            || !n || n >= sizeof buf || buf[n] ||
            !p->next_tick(p, t, offset, i & 1, 0, 0, &delay) || !delay || delay > 60000)
            return 1;
        sum += static_cast<unsigned>(n) + delay;
    }
    std::printf("PGO training passed 172800 real callback calls, checksum %u\n", sum);
}
