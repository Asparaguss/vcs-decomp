# Intermediate candidate batch (wave 1)

**608 verified functions · 49,592 bytes** of additional byte-exact, plain-C++ reconstructions
for unindexed gap ranges of ULUS10160 v1.03, produced by a 64-session DeepSeek V4.1 Flash (1214)
swarm on a private 16-core box and independently re-verified with the **unmodified**
SN Systems PSP SNC 1.2.7503.0 driver
(`b02e70f0319f1309171deeac730e6b821a0a91afb536e65ee61e2a85962621c2`).

- `manifest.json` — one entry per verified function: `addr`, `size`, `name`, `profile`, `sha256`, `source`.
- `0xXXXXXXXX.cpp` — one `extern "C"` function per file. Relative includes use `../../src/...`,
  so each file resolves both from `candidates/wave1/` and from a future `src/<unit>/`
  directory two levels below the repository root.

## Verification and filtering

1. The swarm reported 1,150 unique candidates. Each was recompiled with the unmodified
   `pspsnc.exe` under its recorded profile flags and compared against the pinned
   unrelocated module
   (`85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f`):
   function size, instruction bytes (skipping relocation sites, with GP-relative
   `R_MIPS_GPREL16` offsets checked via opcode/register bits), and ordered non-GP
   relocation `(site, type)` triples against `.rel.text`. Addresses were checked
   non-overlapping with every span in `progress.csv`.
2. 1,142 passed compilation/byte checks; **534 of those were dropped** because they used
   inline assembly, `.include` of raw `.inc` instruction bodies, or other non-portable
   assembly tricks forbidden by `CONTRIBUTING.md`. The remaining **608 plain C++**
   functions (49,592 bytes) are in this batch; 8 reported candidates failed verification.
3. Compiler introspection (`-tr19`, `-tr8` traces and a hooked `pspcor` diagnostic build)
   was used during exploration only; no candidate here depends on a modified compiler,
   edited object, inline assembly, or forced relocation.

## Status

Published totals (`progress.csv`, `config/checksums.json`, `config/sources.json`,
`README.md`) are intentionally unchanged, so
`python tools/check.py --reference <ULUS10160_EBOOT.BIN>` still passes on this PR.
Maintainers can stage verified entries into `src/`, `unit.json`, `config/sources.json`,
`config/checksums.json` and `progress.csv` after full checkpoint verification.
