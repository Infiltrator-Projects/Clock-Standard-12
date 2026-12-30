> Historical record from an earlier revision. Its test paths, dependencies and results belong to that revision. See the [current reference and test scope](reference/COVERAGE.md).

# Review findings and regression checks

This review covers Clock-Standard-12. The baseline is [1.0.13](https://github.com/Infiltrator-Projects/Clock-Standard-12/tree/78c1788581126e1d3f2eae76615d14997c9da4c1). The Common gitlink is unchanged.

| Observed behaviour | Change in this version | Check |
| --- | --- | --- |
| Dropping the codeset could return a label Common refused as invalid UTF-8 | Compiled UTF-8 terms, direct output after capacity check | Real consumer, public ABI, 191 reference rows |
| Dropping the Latin modifier lost the Southern Min wording | Explicit nan rule | Both half-days and four layouts |
| A whitespace-only term made Breton noon and midnight identical | Visible AM/PM fallback | Two Breton spellings |
| A build stamp could survive the module it represented | Direct target for the path including spaces | Delete the output and rebuild |
| Common input changes could leave an old archive | Invoke Common's own dependency checks | Rebuild on source changes |
| The authority target silently accepted zero cases | Civil oracle plus nonempty period references | Assert counts and fail missing inputs |
| The shared packaging template assumed a libc dependency | Local package builder with ELF and control checks | Inspect both stripped modules and archives |

[Measurements and trade-offs](COMPARISON.md) · [Historical evidence](https://github.com/Infiltrator-Projects/Clock-Standard-12/blob/78c1788581126e1d3f2eae76615d14997c9da4c1/FORENSIC-AUDIT.json)
