// SPDX-License-Identifier: GPL-3.0-or-later
/* Run against a built or unpacked .so. This oracle uses the host civil-time
 * conversion and C-locale strftime, independent of Common's day arithmetic. */
#include <array>
#include <atomic>
#include <fstream>
#include <set>
#include <string>
#include <thread>
#include <vector>
#include <infiltratr/temporal_clock_resource.h>
#include <dlfcn.h>
#include <inttypes.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define REQUIRE(x) do { if (!(x)) { \
    fprintf(stderr, "clock contract failed at line %d (%s)\n", __LINE__, #x); \
    exit(EXIT_FAILURE); } } while (0)
#define COUNT(x) (std::size(x))
static const InfiltratrTemporalClockModule *clock_module;
static const InfiltratrTemporalClockProvider *provider;
static unsigned formats, ticks, short_calls;

static void check_time(int64_t us, int32_t offset)
{
    /* Floor the instant before adding whole seconds. Avoid us + offset*1e6
     * at either signed limit. Linux time64 covers this entire test range. */
    int64_t s = us / 1000000;
    int64_t sub = us % 1000000;
    if (sub < 0) { --s; sub += 1000000; }
    const time_t when = (time_t)(s + offset);
    struct tm civil;
    REQUIRE((int64_t)when == s + offset && gmtime_r(&when, &civil));
    for (int seconds = 0; seconds <= 1; ++seconds) {
        char face[64];
        size_t n = seconds
            ? strftime(face, sizeof face, "%I:%M:%S %p", &civil)
            : strftime(face, sizeof face, "%I:%M %p", &civil);
        REQUIRE(n > 0);
        char *expected = face + (face[0] == '0');
        for (int vertical = 0; vertical <= 1; ++vertical) {
            if (vertical) {
                for (char *c = expected; *c; ++c)
                    if (*c == ':' || *c == ' ') *c = '\n';
            }
            char actual[256] = {0};
            size_t length = SIZE_MAX;
            bool ok = infiltratr_temporal_clock_format(clock_module, nullptr,
                us, offset, seconds, vertical, -36.4, 145.4,
                actual, sizeof actual, &length);
            if (!ok || strlen(expected) != length || strcmp(actual, expected)) {
                fprintf(stderr, "format t=%" PRId64 " offset=%" PRId32
                        " expected [%s] got [%s]\n", us, offset, expected, actual);
                exit(EXIT_FAILURE);
            }
            ++formats;
        }
        const int64_t left = (seconds ? 1 : 60 - civil.tm_sec) * INT64_C(1000000) - sub;
        uint32_t ms = 0;
        REQUIRE(infiltratr_temporal_clock_next_tick(clock_module, us, offset,
                                                   seconds, 0, 0, &ms));
        /* The previous millisecond must be early and this one sufficient. */
        if (ms == 0 || (ms - 1) * INT64_C(1000) >= left || ms * INT64_C(1000) < left) {
            fprintf(stderr, "tick t=%" PRId64 " offset=%" PRId32
                    " remaining us=%" PRId64 " got %" PRIu32 " ms\n", us, offset, left, ms);
            exit(EXIT_FAILURE);
        }
        ++ticks;
    }
}

static void check_buffer(const char *tag, int64_t t, bool seconds,
                         bool vertical, const char *expected)
{
    const size_t bytes = strlen(expected);
    char out[256], saved[256];
    REQUIRE(bytes + 2 < sizeof out);
    memset(saved, 0x57, sizeof saved);
    for (int direct = 0; direct <= 1; ++direct) {
        for (size_t cap = 0; cap <= bytes + 1; ++cap) {
            memcpy(out, saved, sizeof out);
            size_t length = SIZE_MAX;
            const bool ok = direct
                ? provider->format(provider, tag, t, 0, seconds, vertical,
                                   0, 0, out, cap, &length)
                : infiltratr_temporal_clock_format(clock_module, tag, t, 0,
                                   seconds, vertical, 0, 0, out, cap, &length);
            if (cap <= bytes) {
                REQUIRE(!ok && length == SIZE_MAX && !memcmp(out, saved, sizeof out));
                ++short_calls;
            } else {
                REQUIRE(ok && length == bytes && !memcmp(out, expected, bytes + 1));
                REQUIRE(!memcmp(out + cap, saved + cap, sizeof out - cap));
            }
        }
    }
}

