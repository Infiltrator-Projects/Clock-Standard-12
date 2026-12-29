# Architecture

The two entry points in [provider.cpp](../src/provider.cpp) expose immutable metadata and an immutable operation table. Common discovers the module by ID. The public ABI uses C linkage. No C++ object, exception or allocation crosses it.

| Owner | Responsibility |
| --- | --- |
| Application | Instant, civil UTC offset including daylight saving, language, layout, timer and repaint |
| Existing Common interface | Discovery, ABI definitions, local day phase and validation in the consuming application |
| [Clock](../src/clock.hpp) | Convert phase to hour, minute, second and half-day. Compute next visible delay |
| [Period catalogue](../src/periods.hpp) | Match language and territory to UTF-8 text and placement |
| [Formatter](../src/format.hpp) | Preflight capacity and write complete readings to the caller's span |

## Why the module can stand alone

The unchanged Common submodule supplies headers and a static archive at build time. Link-time optimisation and section collection keep only reachable code. No default runtime is linked into the module. [ELF verification](../tools/check-elf.sh) rejects library dependencies, imports, startup or teardown code and accidental public exports. The separate host tests and training executable can use runtime services.

## Fixed storage and concurrency

The compiler builds a sorted key index and a single byte pool. Each entry stores offsets and byte counts, avoiding a table of relocatable string pointers. Lookup reads a bounded tag prefix. The formatter computes the exact number of bytes from the fields, separators and label before writing. Every failure precedes the first output store. On success the length excludes the final NUL. Calls share only constant data.

A null destination, missing callback context, zero capacity, non-finite coordinates or insufficient space fails explicitly. Finite coordinate values do not affect the reading. The optional length may be null. A failed delay leaves its destination unchanged.

## Incremental builds

Make tracks the actual filename including spaces. The Common sub-build evaluates its own dependencies on every invocation. A profile, tool or flag change updates the options stamp and rebuilds both sides. The stamp records configuration only. A missing shared object always relinks.
