// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once

#include <array>
#include <cstdint>
#include <string_view>

namespace clock12 {

struct Periods {
    std::string_view am;
    std::string_view pm;
    bool leading = false;
};

inline constexpr Periods fallback{"AM", "PM"};

// Only the clock's period vocabulary is encoded here. Matching is bounded
// to the primary language and optional territory. No locale objects, global
// locale changes or data files are needed. Tags like "jaunty" must not be
// mistaken for the two-letter language "ja".
constexpr unsigned letter(char c) noexcept
{
    const unsigned lower = static_cast<unsigned char>(c) | 32U;
    return lower >= 'a' && lower <= 'z' ? lower - 'a' + 1 : 0;
}

constexpr bool boundary(char c) noexcept
{
    return !c || c == '_' || c == '-' || c == '.' || c == '@';
}

// A nonzero five-bit letter makes two and three letter keys disjoint.
constexpr unsigned key(const char *s) noexcept
{
    if (!s || !letter(s[0]) || !letter(s[1])) return 0;
    const unsigned two = letter(s[0]) * 32 + letter(s[1]);
    if (boundary(s[2])) return two;
    return letter(s[2]) && boundary(s[3]) ? two * 32 + letter(s[2]) : 0;
}

constexpr unsigned region(const char *s) noexcept
{
    return (*s == '-' || *s == '_') ? key(s + 1) : 0;
}

// Period data is compiled into a byte pool and a sorted array of offsets.
// Offsets avoid a relocation for each individual string in the shared object.
struct Rule {
    const char *tag;
    std::string_view am;
    std::string_view pm;
};

inline constexpr Rule rules[]{
    {"aa","saaku","carra"}, {"af","VM","NM"}, {"agr","VM","NM"},
    {"am","ጡዋት","ከሰዓት"}, {"anp","पूर्वाह्न","अपराह्न"}, {"ar","ص","م"},
    {"as","পূৰ্ব্বাহ্ন","অপৰাহ্ন"}, {"bho","पूर्वाह्न","अपराह्न"},
    {"bn","পূর্বাহ্ণ","অপরাহ্ণ"}, {"bo","སྔ་ཆ","ཕྱི་ཆ"}, {"ca","a. m.","p. m."},
    {"chr","ᏌᎾᎴ","ᏒᎯᏱᎢᏗᏢ"}, {"cmn","上午","下午"}, {"crh_UA","ÜE","ÜS"},
    {"el","πμ","μμ"}, {"en_AG","am","pm"}, {"en_GB","am","pm"},
    {"es_ES","a.\u202fm.","p.\u202fm."}, {"fil","N.U.","N.H."}, {"gu","સવારે","સાંજે"},
    {"hi","पूर्वाह्न","अपराह्न"}, {"is","fh","eh"}, {"ja","午前","午後"},
    {"kn","ಪೂರ್ವಾಹ್ನ","ಅಪರಾಹ್ನ"}, {"ko","오전","오후"}, {"ml","രാവിലെ","വൈകു"},
    {"mnw","ဂယး","တ္ၚဲစေၚ်"}, {"mr","म.पू.","म.नं."}, {"my","နံနက်","ညနေ"},
    {"nan","téng-po͘","ē-po͘"}, {"om","WD","WB"}, {"pa","ਸਵੇਰੇ","ਸ਼ਾਮ"},
    {"pa_PK","ص","ش"}, {"so","subaxnimo","galabnimo"}, {"sq","PD","MD"},
    {"sw","asubuhi","alasiri"}, {"ta","காலை","மாலை"}, {"te","ఉ.","సా."},
    {"tr","ÖÖ","ÖS"}, {"ur","ص","ش"}, {"yue","上午","下午"}, {"zh","上午","下午"}
};

constexpr unsigned code(const char *tag) noexcept
{
    const auto lang = key(tag);
    if (!lang) return 0;
    return lang << 16 | region(tag + (lang > 1023 ? 3 : 2));
}

struct Entry {
    unsigned code;
    std::uint16_t offset;
    std::uint8_t am;
    std::uint8_t pm;
};

inline constexpr auto catalogue = []() consteval {
    constexpr auto bytes = [] {
        std::size_t n = 0;
        for (auto r : rules) n += r.am.size() + r.pm.size();
        return n;
    }();
    static_assert(bytes < 65536);
    struct Catalogue {
        std::array<Entry, std::size(rules)> index;
        std::array<char, bytes> text;
    } result{};
    unsigned used = 0;
    std::size_t count = 0;
    for (auto r : rules) {
        const auto k = code(r.tag);
        std::size_t pos = count++;
        while (pos && result.index[pos-1].code > k) {
            result.index[pos] = result.index[pos-1];
            --pos;
        }
        result.index[pos] = {k, static_cast<std::uint16_t>(used),
                            static_cast<std::uint8_t>(r.am.size()),
                            static_cast<std::uint8_t>(r.pm.size())};
        for (char c : r.am) result.text[used++] = c;
        for (char c : r.pm) result.text[used++] = c;
    }
    return result;
}();

static_assert([] {
    unsigned last = 0;
    for (const auto &e : catalogue.index) {
        if (e.code <= last || !e.am || !e.pm) return false;
        last = e.code;
    }
    for (auto r : rules)
        if (r.am == r.pm || r.am.size() > 246 || r.pm.size() > 246) return false;
    return true;
}());

constexpr std::size_t find(unsigned k) noexcept
{
    std::size_t lo = 0, hi = catalogue.index.size();
    while (lo < hi) {
        const auto mid = (lo + hi) / 2;
        const auto &e = catalogue.index[mid];
        if (e.code == k) return mid;
        if (e.code < k) lo = mid + 1;
        else hi = mid;
    }
    return catalogue.index.size();
}

[[nodiscard]] constexpr Periods periods(const char *tag) noexcept
{
    const auto k = code(tag);
    if (!k) return fallback;
    const auto primary = k & 0xffff0000U;
    auto pos = find(k);
    if (pos == catalogue.index.size() && k != primary) pos = find(primary);
    if (pos == catalogue.index.size()) return fallback;
    const auto &e = catalogue.index[pos];
    const char *first = catalogue.text.data() + e.offset;
    return {{first,e.am}, {first + e.am,e.pm},
            primary == code("ja") || primary == code("zh")};
}

static_assert(periods("JA-jp").leading && periods("zh_Hant_TW").leading);
static_assert(!periods("jaunty").leading && periods(nullptr).am == "AM");
static_assert(periods("pa_PK").pm != periods("pa_IN").pm);

} // namespace clock12
