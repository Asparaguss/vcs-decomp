# SN Systems PSP SNC 1.2.7503.0 codegen probe (research evidence)

Diagnostic-only tooling for observing how the checkpoint compiler allocates registers and
schedules instructions. Requires your own legally obtained copy of `pspsnc 1.2.7503.0` and
your own copy of the game; **no compiler binaries, patched executables, game images, or
extracted assets are included**.

> `CONTRIBUTING.md` excludes proprietary tools, binary patches, edited objects and forced
> matches. This directory is submitted as **evidence about the PSP compiler** only. Nothing
> here changes the published snapshot or earns match credit; any accepted match must still
> compile under an unmodified driver and pass the full checkpoint replay. Maintainers are
> free to reject this directory outright.

## Pipeline discovered

`pspsnc.exe` -> `pspcfe.exe` (front end, emits `.B`/`.s`) -> `pspcor.exe` (code generator:
GRA/LRA + instruction scheduler) -> `pspas.exe` (assembler). All `-O2` profiles in
`config/profiles.json` use `pspcor.exe` (PE32 i386, image base `0x400000`, no symbols).

Key RVAs in `pspcor.exe` (found via string xrefs):

| RVA | Routine | Role |
| --- | --- | --- |
| `0x2741c` | `CG_Schedule` | instruction scheduler (passes 1/2/3) |
| `0x5b057` | `GRA_Color` | global register allocator |
| `0x58a61` | `Spill_LR` | spill insertion |
| `0x736bf` | `LRA_AssignReg` | local register assignment |
| `0xcd3a0` | `sched` control value | `-Xsched=0..2` |
| `0xcd2c8` | `reg` control value | `-Xreg=0..3` |
| `0x132bc` | current routine descriptor | yields routine name |

The unmodified compiler also has built-in `-trN` dumps: `-tr8` (TN/XTN/alias vectors),
`-tr14` (LRA), `-tr19` (pre/post-schedule instruction order, live ranges, register pressure,
`crit_path_len`).

## Files

- `snc_patch.py` — appends a static import of `snc_hook.dll` to a **copy** of `pspcor.exe`
  in a private toolchain directory (`--src`, `--dst`). The original compiler is untouched.
- `snc_hook.c` — i686 Windows DLL that installs detours on the four routines above to log
  scheduling passes, GRA/LRA decisions and control-variable values; optional `SNC_FORCE_FILE`
  rules (`name [pass] [sched] [reg] [lra_reg]`) allow what-if register/scheduler experiments.

Build (on a machine with an i686 MinGW cross-compiler):

```sh
python3 snc_patch.py --src <your-own-snc-dir> --dst <private-hooked-copy>
i686-w64-mingw32-gcc -O2 -shared -o <private-hooked-copy>/snc_hook.dll snc_hook.c
SNC_HOOKS=15 SNC_HOOK_LOG=<log> <private-hooked-copy>/pspsnc.exe -O2 -g -G8 -c <unit.cpp> -o <unit.o>
```

`SNC_HOOKS` bitmask: 1 `CG_Schedule`, 2 `GRA_Color`, 4 `Spill_LR`, 8 `LRA_AssignReg`.

## Observed impact

Selective `-Xsched` / LRA register overrides at runtime can change individual functions'
instruction order and register assignment without changing source or flags — useful for
diagnosing why a candidate C++ function differs from the original, but **not** a way to
produce accepted matches. Published totals and checksums are unchanged by this directory.
