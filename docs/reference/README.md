# Standard 12-Hour Clock · reference edition

[Overview](../../README.md) · [Reconstruction and conformance](REBUILD.md) · [Coverage register](COVERAGE.md)

## Origins and interpretation

A twelve-hour clock reuses the same numeral before and after noon. The day-period marker resolves the ambiguity. Ante meridiem precedes noon and post meridiem follows it. Conventions for exactly twelve require special care in software and printed schedules.

## Construction and inverse conversion

Split P into sexagesimal fields. PM holds for hours 12–23. Set h=1+((hour+11) mod 12). Thus both midnight and noon show 12. For inversion take (h mod 12)+12×PM. Fine mode uses whole seconds. Coarse mode truncates to minutes. A marker changes together with the hour and does not require its own timer.

## Worked example

UTC midnight in English reads 12:00 AM. At 11:59:59.999999 one microsecond remains before 12:00 PM. At 13:07 the face reads 1:07 PM, with no leading zero before 1. Japanese midnight reads 午前12:00.

## Scope and uncertainty

This is a wall reading for the supplied offset. The calling system resolves the zone at the instant and handles forward gaps and repeated hours. Two instants can have the same face during a rollback. A time string alone cannot identify the original instant.

## Display conventions

Match an ASCII two- or three-letter language plus optional region without case sensitivity, then language alone. Use AM and PM if unmatched. Japanese and Chinese place the marker before the number with no intervening space. Other forms follow with a space. In vertical mode replace the marker separator and field separators by line feeds. The period table accompanies this chapter.

### Ordered vocabulary and tables

| Locale | Before noon | From noon |
| --- | --- | --- |
| aa | saaku | carra |
| af | VM | NM |
| agr | VM | NM |
| am | ጡዋት | ከሰዓት |
| anp | पूर्वाह्न | अपराह्न |
| ar | ص | م |
| as | পূৰ্ব্বাহ্ন | অপৰাহ্ন |
| bho | पूर्वाह्न | अपराह्न |
| bn | পূর্বাহ্ণ | অপরাহ্ণ |
| bo | སྔ་ཆ | ཕྱི་ཆ |
| ca | a. m. | p. m. |
| chr | ᏌᎾᎴ | ᏒᎯᏱᎢᏗᏢ |
| cmn | 上午 | 下午 |
| crh_UA | ÜE | ÜS |
| el | πμ | μμ |
| en_AG | am | pm |
| en_GB | am | pm |
| es_ES | a. m. | p. m. |
| fil | N.U. | N.H. |
| gu | સવારે | સાંજે |
| hi | पूर्वाह्न | अपराह्न |
| is | fh | eh |
| ja | 午前 | 午後 |
| kn | ಪೂರ್ವಾಹ್ನ | ಅಪರಾಹ್ನ |
| ko | 오전 | 오후 |
| ml | രാവിലെ | വൈകു |
| mnw | ဂယး | တ္ၚဲစေၚ် |
| mr | म.पू. | म.नं. |
| my | နံနက် | ညနေ |
| nan | téng-po͘ | ē-po͘ |
| om | WD | WB |
| pa | ਸਵੇਰੇ | ਸ਼ਾਮ |
| pa_PK | ص | ش |
| so | subaxnimo | galabnimo |
| sq | PD | MD |
| sw | asubuhi | alasiri |
| ta | காலை | மாலை |
| te | ఉ. | సా. |
| tr | ÖÖ | ÖS |
| ur | ص | ش |
| yue | 上午 | 下午 |
| zh | 上午 | 下午 |

The Spanish markers use U+202F, a narrow no-break space. Period labels are literal strings. Their byte count may differ from the character count.

## Time coordinate and quantisation

Use signed 64-bit POSIX microseconds U from UTC 1 January 1970 and a signed 32-bit civil offset Z in seconds east. D=86400000000 microseconds. Never add Z to an unbounded epoch before reducing the instant. Use floor division and positive remainder. For instance, −1 μs belongs to the last instant of the preceding nominal day. Calendar dates for the solar equations use J=2440588+floor(U/D).

```text
utc_phase   ← U mod D
local_phase ← (utc_phase + 1000000 Z) mod D
mod(a,b)    ← a − b floor(a/b)
```

The remainder lies in [0,D). A local clock uses local_phase for P. An absolute, meridian or astronomical clock uses its specified reference. Computer arithmetic that truncates signed division towards zero must add D when the machine remainder is negative. Avoid negating the smallest signed integer. Time zones and future civil-rule changes belong to the caller.

### Equal subdivisions and the inverse problem

