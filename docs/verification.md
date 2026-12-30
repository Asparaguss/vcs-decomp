# Verifying a snapshot

To check a new function under `candidates/`, use the [candidate checker](candidates.md). The snapshot and checkpoint commands below reproduce already published results.

The quick checks below use Python 3.10 or later. The [full replay](#checkpoint-verification) requires Windows, WSL2 and the pinned tools. All commands run from the repository root. Verification runs offline.

## 1. Check the source and index

```sh
python tools/check.py
```

This checks [source hashes](../config/sources.json), function addresses, nonoverlapping ranges, profile assignments and the [coverage totals](progress.md). The hashes cover the public files, including the public versions of `unit.json`. Internal evidence paths have been removed from those descriptors. The C++ files and headers retain their original line endings.

## 2. Compare the reference module

If you have the matching module from your own copy of the game, supply its path outside the checkout.

```sh
python tools/check.py --reference /path/to/ULUS10160_EBOOT.BIN
```

| Reference | Value |
| --- | --- |
| Disc | US, ULUS10160, version 1.03 |
| Input | Unrelocated PSP module, 4,612,336 bytes |
| SHA-256 | `85c5e172fa0207086b72a37649e9a10d47845f0866b0dee179c48d930e43d17f` |
| Address of the first instruction | `0x08804000` |
| File offset of the first instruction | `0x80` |

The tool verifies the whole module digest before reading the 3,255 target ranges in [progress.csv](../progress.csv). This establishes the identity of the comparison target, including the four ranges still being worked on.

## 3. Compare compiler output

The checkpoint uses the unmodified **SN Systems PSP SNC 1.2.7503.0** toolchain. The compiler version and global settings used to build the retail game remain unconfirmed. This snapshot records 24 [compiler profiles](../config/profiles.json) across 595 C++ translation units.

On Windows, with your own installation of the checkpoint compiler, run a single translation unit first. Replace the sample path with the path to your driver.

```powershell
python tools/compare.py --compiler C:/tools/pspsnc.exe --unit src/radaricons/radar_icons.cpp
python tools/compare.py --compiler C:/tools/pspsnc.exe
```

The second command compiles every translation unit. Objects are temporary. Keep the installation and temporary directory paths short for the legacy assembler. The script checks the driver hash. Keep the matching front end, back end, assembler and supporting DLLs together.

One known diagnostic in [partFacing](../src/level_facing/facing.cpp) concerns the variable `extra`. The enclosing `flags & 0x600` condition guarantees at least one of the two assignments runs before the first read. The checkpoint checks this implication for all relevant flag combinations.

If you already have the unmodified objects in a directory laid out as `objects/radaricons/radar_icons.o` and so on, you can compare them directly.

```sh
python tools/compare.py --objects /path/to/objects
```

[checksums.json](../config/checksums.json) stores three SHA-256 digests per address in this order.

1. The original, unrelocated function range.
2. The compiler's function body before linking.
3. Its ordered relocations, serialized as compact JSON triples of byte offset, relocation type and symbol name. Local switch table names are kept as emitted by SNC.

The comparison covers named entries in the index. It does not compare the entire object container, debug records, unindexed local helpers or the final linked executable. Reproducing checkpoint objects also reproduces the four known mismatches. Neither command grants additional match credit.

## Checkpoint verification

One invocation of the [verification runner](../verification/run.py) rebuilds the 0230 baseline, verifies **0232** with its six reviewed groups, then uses that result as the baseline for the five groups added in **0234**. Each checkpoint requires its own review records, two clean builds, independent audits, guest tests, corruption checks and regressions. Independent human or agent review is still required for any new source or harness. A replay awards no new credit.

### Disc compatibility

Supply a local ISO and its original **unrelocated** module as separate inputs. The retail ISO contains a wrapped EBOOT. A raw copy of that file, a relocated memory image or a truncated ELF will fail the module hash. The runner does not extract the module. Use a matching module already obtained from your own copy, such as a PPSSPP module dump with the size and hash in [section 2](#2-compare-the-reference-module).

PowerShell, from the checkout root with Python 3.11 or newer:

```powershell
$disc = @('--iso', 'C:\inputs\vcs.iso', '--module', 'C:\inputs\ULUS10160_EBOOT.BIN')
python -I -B verification/run.py @disc --check-disc
```

The default check requires an exact 1,696,006,144-byte ISO with SHA-256 `f23bd934a9014493524a3d25d1b3a20aa6ee84ef419fdbd8f73d14dc46b38234`. If only the whole-disc hash differs, try the separate compatibility mode.

```powershell
python -I -B verification/run.py @disc --check-disc --compatible-disc
```

This checks the ISO9660 structure, disc size and layout, the exact positions, sizes and hashes of UMD_DATA.BIN, PARAM.SFO, EBOOT.BIN and BOOT.BIN, the module header and trailer, and the complete unrelocated module. A compatible result records `whole_disc_exact: false`. Differences elsewhere on the disc remain unverified. Neither mode edits the ISO.

### Choose a WSL2 distribution

The full replay runs on 64-bit Windows with Python 3.11 or newer and WSL2. It uses the Windows default WSL distribution unless `--wsl-distro NAME` is supplied. The selected distribution stays the same for every emulator session, guest batch and regression suite in that run. The Windows default is left unchanged.

Use Ubuntu or another WSL2 distribution that can run the included [Linux x86-64 PPSSPPHeadless build](../verification/ppsspp/). It needs Python 3, `nice`, a compatible glibc runtime, the C++ and GCC runtime libraries, OpenGL and zlib. The checkout and work directory must be visible from WSL. Each run uses a private WSL cache and disposable guest directories. No graphical emulator or physical PSP is required.

On Ubuntu, Debian or Kali, the dependencies can be installed from the distribution's shell.

```sh
sudo apt update
sudo apt install python3 coreutils libgl1 zlib1g libgcc-s1 libstdc++6
```

In PowerShell, list the registered distributions and confirm that the selected one shows version 2. Run the preflight with the default distribution or use the exact name from the list.

```powershell
wsl.exe --list --verbose
python -I -B verification/run.py --check-wsl
python -I -B verification/run.py --check-wsl --wsl-distro Ubuntu
```

The preflight prints the selected distribution and checks that WSL can access the checkout, launch Python through `nice` and locate the pinned binary. When `ldd` is available, it also checks shared library resolution. No game files or compiler are needed for this step. The full replay repeats the preflight automatically.

### Full replay

Complete [WSL2 setup](#choose-a-wsl2-distribution) first. Python 3.14 was used for the Windows runs.

Place the following inputs outside the checkout. The runner checks the [pinned SHA-256 values](../verification/kit/work/vcs/engine/clean/tools/objects.py) before using any tool.

| Tool | Required input |
| --- | --- |
| SN Systems PSP SNC 1.2.7503.0 | Original `pspsnc_1.2.7503.0.tar.gz` from the [decomp.me compiler repository](https://github.com/decompme/compilers) · [release archive](https://github.com/decompme/compilers/releases/download/compilers/pspsnc_1.2.7503.0.tar.gz). Use only with appropriate permission. |
| [objdiff 3.8.3](https://github.com/encounter/objdiff/releases/tag/v3.8.3) | Windows x86-64 CLI executable |
| [Zig 0.13.0](https://ziglang.org/download/#release-0.13.0) | Windows x86-64 `zig.exe` |

Keep paths short for the legacy assembler. Choose a new work directory outside the clone on a Windows drive visible to WSL. Allow about 25 GB of free space for the baseline, both checkpoints and temporary files. The following command uses the same `$disc` arguments as above.

```powershell
python -I -B verification/run.py @disc `
  --snc C:\inputs\pspsnc_1.2.7503.0.tar.gz `
  --objdiff C:\inputs\objdiff-cli.exe `
  --zig C:\inputs\zig.exe --work C:\vcs-test01
```

To select a specific distribution, append `--wsl-distro Ubuntu` to the full command, substituting the name from `wsl.exe --list --verbose`. A preflight selection applies only to that invocation. Append `--compatible-disc` if the separate compatibility check succeeded.

After both checkpoints pass, the runner writes `passed.json` in the work directory. Its `checkpoints` field contains separate results for 0232 and 0234. The `wsl_distro` field records the selected distribution. On failure, inspect `b/logs` for the 0230 baseline, `c/logs` for 0232 or `d/logs` for 0234. Keep the whole directory private. It contains local inputs, compiler tools, test programs and diagnostic output. Reruns require a fresh directory.

The [verification manifest](../verification/manifest.json) pins the harness and fixtures. Original instruction and memory views are regenerated from the supplied module. Twelve historical SNC object fixtures are included for the independent audit. All non-debug sections, symbols, instructions and relocations are checked across checkouts. Same-directory repeat builds retain the original timestamp-only exception. Guest result markers depend on local provenance. The runner checks each fresh marker and the full guest image, accounting for the changing token only in diagnostic strings during a separate historical comparison.

### Reviewing and comparing builds

1. Review the C++ and test harness independently. Check the calling convention, types, ownership, structure offsets and side effects. Derive expected results separately from the candidate.
2. Compile the candidate twice with unmodified SNC and the same profile. Preserve both objects. In the same checkout, only the known four-byte timestamp in the unallocated `.debug_srcinfo` section may differ between builds. Compare the original instruction bytes without editing either object.
3. Check every instruction through the return delay slot. Verify each relocation's site, type, segment, symbol, target and addend against the original module. Reject missing or additional fixups. Check signed displacements from the global pointer as well.
4. Link the reconstructed ranges with Zig 0.13.0's LLD at **0x08804000** and **0x0880c000**. Check symbol positions, sizes and resolved bytes against the expected image at each base. Unimplemented regions use `0xa5` fill and earn no credit. Repeating the link catches references that happen to work only at one address.

### Comparing objects with objdiff

After the byte and relocation checks pass, prepare two comparable MIPS relocatable objects. Put the verified reference functions and their validated relocations in `target.o` and the corresponding compiler functions in `compiled.o`. Use the same symbol names and layout on both sides. Keep the original compiler output separate.

Run [objdiff](https://github.com/encounter/objdiff) **3.8.3** in the directory containing the pair.

```sh
objdiff-cli diff -1 target.o -2 compiled.o --format json -o diff.json
```

In `diff.json`, find every expected function by name in `left.symbols`. Each must be present with a numeric `match_percent` of exactly `100.0`. A rounded display score can hide differences. The score is a cross-check and cannot override a byte or relocation failure.

### Running isolated tests in PPSSPPHeadless

The project uses the Linux x86-64 [PPSSPPHeadless build from revision 29f0a23](https://github.com/hrydgard/ppsspp/tree/29f0a23d470b160606fe0c25f0f663baa3b8d226) under WSL2. Graphics are disabled and the emulated CPU runs at **333 MHz**.

Each guest is a small standalone PSP ELF that sets up the inputs, calls the routine, checks its return value, memory writes and modeled service calls, and prints a case-specific result. Run the same cases against the original routine and each of the two independent compilations. Repeat at both link addresses. During checkpoint verification, repeat the tests with freshly linked code from both clean builds.

The following Bash example runs one prepared guest on both CPU backends. Put `PPSSPPHeadless` on your path and substitute the absolute path to your guest. The example creates a separate temporary home and Memory Stick for each run and leaves the logs there for inspection.

```bash
set -eu
guest=/absolute/path/to/test.elf
for cpu in interpreter jit; do
    work=$(mktemp -d)
    mkdir -p "$work"/{memstick,config,cache,data,tmp}
    echo "$cpu logs in $work"
    HOME="$work" XDG_CONFIG_HOME="$work/config" XDG_CACHE_HOME="$work/cache" \
    XDG_DATA_HOME="$work/data" TMPDIR="$work/tmp" \
    timeout 60s PPSSPPHeadless --graphics=null --cpu="$cpu" --cpu-mhz=333 \
        --memstick="$work/memstick" --timeout=30 --timeout-wall=45 "$guest" \
        >"$work/stdout.log" 2>"$work/stderr.log"
    cat "$work/stdout.log"
done
```

**A zero exit status alone is insufficient.** For each run, require exactly the expected result marker in standard output and no timeout in either log. Include a smoke test and a negative control with a deliberately wrong expected answer. The negative control must produce its designated mismatch marker. Compare the complete set of cases, backends and markers with the test plan so a skipped case cannot pass silently.

### Testing a stack limit

[`reserveScriptStack`](../src/script_api/api.cpp) at `0x088064c0` allows at most 2,048 occupied and requested slots combined. Hold the request constant and change only the occupied count.

| Occupied | Requested | Expected return | Expected service call |
| ---: | ---: | ---: | --- |
| 4 | 2,044 | 1 | Call `ensureStack` |
| 5 | 2,044 | 0 | No call and no writes |

A faulty implementation that assumes four occupied slots passes the first case. The second catches it even if the original tests already visited every basic block.

### Final audits and regressions

Maintainers repeat the full build twice without caches, audit both outputs independently, compare the stable files and confirm that no previous match was lost. Deliberate corruptions must be rejected and all regression suites must pass before the checkpoint receives credit.

| Clean builds | Stable files in agreement | Pilot checks passed | Linked checks passed | Preflight inputs rejected as expected |
| --- | ---: | ---: | ---: | ---: |
| 0231 and 0232 | 607 | 1,224 | 816 | 3,557 |
| 0233 and 0234 | 612 | 1,020 | 680 | 369 |

Both independent audits passed for each pair of builds. Each checkpoint also passed six corruption suites and 140 regression checks across 11 suites.

These tests cover selected routines with modeled dependencies. The startup tests assume aligned input. Neither checkpoint includes a whole-game run, hardware validation or complete executable rebuild.