static void contracts(bool strict)
{
    const InfiltratrTemporalResourceMetadata *m =
        infiltratr_temporal_clock_module_metadata(clock_module);
    REQUIRE(m && !strcmp(m->id, "standard-12") && !strcmp(m->name, "Standard 12-Hour Clock"));
    REQUIRE(m->supports_seconds && !m->requires_latitude && !m->requires_longitude);
    REQUIRE(!strcmp(m->id, provider->clock_id));
    const int64_t noon = INT64_C(43200000000);
    const int64_t example = INT64_C(67509000000);
    check_buffer(nullptr, 0, false, false, "12:00 AM");
    check_buffer("", noon, false, false, "12:00 PM");
    check_buffer("C", -1, true, true, "11\n59\n59\nPM");
    check_buffer("POSIX", example, false, false, "6:45 PM");
    check_buffer("zz_INVALID", example, true, false, "6:45:09 PM");
    check_buffer("ja_JP.UTF-8", 0, false, false, "午前12:00");
    check_buffer("ja", example, true, true, "午後\n6\n45\n09");
    check_buffer("zh-Hant", -1, true, false, "下午11:59:59");
    check_buffer("zh_CN", 0, false, true, "上午\n12\n00");
    check_buffer("jaunty", 0, false, false, "12:00 AM");
    check_buffer("zhong", noon, false, false, "12:00 PM");

    if (strict) {
        check_buffer("nan_TW.UTF-8@latin", 0, false, false, "12:00 téng-po͘");
        check_buffer("JA-jp", noon, true, false, "午後12:00:00");
        check_buffer("a", noon, false, false, "12:00 PM");
        check_buffer("ar-EG", 0, true, false, "12:00:00 ص");
        check_buffer("en-GB", noon, false, false, "12:00 pm");
        check_buffer("es_ES", noon, false, true, "12\n00\np. m.");
    }
    size_t n = 999;
    uint32_t ms = 999;
    char out[64] = "keep";
    REQUIRE(!provider->format(provider, nullptr, 0, 0, 0, 0, 0, 0, nullptr, 10, &n));
    REQUIRE(!provider->next_tick(provider, 0, 0, 1, 0, 0, nullptr));
    REQUIRE(!infiltratr_temporal_clock_format(clock_module, nullptr, 0, 0, 0, 0,
                                               NAN, 0, out, sizeof out, &n));
    REQUIRE(!infiltratr_temporal_clock_next_tick(clock_module, 0, 0, 0, 0, INFINITY, &ms));
    if (strict) {
        REQUIRE(!provider->format(provider, nullptr, 0, 0, 0, 0, NAN, 0, out, sizeof out, &n));
        REQUIRE(!provider->next_tick(provider, 0, 0, 1, 0, INFINITY, &ms));
        REQUIRE(!provider->format(nullptr, nullptr, 0, 0, 0, 0, 0, 0, out, sizeof out, &n));
        REQUIRE(!provider->next_tick(nullptr, 0, 0, 0, 0, 0, &ms));
    }
    REQUIRE(ms == 999 && n == 999 && !strcmp(out, "keep"));
    REQUIRE(provider->format(provider, nullptr, 0, 0, 0, 0, 0, 0, out, sizeof out, nullptr));
    REQUIRE(!strcmp(out, "12:00 AM"));
}

