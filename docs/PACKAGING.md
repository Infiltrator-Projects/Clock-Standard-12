# Packaging and installation

The package `infiltrator-clock-standard-12` owns exactly two files.

- `/System/Resources/Clocks/Standard 12-Hour Clock.so`
- `/System/Resources/Documentation/Clock-Standard-12.pdf`

It declares `Replaces: infiltrator-calendar-resources` to transfer the existing module. There are no maintainer scripts or runtime package requirements. Both packages are checked for ICU dependencies and embedded ICU loader names. Common remains a pinned build input.

| Command | Result |
| --- | --- |
| `make deb` | Portable amd64, GCC -O2, generic tuning and LTO |
| `make native-deb` | Native CPU, -O3, LTO and profile feedback, version suffix +native1 |
| `make release` | Portable package and text-only network installer in an empty dist directory |

The installer accepts `--profile aggressive` (default), `--profile native` (local tuning without PGO) and `--profile portable`. Native and aggressive packages share the +native1 convention. The aggressive build instruments a separate training executable, exercises 172,800 callbacks and requires measured profile data. The same provider object path is recompiled with feedback for the final link.

The installer fetches the exact provider commit and checks its Common submodule URL and gitlink. It verifies both checkouts and version. The native download therefore requires network access. The installed module is offline.

```sh
bash clock-standard-12-1.0.16-native-installer.run --build-only --output ./packages
```

Build-only requires the toolchain to be present. A normal install can provision missing build tools through apt and install the resulting package through sudo. The OS installation worker may pass `--system-package-mode`. Use `--jobs N` to override build parallelism.

CI qualifies the portable archive, runs the exact downloader in build-only mode and verifies the native archive. Only main can publish. Common's existing publication helper verifies the upload contract and refuses to replace an unrelated tag or an already published release.

## Regenerating the manual

This step is for documentation authors. Ordinary builds and installations use the checked-in PDF and require no new tools. The authoring workstation needs the pinned Common submodule, jq, Ghostscript, Fontconfig, FontTools, Liberation Sans Bold, Inkscape, qpdf and Poppler utilities.

From the repository root, run `bash docs/render-guide.sh`. It calls the pinned Common renderer on [GUIDE.json](GUIDE.json) and places [the diagram](ILLUSTRATION.svg) in the reserved space. It checks the page count, text boundaries, PDF structure and diagram labels. Review `build/GUIDE.pdf` at full size, including midnight, noon and the dial at 6:45:09 PM.

After reviewing the page, copy it to `docs/GUIDE.pdf` and run `bash tools/refresh-inputs.sh`. Check the changed hashes and run `make check`. Packaging uses Common's guide helper and compares the result byte for byte with the reviewed PDF.
