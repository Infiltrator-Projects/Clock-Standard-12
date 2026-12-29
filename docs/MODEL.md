# Civil time model

The input domain is every signed 64-bit Unix microsecond instant and signed 32-bit offset in seconds. Use the caller's offset including daylight saving. The clock does not infer zone rules, historical clock conventions, leap seconds or geography.

## Reading

Common reduces the instant and offset modulo a day before combining them. This prevents overflow at either end of the signed range. The resulting phase is between 0 and 86,399,999,999 microseconds. Discard the fraction of the current second. For whole seconds since local midnight, compute the 24-hour value by division by 3,600. The dial hour is `1 + (h + 11) % 12`. The period changes at hour 12. Omitted seconds never round minutes up.

## Delay

The next visible boundary is strictly in the future. For an interval of I milliseconds and elapsed fraction E in milliseconds, the required delay is `I - floor(E)`. This is exactly the ceiling of the remaining duration, so the timer never fires early because of truncation. The delay ranges from 1 to 1,000 ms with seconds or 1 to 60,000 ms without.

Offsets are whole seconds. The second boundary is therefore independent of the offset, as is the minute boundary for offsets divisible by 60. Those cases use a signed remainder made nonnegative before division. Sub-minute offsets in minute mode use Common's local phase. Neither path adds the offset directly to an extreme instant. The caller should refresh when the civil offset or system time changes.

## Period catalogue

The [42 rules](../src/periods.hpp) match case-insensitive two- or three-letter languages with an optional immediately following two- or three-letter territory. A hyphen or underscore separates components. Codeset and modifier suffixes never select a byte encoding. A regional match takes precedence over a language default, then AM/PM. Script and modifier variants do not have separate rules. The `nan` rule uses the Latin wording recorded for `nan_TW@latin`.

The `ja` and `zh` prefixes touch the first digit horizontally. Others follow a space. Vertical layouts place each field on its own line. Numbers use ASCII digits. The catalogue intentionally stays identical across machines. Its coverage is finite. It does not automatically pick up new operating-system translations. Empty labels would make noon and midnight indistinguishable, so Breton uses visible AM/PM.