For a uniform N-step day, the completed index i=floor(PN/D) has precise microsecond boundaries. The first represented instant in bucket i is ceil(iD/N). The first instant of the next bucket is ceil((i+1)D/N). Bucket N wraps to the following day. Use integer quotients and a remainder test for ceilings. An inverse timestamp requires the day number as well as the reading. If a phase shift was applied, remove it before choosing the UTC day. For a clock with equal units of u microseconds, the wait is u−(P mod u). Being exactly on the boundary means a full unit remains.

### Scheduling on the millisecond grid

A delay of n milliseconds means evaluate again at U+1000n. For a known positive wait w return ceil(w/1000), with minimum one. A display transition 1 μs away and one 1000 μs away both request 1 ms. At 1001 μs request 2 ms. Check representability before adding a proposed delay. The timer reports a duration, never an absolute timestamp.

For changing solar coordinates recompute the face at each trial. Start with a nearby bracket and keep the earliest candidate, including a change of availability, source-date expiry or crossing of midnight. Within one monotone interval bisect the positive integer grid until the endpoints differ by one millisecond. If a discontinuity can split the interval, split first and test each piece in order. The mathematical fallback is a forward millisecond scan. A retry while unavailable may leave the face unchanged. Trigger a fresh evaluation after a changed user setting or location.

## Provider interface

The module is `Standard 12-Hour Clock.so`. Its stable identifier is `standard-12`. The precise C declarations are included in [the interface snapshot](../../interface/infiltratr/temporal_clock_resource.h) and the [resource metadata header](../../interface/infiltratr/temporal_resource.h), taken from Common commit `d86d4861c71677421f9e2ce2eb9899d02f3164ed`. Common supplies declarations. The published temporal provider ABI is version 1. Common’s filesystem version number is independent of this contract.

Export exactly `infiltratr_temporal_resource_metadata_v1` and `infiltratr_temporal_clock_provider_v1` with C linkage. Both functions take no arguments and return pointers to immutable, process-lifetime tables. Use the native structure sizes including padding and ABI number 1. The metadata kind is 2. Set ID, exact display name `Standard 12-Hour Clock` and the flags below. Use the same ID in the callback table. Apply the CLOCK_RESOURCE_1 symbol version.

The metadata flags in order are supports_seconds=true, requires_latitude=false and requires_longitude=false. A fine setting can mean an extra subdivision rather than an SI second. Pass finite coordinate placeholders even for unused fields. For required coordinates enforce −90…90 degrees latitude and −180…180 degrees longitude, inclusive. Refuse missing required coordinates. A valid location with no crossing follows the unavailable rule. An invalid input reports failure.

The clock table stores size, version, clock ID, format and next_tick. Format takes self, locale, U, Z, fine, vertical, latitude, longitude, destination, capacity and optional length. Next_tick takes self, U, Z, fine, latitude, longitude and the output address of an unsigned 32-bit millisecond delay. Layout does not affect the timer. Keep computations re-entrant.

### Buffer and failure contract

A successful text return writes UTF-8, one NUL terminator and, if requested, the byte count excluding that terminator. Compute the entire length before writing. For a label requiring n bytes, n bytes of storage must fail and n+1 must succeed. Leave all outputs, lengths and guard bytes untouched on failure. Use caller-owned storage and avoid exceptions across the C boundary. Reject missing mandatory output pointers and guard arithmetic before committing results.

## Evidence and reproducibility

A test-only calculation in [reference.hpp](../../tests/reference.hpp) produces the expected face. The input sequence runs through 146097 UTC dates beginning on 1 January 2000 at two requested precisions. Locations, offsets and phases vary. This covers one Gregorian repeat of the civil input calendar. Solar geometry, rotation and geography have separate uncertainty. The samples do not cover every instant in each day.

Separate timer cases exercise both layouts, dates before the epoch, microsecond offsets on each side of boundaries, extreme civil offsets and the 2038 signed-second boundary. For every returned wait the suite compares readings on an interior grid, on the preceding millisecond and at the proposed wake. A valid retry can leave an unavailable reading unchanged. The extended run also compares 80000 readings across eight threads.

## Sources and editions

The historical references record conventions and provide checks on interpretation. The exact epoch, boundaries, vocabulary and representation above define this software edition. A published observation, an extended calculation and a product display decision have distinct evidentiary value. External links supply provenance. The reconstruction procedure uses local files.

- [Civil hour notation](<https://www.timeanddate.com/time/am-and-pm.html>)
- [Linux manual · POSIX time count](<https://man7.org/linux/man-pages/man2/time.2.html>)
