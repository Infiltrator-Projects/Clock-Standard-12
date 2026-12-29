# Standard 12-Hour Clock

An InfiltratorOS clock resource for explicit 12-hour local civil time. The application supplies the instant and UTC offset. The module formats a reading and calculates when that reading will change.

| | |
| --- | --- |
| Stable ID | `standard-12` |
| ABI | Common clock provider v1, two C entry points |
| Implementation | C++20, fixed storage, integer time arithmetic |
| Installed module | `/System/Resources/Clocks/Standard 12-Hour Clock.so` |
| Installed guide | `/System/Resources/Documentation/Clock-Standard-12.pdf` |

At local 18:45:09 the English reading is **6:45:09 PM**, or **6:45 PM** when seconds are hidden. Japanese reads **午後6:45:09**. Midnight is **12:00 AM** and noon is **12:00 PM**. The generic OS-following setting `standard` remains separate.

[Illustrated guide](docs/GUIDE.pdf) · [Comparison with 1.0.13](docs/COMPARISON.md) · [Engineering index](docs/README.md)

## Runtime

The installed module has no dynamic library dependencies or imported symbols. It reads no locale files, starts no threads, allocates no heap storage and requires no coordinates or network access. It runs inside a compatible application. Its built-in period catalogue is versioned with the source. Unrecognised languages receive AM/PM.

## Build and check

Use Linux, GNU Make, Bash, matching GCC and G++ with C++20 and LTO support, Git, binutils and standard Debian build tools. Common 1.19.98 is a **build input** pinned by the submodule. The provider links the civil time helper statically. Test executables run in the host development environment.

```sh
git submodule update --init --depth 1 -- common
make -j4 check
make -j4 sanitise
```

The default target produces `build/Standard 12-Hour Clock.so`. Both `make check` and `make verify` run the original 164 fixtures, the civil clock comparison, period catalogue tests, error checks, concurrency checks and ELF inspection. [Reproduce the checks](docs/VALIDATION.md).

## Packages

Build from a clean committed tree. `make deb` builds portable amd64. `make native-deb` builds for this CPU using measured two-pass PGO. `make release` requires an empty `dist/` and produces the portable Debian package and a source-fetching native installer. No make target installs into the host system.

The installer checks the exact provider and Common revisions before building. Use `--build-only --output DIRECTORY` to produce and check a local package without installing it. [Build profiles and installation](docs/PACKAGING.md).

## Illustrated manual

The pinned Common renderer generates the manual from [GUIDE.json](docs/GUIDE.json). The [illustration](docs/ILLUSTRATION.svg) shows midnight, noon and the dial at 6:45:09 PM. Both packages include the same reviewed [PDF](docs/GUIDE.pdf). The [authoring tools](docs/PACKAGING.md#regenerating-the-manual) are only needed to edit the guide.

## Licence

GPL-3.0-or-later. See [LICENSE](LICENSE).
