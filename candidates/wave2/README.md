# Wave 2 candidate functions (maintainer hand-off)

145 plain-C++ functions / 23,448 bytes (128 genuinely new distinct functions / 23,312 bytes
after deduplicating against the checkpoint and wave 1), disjoint from the 608 entries in
`candidates/wave1/` (PR #2). Reconstructed from unindexed gap ranges of ULUS10160 v1.03.

- `manifest.json` — `addr`, `size`, `name`, `profile`, `sha256`, `source` for each entry.
- `0xXXXXXXXX.cpp` — one `extern "C"` function per file, using `../../src/...` includes.

Verified with unmodified SN Systems PSP SNC 1.2.7503.0 against the pinned unrelocated module
(`85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f`): size, instruction
bytes (accounting for linker-resolved `R_MIPS_GPREL16`), and ordered non-GP relocations.
Inline-assembly / `.inc` candidates were excluded. Published totals, `progress.csv`,
`config/checksums.json`, `config/sources.json` and `src/` are untouched so
`python tools/check.py --reference ...` still passes.
