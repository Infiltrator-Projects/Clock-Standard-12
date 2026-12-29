# Verification

Run from a clean checkout with Common initialised. Only the tests and the profiling executable link host runtime libraries.

```sh
make -j4 check
make -j4 sanitise
make -j4 release
```

The regular checks apply to both portable and native builds. Each package is unpacked and its stripped module checked again. The local lifecycle test uses a disposable dpkg root. GitHub runs the source downloader and checks the generated native package before publication.

## Why each check exists

- The 84 reference and 80 accuracy fixtures preserve the baseline. Missing input files or zero counts fail verification.
- The independent C++ consumer uses UTC whole seconds, an explicitly floored fraction, the supplied offset and the system civil formatter in the C locale. It compares every second of a day at UTC+11 with varying microseconds plus 26 boundary instants crossed with nine offsets, including signed extremes and offsets of -37 and +1 seconds. Four layouts and two delay modes give the totals in [the comparison](COMPARISON.md).
- Each delay must reach the next visible change. One millisecond earlier must fall short.
- [191 period reference rows](../tests/periods.tsv) exercise midnight, noon and four layouts. The expected labels are checked into source independently of the implementation table. The test reads no host language data. Removing a row, duplicate names, missing labels and identical AM/PM labels fail the check.
- Buffer tests exercise every insufficient capacity and the exact required capacity including NUL, both directly and through Common. Null pointers, optional lengths, non-finite coordinates and caller-owned output preservation are checked.
- Eight threads share one loaded module while mixing eight languages for 80,000 calls.
- The binary gate rejects unexpected exports, imports, linked libraries and dynamic initialisers. The package check also requires the expected version, revision, profile, digest, two-file payload and no package dependencies.
- `make audit-authorities` runs the independent civil and label comparisons. The authority for the period catalogue is the documented snapshot plus explicit product rules. This is a conventional civil clock, with no historical accuracy claim.

## Reproduction

For a side-by-side run, extract both Debian packages with `dpkg-deb -x` into separate directories. Set `old` and `new` to the absolute module paths, then run the following from the C++20 checkout.

```sh
make -j4 check build/benchmark
build/clock-contract "$old" --baseline
build/clock-contract "$new"
build/benchmark "$old" "$new"
```

The original exits nonzero on a host reproducing the label failures. The baseline option omits stricter direct-callback preconditions introduced in C++20. Both versions use the same clock and language reference values. The `--quick` flag skips the full day during development.

For an archive pair, use `bash tools/lifecycle.sh "$portable_deb" "$native_deb"`. It exercises transfer from the earlier combined package, a native upgrade, both removal orders and the installed modules in an isolated root. No host package is installed.

## Boundaries

The recorded local run used a workspace with one mapped user ID. The original root-owned packages were extracted and tested. The local dpkg ownership trial repacked identical payloads under the available owner. The GitHub job uses the original packages. AddressSanitizer and UndefinedBehaviorSanitizer passed locally. The process tracer prevented local LeakSanitizer execution. GitHub retains its default checks. No live desktop, other CPU architecture or complete translation catalogue is certified by these results.
