# MS Saga decompilation progress

Last cycle: 2026-12-06 14:42 (written by `tools/cycle.py`). Counts include each module's libgcc/SDK objects. "Non-matching C" are functions kept as readable C that does not match byte for byte (`config/nonmatching.txt`, `tools/accept.py`); they are not in the matching counts.

| Module | Verified | Matching functions | Non-matching C | Code bytes | Done |
|---|---|---|---|---|---|
| main executable | OK | 693 / 706 | 1 | 188960 / 190784 | 99.0% |
| staff | OK | 53 / 53 | 0 | 12080 / 12080 | 100.0% |
| title | OK | 279 / 279 | 0 | 97872 / 97872 | 100.0% |
| emov | OK | 142 / 142 | 0 | 54748 / 54748 | 100.0% |
| sub | OK | 585 / 585 | 0 | 188144 / 188144 | 100.0% |
| sento | OK | 895 / 896 | 1 | 492088 / 494152 | 99.6% |
| bmap | OK | 1213 / 1216 | 0 | 453720 / 455592 | 99.6% |
| fmap | OK | 1030 / 1034 | 0 | 389072 / 394528 | 98.6% |
| tmap | OK | 1240 / 1243 | 0 | 439016 / 443896 | 98.9% |
| **total** | OK | 6130 / 6154 | 2 | 2315700 / 2331796 | 99.3% |
