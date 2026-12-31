# Wave 1 candidate functions (maintainer hand-off)

608 plain-C++ functions / 49,592 bytes (525 distinct new functions / 48,276 bytes after
deduplicating by original body + relocations against each other and against the checkpoint),
reconstructed from unindexed gap ranges of ULUS10160 v1.03.

- `manifest.json` — `addr`, `size`, `name`, `profile`, `sha256`, `source` for each entry.
- `0xXXXXXXXX.cpp` — one `extern "C"` function per file, using `../../src/...` includes.

Verified with unmodified SN Systems PSP SNC 1.2.7503.0 against the pinned unrelocated module
(`85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f`): size, instruction
bytes (accounting for linker-resolved `R_MIPS_GPREL16`), and ordered non-GP relocations.
Inline-assembly / `.inc` candidates were excluded.

Published totals, `progress.csv`, `config/checksums.json`, `config/sources.json` and `src/`
are intentionally untouched so `python tools/check.py --reference ...` still passes.
