# Contributing

Useful contributions include corrections to types or names, evidence about the PSP compiler, and readable C++ that resolves a [known mismatch](docs/progress.md#known-mismatches).

1. Search [progress.csv](progress.csv) by function name or address. Check the corresponding source directory and its `unit.json`.
2. Run `python tools/check.py` on a clean checkout before editing. The snapshot checks are intentionally pinned. They will report changes to tracked source files.
3. Keep the change focused. Explain the behavior in ordinary C++ and record any assumptions about layout, signedness, calling convention or side effects.
4. In your issue or pull request, include the address, compiler version, flags, checks you ran and remaining differences. If the required toolchain is unavailable, describe the evidence you do have.

## Testing a change

The [verification guide](docs/verification.md) covers the quick checks and the [complete 0232 replay](docs/verification.md#checkpoint-verification). Run the replay from an unchanged checkout with local inputs outside the repository.

- **Before editing**, reproduce the [compiler output for one file](docs/verification.md#3-compare-compiler-output) if you have the matching compiler. The snapshot checks and full replay require the reviewed source hashes.
- **After editing**, compile your changed file separately with its [recorded flags](config/profiles.json). Report the first differing instruction or relocation, even if [objdiff](docs/verification.md#comparing-objects-with-objdiff) rounds the score to 100%.
- **For runtime tests**, describe the inputs, expected result and observable side effects. See the [PPSSPPHeadless setup](docs/verification.md#running-isolated-tests-in-ppssppheadless) and [stack boundary example](docs/verification.md#testing-a-stack-limit). If you ran a guest, report each CPU backend and link address separately.

You can submit a near match or a test case without running the full replay. Leave the published checksums and totals unchanged. Maintainers update them after [checkpoint verification](docs/verification.md#checkpoint-verification).

## What to include

- Original source changes, short reproductions using your own inputs, and links to public technical references.
- For a behavior change, a test case that distinguishes it from a plausible wrong implementation.

## What to leave out

- Game images, executables, extracted assets, binary patches, proprietary tools, SDK files, leaked source and links to unauthorized copies.
- Copied instruction bodies, inline assembly used to force a match, edited objects or ignored relocations.
- Personal paths, credentials, private logs, verification work directories and unredacted dumps.
