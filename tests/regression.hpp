// SPDX-License-Identifier: GPL-3.0-or-later
#pragma once
// Compatibility observations from the release preceding this rewrite.
// Keep fixed evidence separate from the independent mathematical model.
#include <limits>
namespace observations {
struct Face {
    Input x;
    const char *language;
    size_t capacity;
    bool ok;
    const char *value;
    size_t length;
};
struct Tick { Input x; bool ok; uint32_t ms; };
inline uint32_t wait(const API *p,Input x) {
    context=x.time;
    uint32_t ms=0;
    REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms) && ms);
    return ms;
}
inline void reject(const API *p,Input x) {
    context=x.time;
    std::array<char,512> b{};
    b.fill('@');
    const auto clean=b;
    size_t n=147;
    uint32_t ms=347;
    REQUIRE(!p->format(p,"en",x.time,x.offset,x.fine,x.vertical,x.north,x.east,b.data(),b.size(),&n));
    REQUIRE(!p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&ms));
    REQUIRE(n==147 && ms==347 && b==clean);
}
inline S guarded(const API *p,Input x,const char *tag) {
    context=x.time;
    return checked_text([&](char *b,size_t cap,size_t *len){
        return p->format(p,tag,x.time,x.offset,x.fine,x.vertical,x.north,x.east,b,cap,len);
    });
}
// The expected text comes from the independent model. A tick must be
// the first changing millisecond. An unavailable reading can retry at 60 s.
inline void transition(const API *p,Input x) {
    context=x.time;
    S mark=reading(x);
    REQUIRE(mark==show(p,x));
    auto stacked=x;
    stacked.vertical=true;
    expect(p,stacked);
    auto ms=wait(p,x);
    REQUIRE(ms<=86400000);
    if(x.time>INT64_MAX-I(ms)*1000) return;
    Input at=x; at.time+=I(ms)*1000;
    Input last=at;last.time-=1000;
    REQUIRE(show(p,last)==mark);
    if(mark.starts_with("N/A")) {
        REQUIRE(ms<=60000 && (ms==60000 || show(p,at)!=mark));
    } else REQUIRE(show(p,at)!=mark);
}
inline void repeat(const API *p) {
    std::array<Input,24> inputs{};
    std::array<S,24> values;
    std::array<uint32_t,24> timers{};
    for(int k=0;k<24;++k) {
        inputs[k]={k*7404013327LL-day,39600,-36.4,145.35,bool(k%2),bool(k&2)};
        values[k]=reading(inputs[k]);
        timers[k]=wait(p,inputs[k]);
    }
    concurrent([&](size_t i) {
        const auto k=i%inputs.size();
        REQUIRE(show(p,inputs[k])==values[k] && wait(p,inputs[k])==timers[k]);
    });
}
} // namespace observations
void regression(const API *p,bool extended) {
    using namespace observations;
    constexpr Time hour=3600*second;
    constexpr Time epoch=1704067200000000LL;
    (void)hour; (void)epoch;
    static constexpr Face faces[] = {
        {{INT64_MIN, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "7:59 AM", 7},
        {{INT64_MIN, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "7:59 PM", 7},
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "6:59 AM", 7},
        {{INT64_MIN, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "7\n59\nAM", 7},
        {{INT64_MIN, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "7\n59\nPM", 7},
        {{INT64_MIN, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "6\n59\nAM", 7},
        {{INT64_MIN, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "7:59:05 AM", 10},
        {{INT64_MIN, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "7:59:05 PM", 10},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "6:59:05 AM", 10},
        {{INT64_MIN, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "7\n59\n05\nAM", 10},
        {{INT64_MIN, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "7\n59\n05\nPM", 10},
        {{INT64_MIN, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "6\n59\n05\nAM", 10},
        {{INT64_MAX, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "4:00 PM", 7},
        {{INT64_MAX, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "4:00 AM", 7},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "3:00 PM", 7},
        {{INT64_MAX, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "4\n00\nPM", 7},
        {{INT64_MAX, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "4\n00\nAM", 7},
        {{INT64_MAX, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "3\n00\nPM", 7},
        {{INT64_MAX, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "4:00:54 PM", 10},
        {{INT64_MAX, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "4:00:54 AM", 10},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "3:00:54 PM", 10},
        {{INT64_MAX, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "4\n00\n54\nPM", 10},
        {{INT64_MAX, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "4\n00\n54\nAM", 10},
        {{INT64_MAX, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "3\n00\n54\nPM", 10},
        {{-1, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "11:59 AM", 8},
        {{-1, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "11:59 PM", 8},
        {{-1, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "10:59 AM", 8},
        {{-1, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "11\n59\nAM", 8},
        {{-1, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "11\n59\nPM", 8},
        {{-1, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "10\n59\nAM", 8},
        {{-1, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "11:59:59 AM", 11},
        {{-1, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "11:59:59 PM", 11},
        {{-1, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "10:59:59 AM", 11},
        {{-1, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "11\n59\n59\nAM", 11},
        {{-1, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "11\n59\n59\nPM", 11},
        {{-1, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "10\n59\n59\nAM", 11},
        {{0, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "12:00 PM", 8},
        {{0, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "12:00 AM", 8},
        {{0, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "11:00 AM", 8},
        {{0, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n00\nPM", 8},
        {{0, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n00\nAM", 8},
        {{0, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "11\n00\nAM", 8},
        {{0, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "12:00:00 PM", 11},
        {{0, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "12:00:00 AM", 11},
        {{0, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "11:00:00 AM", 11},
        {{0, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n00\n00\nPM", 11},
        {{0, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n00\n00\nAM", 11},
        {{0, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "11\n00\n00\nAM", 11},
        {{946728000000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "12:00 AM", 8},
        {{946728000000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "12:00 PM", 8},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "11:00 PM", 8},
        {{946728000000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n00\nAM", 8},
        {{946728000000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n00\nPM", 8},
        {{946728000000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "11\n00\nPM", 8},
        {{946728000000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "12:00:00 AM", 11},
        {{946728000000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "12:00:00 PM", 11},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "11:00:00 PM", 11},
        {{946728000000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n00\n00\nAM", 11},
        {{946728000000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n00\n00\nPM", 11},
        {{946728000000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "11\n00\n00\nPM", 11},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, false}, nullptr, 512, true, "12:00 AM", 8},
        {{1793102400000000LL, 0, -36.4, 145.4, false, false}, nullptr, 512, true, "12:00 PM", 8},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, nullptr, 512, true, "11:00 PM", 8},
        {{1793102400000000LL, -43200, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n00\nAM", 8},
        {{1793102400000000LL, 0, -36.4, 145.4, false, true}, nullptr, 512, true, "12\n00\nPM", 8},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, true}, nullptr, 512, true, "11\n00\nPM", 8},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, false}, nullptr, 512, true, "12:00:00 AM", 11},
        {{1793102400000000LL, 0, -36.4, 145.4, true, false}, nullptr, 512, true, "12:00:00 PM", 11},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, nullptr, 512, true, "11:00:00 PM", 11},
        {{1793102400000000LL, -43200, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n00\n00\nAM", 11},
        {{1793102400000000LL, 0, -36.4, 145.4, true, true}, nullptr, 512, true, "12\n00\n00\nPM", 11},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, true}, nullptr, 512, true, "11\n00\n00\nPM", 11},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "9:20 AM", 7},
        {{-2208943503210877LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "9\n20\nAM", 7},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, false}, nullptr, 512, true, "9:20:48 AM", 10},
        {{-2208943503210877LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "9\n20\n48\nAM", 10},
        {{-2179154203483188LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "8\n23\nAM", 7},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "8:23:16 AM", 10},
        {{-2179154203483188LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "8\n23\n16\nAM", 10},
        {{-1404601749546339LL, 19800, 90, 180, false, true}, nullptr, 512, true, "6\n20\nAM", 7},
        {{-1404601749546339LL, 19800, 90, 180, true, false}, nullptr, 512, true, "6:20:50 AM", 10},
        {{-1404601749546339LL, 19800, 90, 180, true, true}, nullptr, 512, true, "6\n20\n50\nAM", 10},
        {{-761759134940378LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "1\n44\nPM", 7},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, false}, nullptr, 512, true, "1:44:25 PM", 10},
        {{-761759134940378LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "1\n44\n25\nPM", 10},
        {{13348279834277LL, 50400, 65, 20, false, false}, nullptr, 512, true, "1:51 AM", 7},
        {{13348279834277LL, 50400, 65, 20, true, false}, nullptr, 512, true, "1:51:19 AM", 10},
        {{13348279834277LL, 50400, 65, 20, true, true}, nullptr, 512, true, "1\n51\n19\nAM", 10},
        {{806048594475515LL, 50400, -90, -180, false, false}, nullptr, 512, true, "8:23 PM", 7},
        {{806048594475515LL, 50400, -90, -180, true, false}, nullptr, 512, true, "8:23:14 PM", 10},
        {{806048594475515LL, 50400, -90, -180, true, true}, nullptr, 512, true, "8\n23\n14\nPM", 10},
        {{938781296789123LL, INT32_MAX, 0, 0, false, false}, nullptr, 512, true, "3:49 PM", 7},
        {{938781296789123LL, INT32_MAX, 0, 0, true, false}, nullptr, 512, true, "3:49:03 PM", 10},
        {{938781296789123LL, INT32_MAX, 0, 0, true, true}, nullptr, 512, true, "3\n49\n03\nPM", 10},
        {{967811696789123LL, 0, -65, -20, false, false}, nullptr, 512, true, "12:34 PM", 8},
        {{967811696789123LL, 0, -65, -20, false, true}, nullptr, 512, true, "12\n34\nPM", 8},
        {{967811696789123LL, 0, -65, -20, true, true}, nullptr, 512, true, "12\n34\n56\nPM", 11},
        {{999002096789123LL, INT32_MIN, 35, 135, false, false}, nullptr, 512, true, "9:20 AM", 7},
        {{999002096789123LL, INT32_MIN, 35, 135, false, true}, nullptr, 512, true, "9\n20\nAM", 7},
        {{999002096789123LL, INT32_MIN, 35, 135, true, true}, nullptr, 512, true, "9\n20\n48\nAM", 10},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, false}, nullptr, 512, true, "11:22 PM", 8},
        {{1264355547871228LL, 19800, 51.5, -0.1, false, true}, nullptr, 512, true, "11\n22\nPM", 8},
        {{1264355547871228LL, 19800, 51.5, -0.1, true, true}, nullptr, 512, true, "11\n22\n27\nPM", 11},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, false}, nullptr, 512, true, "3:49 PM", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, false, true}, nullptr, 512, true, "3\n49\nPM", 7},
        {{1711974896789123LL, INT32_MAX, 90, 180, true, true}, nullptr, 512, true, "3\n49\n03\nPM", 10},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, false}, nullptr, 512, true, "9:20 AM", 7},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, false, true}, nullptr, 512, true, "9\n20\nAM", 7},
        {{1743165296789123LL, INT32_MIN, -37.8, 144.9, true, false}, nullptr, 512, true, "9:20:48 AM", 10},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, false}, nullptr, 512, true, "9:20 AM", 7},
        {{1772282096789123LL, INT32_MIN, 65, 20, false, true}, nullptr, 512, true, "9\n20\nAM", 7},
        {{1772282096789123LL, INT32_MIN, 65, 20, true, false}, nullptr, 512, true, "9:20:48 AM", 10},
        {{1833021296789123LL, 0, -90, -180, false, false}, nullptr, 512, true, "12:34 PM", 8},
        {{1833021296789123LL, 0, -90, -180, false, true}, nullptr, 512, true, "12\n34\nPM", 8},
        {{1833021296789123LL, 0, -90, -180, true, false}, nullptr, 512, true, "12:34:56 PM", 11},
        {{1880832105153851LL, -43200, 0, 0, false, false}, nullptr, 512, true, "9:21 AM", 7},
        {{1880832105153851LL, -43200, 0, 0, false, true}, nullptr, 512, true, "9\n21\nAM", 7},
        {{1880832105153851LL, -43200, 0, 0, true, false}, nullptr, 512, true, "9:21:45 AM", 10},
        {{1880832105153851LL, -43200, 0, 0, true, true}, nullptr, 512, true, "9\n21\n45\nAM", 10},
        {{2532083696789123LL, 50400, -65, -20, false, true}, nullptr, 512, true, "2\n34\nAM", 7},
        {{2532083696789123LL, 50400, -65, -20, true, false}, nullptr, 512, true, "2:34:56 AM", 10},
        {{2532083696789123LL, 50400, -65, -20, true, true}, nullptr, 512, true, "2\n34\n56\nAM", 10},
        {{2671611918726149LL, 3600, 35, 135, false, true}, nullptr, 512, true, "11\n25\nAM", 8},
        {{2671611918726149LL, 3600, 35, 135, true, false}, nullptr, 512, true, "11:25:18 AM", 11},
        {{2671611918726149LL, 3600, 35, 135, true, true}, nullptr, 512, true, "11\n25\n18\nAM", 11},
        {{3401592725921722LL, 3600, 51.5, -0.1, false, true}, nullptr, 512, true, "7\n52\nAM", 7},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, false}, nullptr, 512, true, "7:52:05 AM", 10},
        {{3401592725921722LL, 3600, 51.5, -0.1, true, true}, nullptr, 512, true, "7\n52\n05\nAM", 10},
        {{4074714011293492LL, 0, 90, 180, false, true}, nullptr, 512, true, "1\n00\nAM", 7},
        {{4074714011293492LL, 0, 90, 180, true, false}, nullptr, 512, true, "1:00:11 AM", 10},
        {{4074714011293492LL, 0, 90, 180, true, true}, nullptr, 512, true, "1\n00\n11\nAM", 10},
        {{4104822896789123LL, -43200, -37.8, 144.9, false, false}, nullptr, 512, true, "12:34 AM", 8},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, false}, nullptr, 512, true, "12:34:56 AM", 11},
        {{4104822896789123LL, -43200, -37.8, 144.9, true, true}, nullptr, 512, true, "12\n34\n56\nAM", 11},
        {{INT64_MIN, 19800, 65, 20, false, false}, nullptr, 512, true, "1:29 AM", 7},
        {{INT64_MIN, 19800, 65, 20, true, false}, nullptr, 512, true, "1:29:05 AM", 10},
        {{INT64_MIN, 19800, 65, 20, true, true}, nullptr, 512, true, "1\n29\n05\nAM", 10},
        {{INT64_MAX, 19800, -65, -20, false, false}, nullptr, 512, true, "9:30 AM", 7},
        {{INT64_MAX, 19800, -65, -20, true, false}, nullptr, 512, true, "9:30:54 AM", 10},
        {{INT64_MAX, 19800, -65, -20, true, true}, nullptr, 512, true, "9\n30\n54\nAM", 10},
        {{-210866803200000000LL, -43200, 90, 180, false, false}, nullptr, 512, true, "12:00 PM", 8},
        {{-210866803200000000LL, -43200, 90, 180, false, true}, nullptr, 512, true, "12\n00\nPM", 8},
        {{-210866803200000000LL, -43200, 90, 180, true, true}, nullptr, 512, true, "12\n00\n00\nPM", 11},
        {{-210866760000000001LL, 0, -90, -180, false, false}, nullptr, 512, true, "11:59 AM", 8},
        {{-210866760000000001LL, 0, -90, -180, false, true}, nullptr, 512, true, "11\n59\nAM", 8},
        {{-210866760000000001LL, 0, -90, -180, true, true}, nullptr, 512, true, "11\n59\n59\nAM", 11},
        {{-3506760000000000LL, 19800, 35, 135, false, false}, nullptr, 512, true, "5:30 PM", 7},
        {{-3506760000000000LL, 19800, 35, 135, false, true}, nullptr, 512, true, "5\n30\nPM", 7},
        {{-3506760000000000LL, 19800, 35, 135, true, true}, nullptr, 512, true, "5\n30\n00\nPM", 10},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, false}, nullptr, 512, true, "5:29 AM", 7},
        {{-3506716800000001LL, 19800, -37.8, 144.9, false, true}, nullptr, 512, true, "5\n29\nAM", 7},
        {{-3506716800000001LL, 19800, -37.8, 144.9, true, true}, nullptr, 512, true, "5\n29\n59\nAM", 10},
    };
    static constexpr Tick ticks[] = {
        {{INT64_MIN, 39600, -36.4, 145.4, false, false}, true, 54776},
        {{INT64_MIN, 39600, -36.4, 145.4, true, false}, true, 776},
        {{INT64_MAX, 39600, -36.4, 145.4, false, false}, true, 5225},
        {{INT64_MAX, 39600, -36.4, 145.4, true, false}, true, 225},
        {{-1, 39600, -36.4, 145.4, false, false}, true, 1},
        {{-1, 39600, -36.4, 145.4, true, false}, true, 1},
        {{0, 39600, -36.4, 145.4, false, false}, true, 60000},
        {{0, 39600, -36.4, 145.4, true, false}, true, 1000},
        {{946728000000000LL, 39600, -36.4, 145.4, false, false}, true, 60000},
        {{946728000000000LL, 39600, -36.4, 145.4, true, false}, true, 1000},
        {{1793102400000000LL, 39600, -36.4, 145.4, false, false}, true, 60000},
        {{1793102400000000LL, 39600, -36.4, 145.4, true, false}, true, 1000},
    };
    for (const auto &r : faces) {
        auto x=r.x;
        context=x.time;
        std::array<char,514> b;
        b.fill('!');
        const auto clean=b;
        size_t n=123456789;
        REQUIRE(r.capacity<=512);
        bool ok=p->format(p,r.language,x.time,x.offset,x.fine,x.vertical,x.north,x.east,
                          b.data()+1,r.capacity,&n);
        REQUIRE(ok==r.ok && n==r.length);
        if(ok) {
            REQUIRE(n<r.capacity && n==std::strlen(r.value));
            REQUIRE(std::memcmp(b.data()+1,r.value,n+1)==0);
            REQUIRE(b.front()=='!' && b[n+2]=='!');
        } else REQUIRE(b==clean);
    }
    for (const auto &r : ticks) {
        auto x=r.x;
        context=x.time;
        uint32_t delay=123456789;
        REQUIRE(p->next_tick(p,x.time,x.offset,x.fine,x.north,x.east,&delay)==r.ok);
        REQUIRE(delay==r.ms);
    }
    const char *tags[]={nullptr,"","en_AU","ja_JP","zh_TW","zh-Hant-HK","ko_KR","ar_EG",
                        "ru_RU","it_IT","fr_FR","pt_BR","de_DE","es_ES","ZH-TW","jaunty"};
    for(auto tag:tags) for(bool fine:{false,true}) for(bool v:{false,true}) {
        Input x{1798540215111222LL,19800,-36.4,145.35,fine,v};
        REQUIRE(guarded(p,x,tag)==show(p,x,tag));
        REQUIRE(wait(p,x)>0);
    }
    for(double x : {std::numeric_limits<double>::infinity(),std::nan("")}) {
        reject(p,{0,0,x,0,false,false});
        reject(p,{0,0,0,x,true,false});
    }
    for (bool fine:{false,true}) for(bool v:{false,true}) {
        for (Input x : {Input{0,0,0,0,fine,v},Input{epoch,0,90,0,fine,v},Input{-1,0,-36.4,145.4,fine,v}})
            REQUIRE(guarded(p,x,"en")==reading(x));
    }
    std::printf("Matched %zu fixed cases and storage boundaries\n",std::size(faces)+std::size(ticks));
    repeat(p);
    auto civil_test=[&](I us,int offset) {
        I local=mod(us%day+I(offset)*second,day);
        for (bool fine:{false,true}) {
            Input x{us,offset,0,0,fine,false};
            expect(p,x); x.vertical=true; expect(p,x);
            I unit=fine?second:60*second;
            I remaining=unit-mod(local+0,unit);
            REQUIRE(wait(p,x)==(remaining+999)/1000);
        }
    };
    constexpr Time instants[]={INT64_MIN,INT64_MIN+1,-day-1,-day,-60000001,-60000000,
        -1000001,-1000000,-1001,-1000,-999,-1,0,1,999,1000,1001,999999,1000000,
        59999999,60000000,day/2-1,day/2,day-1,day,day+1,INT64_MAX-1,INT64_MAX};
    for(int offset : {INT32_MIN,-43200,-12600,-37,0,1,19800,20700,36000,39600,50400,INT32_MAX}) {
        for(auto us:instants) civil_test(us,offset);
        for(int h=0;h<24;++h)
            for(int delta:{-1000001,-1001,-1000,-999,-1,0,1,999,1000,1001,999999})
                civil_test(h*hour-offset*second+delta,offset);
    }
    if(extended) for(I s=0;s<86400;++s) civil_test(s*second+(s*104729)%second,39600);
    struct Marker { const char *tag,*am,*pm; bool prefix; };
    static constexpr Marker periods[] = {
        {"C", "AM", "PM", false},
        {"C.utf8", "AM", "PM", false},
        {"POSIX", "AM", "PM", false},
        {"aa_DJ", "saaku", "carra", false},
        {"aa_DJ.utf8", "saaku", "carra", false},
        {"aa_ER", "saaku", "carra", false},
        {"aa_ET", "saaku", "carra", false},
        {"af_ZA", "VM", "NM", false},
        {"af_ZA.utf8", "VM", "NM", false},
        {"agr_PE", "VM", "NM", false},
        {"am_ET", "ጡዋት", "ከሰዓት", false},
        {"an_ES.utf8", "AM", "PM", false},
        {"anp_IN", "पूर्वाह्न", "अपराह्न", false},
        {"ar_AE", "ص", "م", false},
        {"ar_AE.utf8", "ص", "م", false},
        {"ar_BH", "ص", "م", false},
        {"ar_BH.utf8", "ص", "م", false},
        {"ar_EG", "ص", "م", false},
        {"ar_EG.utf8", "ص", "م", false},
        {"ar_IN", "ص", "م", false},
        {"as_IN", "পূৰ্ব্বাহ্ন", "অপৰাহ্ন", false},
        {"az_IR", "AM", "PM", false},
        {"be_BY", "AM", "PM", false},
        {"be_BY.utf8", "AM", "PM", false},
        {"be_BY@latin", "AM", "PM", false},
        {"bg_BG", "AM", "PM", false},
        {"bg_BG.utf8", "AM", "PM", false},
        {"bho_IN", "पूर्वाह्न", "अपराह्न", false},
        {"bi_VU", "AM", "PM", false},
        {"bn_BD", "পূর্বাহ্ণ", "অপরাহ্ণ", false},
        {"bo_CN", "སྔ་ཆ", "ཕྱི་ཆ", false},
        {"br_FR", "AM", "PM", false},
        {"br_FR.utf8", "AM", "PM", false},
        {"bs_BA", "AM", "PM", false},
        {"bs_BA.utf8", "AM", "PM", false},
        {"ca_AD.utf8", "a. m.", "p. m.", false},
        {"ca_ES", "a. m.", "p. m.", false},
        {"ca_ES.utf8", "a. m.", "p. m.", false},
        {"ca_IT.utf8", "a. m.", "p. m.", false},
        {"ce_RU", "AM", "PM", false},
        {"chr_US", "ᏌᎾᎴ", "ᏒᎯᏱᎢᏗᏢ", false},
        {"cmn_TW", "上午", "下午", false},
        {"crh_RU", "AM", "PM", false},
        {"crh_UA", "ÜE", "ÜS", false},
        {"cs_CZ", "AM", "PM", false},
        {"cs_CZ.utf8", "AM", "PM", false},
        {"csb_PL", "AM", "PM", false},
        {"da_DK", "AM", "PM", false},
        {"da_DK.utf8", "AM", "PM", false},
        {"de_AT", "AM", "PM", false},
        {"de_AT.utf8", "AM", "PM", false},
        {"de_BE", "AM", "PM", false},
        {"de_DE", "AM", "PM", false},
        {"de_DE.utf8", "AM", "PM", false},
        {"de_IT", "AM", "PM", false},
        {"el_CY", "πμ", "μμ", false},
        {"el_CY.utf8", "πμ", "μμ", false},
        {"el_GR", "πμ", "μμ", false},
        {"el_GR.utf8", "πμ", "μμ", false},
        {"en_AG", "am", "pm", false},
        {"en_AU", "AM", "PM", false},
        {"en_CA", "AM", "PM", false},
        {"en_GB", "am", "pm", false},
        {"en_HK.utf8", "AM", "PM", false},
        {"en_PH", "AM", "PM", false},
        {"en_PH.utf8", "AM", "PM", false},
        {"en_US", "AM", "PM", false},
        {"en_US.utf8", "AM", "PM", false},
        {"es_AR", "AM", "PM", false},
        {"es_AR.utf8", "AM", "PM", false},
        {"es_ES", "a. m.", "p. m.", false},
        {"es_ES.utf8", "a. m.", "p. m.", false},
        {"es_MX", "AM", "PM", false},
        {"es_MX.utf8", "AM", "PM", false},
        {"et_EE", "AM", "PM", false},
        {"et_EE.utf8", "AM", "PM", false},
        {"eu_ES", "AM", "PM", false},
        {"eu_ES.utf8", "AM", "PM", false},
        {"eu_FR", "AM", "PM", false},
        {"eu_FR.utf8", "AM", "PM", false},
        {"fa_IR", "AM", "PM", false},
        {"fi_FI", "AM", "PM", false},
        {"fi_FI.utf8", "AM", "PM", false},
        {"fil_PH", "N.U.", "N.H.", false},
        {"fr_CA", "AM", "PM", false},
        {"fr_CA.utf8", "AM", "PM", false},
        {"fr_FR", "AM", "PM", false},
        {"fr_FR.utf8", "AM", "PM", false},
        {"fy_NL", "AM", "PM", false},
        {"gl_ES", "AM", "PM", false},
        {"gu_IN", "સવારે", "સાંજે", false},
        {"hi_IN", "पूर्वाह्न", "अपराह्न", false},
        {"hr_HR", "AM", "PM", false},
        {"hr_HR.utf8", "AM", "PM", false},
        {"hsb_DE", "AM", "PM", false},
        {"hu_HU", "AM", "PM", false},
        {"hu_HU.utf8", "AM", "PM", false},
        {"hy_AM", "AM", "PM", false},
        {"id_ID", "AM", "PM", false},
        {"id_ID.utf8", "AM", "PM", false},
        {"is_IS", "fh", "eh", false},
        {"is_IS.utf8", "fh", "eh", false},
        {"it_IT", "AM", "PM", false},
        {"it_IT.utf8", "AM", "PM", false},
        {"ja_JP.utf8", "午前", "午後", true},
        {"ka_GE", "AM", "PM", false},
        {"ka_GE.utf8", "AM", "PM", false},
        {"kk_KZ", "AM", "PM", false},
        {"kk_KZ.utf8", "AM", "PM", false},
        {"kn_IN", "ಪೂರ್ವಾಹ್ನ", "ಅಪರಾಹ್ನ", false},
        {"ko_KR.utf8", "오전", "오후", false},
        {"ku_TR", "AM", "PM", false},
        {"ku_TR.utf8", "AM", "PM", false},
        {"lt_LT", "AM", "PM", false},
        {"lt_LT.utf8", "AM", "PM", false},
        {"ltg_LV.utf8", "AM", "PM", false},
        {"lv_LV", "AM", "PM", false},
        {"lv_LV.utf8", "AM", "PM", false},
        {"mk_MK", "AM", "PM", false},
        {"mk_MK.utf8", "AM", "PM", false},
        {"ml_IN", "രാവിലെ", "വൈകു", false},
        {"mn_MN", "AM", "PM", false},
        {"mnw_MM", "ဂယး", "တ္ၚဲစေၚ်", false},
        {"mr_IN", "म.पू.", "म.नं.", false},
        {"ms_MY", "AM", "PM", false},
        {"ms_MY.utf8", "AM", "PM", false},
        {"my_MM", "နံနက်", "ညနေ", false},
        {"nan_TW@latin", "téng-po͘", "ē-po͘", false},
        {"nb_NO", "AM", "PM", false},
        {"nb_NO.utf8", "AM", "PM", false},
        {"nl_BE", "AM", "PM", false},
        {"nl_NL", "AM", "PM", false},
        {"nl_NL.utf8", "AM", "PM", false},
        {"om_ET", "WD", "WB", false},
        {"om_KE", "WD", "WB", false},
        {"om_KE.utf8", "WD", "WB", false},
        {"pa_IN", "ਸਵੇਰੇ", "ਸ਼ਾਮ", false},
        {"pa_PK", "ص", "ش", false},
        {"pl_PL", "AM", "PM", false},
        {"pl_PL.utf8", "AM", "PM", false},
        {"pt_BR", "AM", "PM", false},
        {"pt_BR.utf8", "AM", "PM", false},
        {"pt_PT", "AM", "PM", false},
        {"pt_PT.utf8", "AM", "PM", false},
        {"ro_RO", "AM", "PM", false},
        {"ro_RO.utf8", "AM", "PM", false},
        {"ru_RU", "AM", "PM", false},
        {"ru_RU.utf8", "AM", "PM", false},
        {"ru_UA", "AM", "PM", false},
        {"sk_SK", "AM", "PM", false},
        {"sk_SK.utf8", "AM", "PM", false},
        {"sl_SI", "AM", "PM", false},
        {"sl_SI.utf8", "AM", "PM", false},
        {"so_DJ", "subaxnimo", "galabnimo", false},
        {"so_DJ.utf8", "subaxnimo", "galabnimo", false},
        {"so_KE", "subaxnimo", "galabnimo", false},
        {"so_KE.utf8", "subaxnimo", "galabnimo", false},
        {"so_SO", "subaxnimo", "galabnimo", false},
        {"so_SO.utf8", "subaxnimo", "galabnimo", false},
        {"sq_AL", "PD", "MD", false},
        {"sq_AL.utf8", "PD", "MD", false},
        {"sr_ME", "AM", "PM", false},
        {"sr_RS", "AM", "PM", false},
        {"sv_FI", "AM", "PM", false},
        {"sv_FI.utf8", "AM", "PM", false},
        {"sv_SE", "AM", "PM", false},
        {"sv_SE.utf8", "AM", "PM", false},
        {"sw_KE", "asubuhi", "alasiri", false},
        {"sw_TZ", "asubuhi", "alasiri", false},
        {"ta_IN", "காலை", "மாலை", false},
        {"te_IN", "ఉ.", "సా.", false},
        {"th_TH", "AM", "PM", false},
        {"th_TH.utf8", "AM", "PM", false},
        {"tl_PH", "AM", "PM", false},
        {"tl_PH.utf8", "AM", "PM", false},
        {"tr_CY", "ÖÖ", "ÖS", false},
        {"tr_CY.utf8", "ÖÖ", "ÖS", false},
        {"tr_TR", "ÖÖ", "ÖS", false},
        {"tr_TR.utf8", "ÖÖ", "ÖS", false},
        {"ug_CN", "AM", "PM", false},
        {"uk_UA", "AM", "PM", false},
        {"uk_UA.utf8", "AM", "PM", false},
        {"ur_PK", "ص", "ش", false},
        {"vi_VN", "AM", "PM", false},
        {"yue_HK", "上午", "下午", false},
        {"zh_CN", "上午", "下午", true},
        {"zh_CN.utf8", "上午", "下午", true},
        {"zh_HK", "上午", "下午", true},
        {"zh_HK.utf8", "上午", "下午", true},
        {"zh_TW", "上午", "下午", true},
        {"zh_TW.utf8", "上午", "下午", true},
    };
    static_assert(std::size(periods)==191);
    for(const Marker &m : periods) for(bool pm : {false,true})
        for(bool fine:{false,true}) for(bool stacked:{false,true}) {
            S d=stacked?"\n":":";
            S number="12"+d+"00"+(fine?d+"00":"");
            S marker=pm?m.pm:m.am;
            S value=m.prefix?marker+(stacked?"\n":"")+number:number+(stacked?"\n":" ")+marker;
            REQUIRE(guarded(p,{pm?day/2:0,0,0,0,fine,stacked},m.tag)==value);
        }
    const char *langs[]={"ja-JP","ar_EG.UTF-8","ko_KR","zh-Hant","en-AU","el_GR","nan_TW@latin","es_ES"};
    const char *labels[]={"午後6:45:09","6:45:09 م","6:45:09 오후","下午6:45:09",
                          "6:45:09 PM","6:45:09 μμ","6:45:09 ē-po͘","6:45:09 p. m."};
    concurrent([&](size_t j){
        REQUIRE(show(p,{67509*second,0,0,0,true,false},langs[j%8])==labels[j%8]);
    });
    std::puts("191 day-period tags, 1528 exact readings");
    REQUIRE(guarded(p,{0,0,0,0,false,false},nullptr)=="12:00 AM");
    REQUIRE(guarded(p,{day/2,0,0,0,false,false},"")=="12:00 PM");
    REQUIRE(guarded(p,{-1,0,0,0,true,true},"C")=="11\n59\n59\nPM");
    REQUIRE(guarded(p,{67509*second,0,0,0,false,false},"POSIX")=="6:45 PM");
    REQUIRE(guarded(p,{67509*second,0,0,0,true,false},"zz_INVALID")=="6:45:09 PM");
    REQUIRE(guarded(p,{0,0,0,0,false,false},"ja_JP.UTF-8")=="午前12:00");
    REQUIRE(guarded(p,{67509*second,0,0,0,true,true},"ja")=="午後\n6\n45\n09");
    REQUIRE(guarded(p,{-1,0,0,0,true,false},"zh-Hant")=="下午11:59:59");
    REQUIRE(guarded(p,{0,0,0,0,false,true},"zh_CN")=="上午\n12\n00");
    REQUIRE(guarded(p,{0,0,0,0,false,false},"jaunty")=="12:00 AM");
    REQUIRE(guarded(p,{day/2,0,0,0,false,false},"zhong")=="12:00 PM");
    REQUIRE(guarded(p,{0,0,0,0,false,false},"nan_TW.UTF-8@latin")=="12:00 téng-po͘");
    REQUIRE(guarded(p,{day/2,0,0,0,true,false},"JA-jp")=="午後12:00:00");
    REQUIRE(guarded(p,{day/2,0,0,0,false,false},"a")=="12:00 PM");
    REQUIRE(guarded(p,{0,0,0,0,true,false},"ar-EG")=="12:00:00 ص");
    REQUIRE(guarded(p,{day/2,0,0,0,false,false},"en-GB")=="12:00 pm");
    REQUIRE(guarded(p,{day/2,0,0,0,false,true},"es_ES")=="12\n00\np. m.");

}
