> These timings describe a prior release. For the current workload see the [benchmark procedure](reference/REBUILD.md).

# What changed in 1.0.15

The trial compared rebuilt [1.0.13](https://github.com/Infiltrator-Projects/Clock-Standard-12/tree/78c1788581126e1d3f2eae76615d14997c9da4c1) and the C++20 provider using the same Common revision and host. Both gave the same civil times and delays. The largest improvement was a consistent, readable AM/PM label for each tested language.

The [1.0.14 release](https://github.com/Infiltrator-Projects/Clock-Standard-12/commit/cf8b193ba68e4977feb9d01c9dbaf04cc6dd5764) changed the ICU checks, documentation and package version during this comparison. I rebuilt both profiles from that commit. The stripped modules were byte-for-byte identical to their 1.0.13 counterparts on this host. The comparison therefore applies to the code on 1.0.14 as well. The candidate retains the ICU checks on both packages.

## Correctness and installed footprint

| Check | 1.0.13 | C++20 |
| --- | ---: | ---: |
| Original native fixtures passed | 164 / 164 | 164 / 164 |
| Independently calculated displays passed | 346,536 / 346,536 | 346,536 / 346,536 |
| Independently checked delays passed | 173,268 / 173,268 | 173,268 / 173,268 |
| Locale calls accepted by Common | 1,400 / 1,528 | 1,528 / 1,528 |
| Exact labels and layouts under the visible-label rule | 1,376 / 1,528 | 1,528 / 1,528 |
| Shared libraries required by installed module | libc.so.6 | None |
| Stripped module, portable and native | 14,304 bytes | 13,504 bytes |
| Guide | 4,735 bytes | 3,639 bytes |
| Total installed file contents | 19,039 bytes | 17,143 bytes |

The two locale rows overlap. In 1.0.13 there were 128 refused calls, eight incorrect Latin-script Southern Min labels, and 16 accepted Breton readings with invisible labels. The earlier host comparison counted only the first 136 issues. The new acceptance rule also requires visible, distinct periods. The original returned exactly the host's space character for Breton. The C++20 provider deliberately supplies AM/PM in this case. The host comparison and the fixed reference tests answer different questions.

The byte totals cover file contents, excluding filesystem allocation and package metadata. Compression can move in either direction. In the initial comparison the native trial archives measured 7,492 and 7,512 bytes, a 20-byte increase. Debian control data and compression vary between commits. These archive sizes are specific to the trial.

## Performance on the review host

Median nanoseconds per call through the same public Common wrapper. Smaller is better.

| Operation | Portable C | Portable C++20 | Native C | Native C++20 |
| --- | ---: | ---: | ---: | ---: |
| Format with no locale | 243.04 | 74.97 | 213.20 | 66.10 |
| Format with en_AU | 12,748.87 | 81.26 | 12,188.87 | 70.77 |
| Format with ja_JP.UTF-8 | 265.64 | 96.29 | 210.61 | 76.94 |
| Compute next tick | 7.85 | 6.27 | 8.09 | 6.99 |

Debian 13, GCC/G++ 14.2, glibc 2.41, x86-64 virtualised Xeon Platinum 8573C, 29 December 2026. A single test process was pinned to logical CPU 2. Each test warmed both modules over 10,000 calls and alternated execution order over nine pairs of 200,000 calls, with matching checksums. These are locally built, stripped modules extracted from packages. CPU load and host locale storage affect the result. The two tick ranges overlap. Treat the tick result as comparable. The en_AU time reflects the old per-call locale lookup on this particular host. A faster callback does not mean the desktop repaints at a faster rate.

## Trade-off

The embedded catalogue works offline and gives identical readings without installed language packs. Updating language conventions now requires a reviewed provider change. A host with an unlisted language may have a localised term that the provider cannot supply.

[Full measurements](../VALIDATION-RESULTS.json) · [Reproduction](VALIDATION.md) · [Implementation](../src/provider.cpp)
