# Source record

The 1.0.15 candidate is based on [1.0.14](https://github.com/Infiltrator-Projects/Clock-Standard-12/commit/cf8b193ba68e4977feb9d01c9dbaf04cc6dd5764). It retains explicit ICU checks on the portable and native packages and has no ICU build dependency. The C++20 implementation supersedes the C provider at [version 1.0.13](https://github.com/Infiltrator-Projects/Clock-Standard-12/tree/78c1788581126e1d3f2eae76615d14997c9da4c1). It preserves the resource identity, ELF version, canonical paths, time units and callback signatures. Both historical JSON fixture families and their executable argument files are retained unchanged.

The [original extraction record](https://github.com/Infiltrator-Projects/Clock-Standard-12/blob/78c1788581126e1d3f2eae76615d14997c9da4c1/SOURCE.md) describes the 1.19.78 extraction in 2026. Current builds use the unchanged [Common 1.19.98 submodule](https://github.com/Infiltrator-Projects/Libraries/tree/d86d4861c71677421f9e2ce2eb9899d02f3164ed). The public headers and civil-day helper are build inputs. The clock owns its wording and scheduling.

[Source inventory](SOURCE-MANIFEST.json) · [Provider and test hashes](docs/PROVIDER.sha256) · [Shared release input hashes](docs/RELEASE.sha256)

The period reference data comes from a capture of 191 available locale names on Debian 13, glibc 2.41. The terms were read as wide characters and recorded in UTF-8. Empty and whitespace-only terms use AM/PM. Japanese and Chinese placement follows the documented provider rules. Runtime builds never fetch or regenerate this data.

The illustrated PDF is a reviewed release input. Its companion [guide record](docs/GUIDE.json) describes the content. Update the guide and record together. After reviewing intentional changes to source or fixtures, run `bash tools/refresh-inputs.sh`, examine the diff and rerun `make check`. The release verifies both manifests. The version and source revision in the Debian control data identify the build.