// Independent checked-in strings. The comparison includes the real Common
// loader, whose validation can reject an apparently successful direct call.
static bool labels()
{
    std::ifstream file("tests/periods.tsv");
    std::set<std::string> seen;
    std::string line;
    unsigned rejected = 0, different = 0;
    while (std::getline(file, line)) {
        auto a = line.find('\t');
        auto b = line.find('\t', a + 1);
        auto c = line.find('\t', b + 1);
        REQUIRE(a != line.npos && b != line.npos && c != line.npos);
        auto tag = line.substr(0, a);
        const std::string words[]{line.substr(a+1,b-a-1), line.substr(b+1,c-b-1)};
        auto place = line.substr(c + 1);
        REQUIRE(!tag.empty() && seen.insert(tag).second);
        REQUIRE(!words[0].empty() && !words[1].empty() && words[0] != words[1]);
        REQUIRE(place == "prefix" || place == "suffix");
        const unsigned previous = rejected + different;
        for (int pm = 0; pm != 2; ++pm) {
            const std::string digits[]{"12:00", "12:00:00", "12\n00", "12\n00\n00"};
            for (unsigned mode = 0; mode < 4; ++mode) {
                bool vertical = mode >= 2;
                const auto want = place == "prefix"
                    ? words[pm] + (vertical ? "\n" : "") + digits[mode]
                    : digits[mode] + (vertical ? "\n" : " ") + words[pm];
                char text[256]{};
                size_t n = SIZE_MAX;
                if (!infiltratr_temporal_clock_format(clock_module,tag.c_str(),
                      pm * INT64_C(43200000000),0,mode % 2,vertical,0,0,text,sizeof text,&n))
                    ++rejected;
                else if (n != want.size() || text != want) ++different;
            }
        }
        if (rejected + different != previous)
            fprintf(stderr, "%s failed %u readings\n",tag.c_str(),rejected + different - previous);
    }
    REQUIRE(file.eof() && seen.size() == 191);
    printf("%zu locale readings, %u rejected, %u different labels\n",
           seen.size() * 8, rejected, different);
    return !rejected && !different;
}

static void concurrency()
{
    constexpr std::array tags{"ja-JP", "ar_EG.UTF-8", "ko_KR", "zh-Hant",
                              "en-AU", "el_GR", "nan_TW@latin", "es_ES"};
    constexpr std::array want{"午後6:45:09", "6:45:09 م", "6:45:09 오후", "下午6:45:09",
                              "6:45:09 PM", "6:45:09 μμ", "6:45:09 ē-po͘", "6:45:09 p. m."};
    std::atomic<bool> passed{true};
    std::vector<std::thread> jobs;
    for (size_t i = 0; i < tags.size(); ++i) {
        jobs.emplace_back([&,i] {
            for (int n = 0; n < 10000; ++n) {
                char text[256]{};
                if (!infiltratr_temporal_clock_format(clock_module, tags[i], 67509000000LL,
                    0, true, false, 0, 0, text, sizeof text, nullptr) || strcmp(text,want[i]))
                    passed = false;
            }
        });
    }
    for (auto &job : jobs) job.join();
    REQUIRE(passed);
    puts("80000 shared-module calls passed across 8 threads");
}

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 4) return 2;
    bool full = true, strict = true;
    for (int i = 2; i < argc; ++i) {
        if (!strcmp(argv[i], "--quick")) full = false;
        else if (!strcmp(argv[i], "--baseline")) strict = false;
        else return 2;
    }
    InfiltratrTemporalClockModule *module = infiltratr_temporal_clock_module_open(argv[1]);
    REQUIRE(module);
    clock_module = module;
    void *handle = dlopen(argv[1], RTLD_NOW | RTLD_LOCAL);
    REQUIRE(handle);
    void *sym = dlsym(handle, INFILTRATR_TEMPORAL_CLOCK_PROVIDER_SYMBOL);
    InfiltratrTemporalClockProviderEntry entry = nullptr;
    REQUIRE(sym && sizeof entry == sizeof sym);
    memcpy(&entry, &sym, sizeof entry);
    provider = entry();
    REQUIRE(provider);
    contracts(strict);
    const int32_t offsets[] = {INT32_MIN, -43200, -37, 0, 1, 19800, 39600, 50400, INT32_MAX};
    const int64_t instants[] = {
        INT64_MIN, INT64_MIN + 1, -86400000001LL, -60000001, -60000000,
        -1000001, -1000000, -1001, -1000, -999, -1, 0, 1, 999, 1000, 1001,
        999999, 1000000, 59999999, 60000000, 43199999999LL, 43200000000LL,
        86399999999LL, 86400000000LL, INT64_MAX - 1, INT64_MAX
    };
    for (size_t i = 0; i < COUNT(instants); ++i)
        for (size_t j = 0; j < COUNT(offsets); ++j)
            check_time(instants[i], offsets[j]);
    if (full) {
        for (int64_t s = 0; s < 86400; ++s)
            check_time(s * 1000000 + (s * 104729) % 1000000, 39600);
    }
    printf("civil oracle passed %u formats, %u delays, %u short-buffer failures preserved\n",
           formats, ticks, short_calls);
    bool labels_ok = labels();
    if (strict) concurrency();
    dlclose(handle);
    infiltratr_temporal_clock_module_free(module);
    return labels_ok ? 0 : 1;
}
