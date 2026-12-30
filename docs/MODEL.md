# Standard 12-Hour Clock · model

[Complete reference](reference/README.md) · [Rebuild and test](reference/REBUILD.md) · [Coverage register](reference/COVERAGE.md)

A twelve-hour clock reuses the same numeral before and after noon. The day-period marker resolves the ambiguity. Ante meridiem precedes noon and post meridiem follows it. Conventions for exactly twelve require special care in software and printed schedules.

Split P into sexagesimal fields. PM holds for hours 12–23. Set h=1+((hour+11) mod 12). Thus both midnight and noon show 12. For inversion take (h mod 12)+12×PM. Fine mode uses whole seconds. Coarse mode truncates to minutes. A marker changes together with the hour and does not require its own timer.
