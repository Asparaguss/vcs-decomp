# Contributing

**New functions are welcome, including functions missing from [progress.csv](progress.csv).** The four [known mismatches](docs/progress.md#known-mismatches) are existing work in progress. You can also submit a near match, a test case, a correction to a type or name, or evidence about the PSP compiler.

For a first submission, follow the [worked example](examples/queue_pair/) and run the [candidate checker](docs/candidates.md). [AGENTS.md](AGENTS.md) gives coding agents the same workflow.

## Submit a new function

1. **Identify the target.** Use the US PSP release, ULUS10160 v1.03. Search [progress.csv](progress.csv) by address and check the surrounding ranges for overlap. The [function index](verification/kit/outputs/VCS-Research/clean-match-r1/reference/functions.csv) lists many more functions than the progress table. Its `pc` column uses hexadecimal addresses without the `0x` prefix.
2. **Check the boundaries.** Record the entry address and original size in bytes, including any return delay slot. If the entry is missing from the index, falls in an [unassigned range](verification/kit/outputs/VCS-Research/clean-match-r1/reference/unassigned.csv), or has a disputed extent, submit it with the evidence available. A call to the entry, control flow through the return, or a separately established next entry can help. Explain any uncertainty. The length of a compiled candidate alone cannot establish the original function size.
3. **Submit readable C++ on a branch of your fork.** A standalone candidate can go in `candidates/<area>/0x<address>.cpp`. Choose a descriptive area and use the eight-digit address. Include any small headers you wrote for the candidate. Place the batch manifest alongside the sources. Keep scratch builds, extracted game data and raw logs outside the repository.
4. **Describe dependencies.** Use the existing symbol if the address is already named, or choose a distinct working name. Identify calls and globals by symbol and target address where known. Reuse compatible declarations from [src/](src/) and explain any uncertain types, structure offsets, calling conventions, ownership or side effects. Include the actual emitted symbol if it differs from the C++ name.
5. **Open a pull request.** One function is enough. Include `candidates/<area>/manifest.json` with one entry per address. Record each result separately so individual candidates can be reviewed and accepted independently.

A proposed change to an existing unit can be made directly in its source file. For a new candidate, there is no need to create a `unit.json`, change [progress.csv](progress.csv), or regenerate the published hashes or totals. Maintainers handle integration and checkpoint metadata after review.

### What to put in the pull request

For a new candidate, adapt the [example manifest](examples/queue_pair/manifest.json) using the [JSON schema](docs/candidate.schema.json). Link the manifest in the PR and summarize the results. Use `null` for unresolved targets. Report the host environment, including Wine if used. If a check was skipped, say so. Corrections to existing units, documentation and research contributions can use the [PR template](.github/pull_request_template.md) without a candidate manifest.

## Test the candidate

Run `python tools/check.py` on a clean checkout before editing. The [full checkpoint replay](docs/verification.md#checkpoint-verification) verifies a pinned snapshot. It does not discover files under `candidates/`. A passing replay therefore gives no match credit to a new function. Editing tracked source can cause the snapshot check to fail as designed. Leave checkpoint hashes, review records, verification settings and totals unchanged.

Run the same static intake check as GitHub from the repository root. Python 3.11 or newer is sufficient.

```sh
python -I -B tools/check_submissions.py
```

With local inputs, use [tools/candidate.py](docs/candidates.md) for a pair of stock compiler builds, complete function comparisons, both link addresses and objdiff. Wine is welcome for experimentation. The checker can compare two supplied object files separately. The distinction between `OBJECT_MATCH` and `LINKED_MATCH` matters when reporting results.

Report what was actually checked. Identify any compiler barriers or assembly explicitly, including empty `asm` statements. Mark calls or globals with unverified targets as unresolved even if the relocation sites line up. A successful compilation, an identical instruction sequence, and a verified linked match are different results. Include the first differing instruction or relocation where available. For runtime tests, describe inputs, expected results, memory writes, calls and an example that should fail. See the [stack boundary example](docs/verification.md#testing-a-stack-limit). A contributor can open a pull request without the full toolchain or emulator setup.

## How a match receives credit

Candidate submission and checkpoint acceptance are separate steps. Maintainers review the source and test harness independently, confirm the original boundaries and symbol bindings, and run the [complete verification process](docs/verification.md#checkpoint-verification) for an updated checkpoint. This includes repeated unmodified SNC builds, full byte and relocation checks, both link bases, [objdiff](docs/verification.md#comparing-objects-with-objdiff), [PPSSPPHeadless](docs/verification.md#running-isolated-tests-in-ppssppheadless) interpreter and JIT at 333 MHz, negative controls, independent audits and the complete regression suites.

## What to leave out

- Game images, executables, extracted assets, binary patches, proprietary tools, SDK files, leaked source and links to unauthorized copies.
- Copied instruction bodies, inline assembly used to force a match, edited objects or ignored relocations.
- Personal paths, credentials, private logs, verification work directories and unredacted dumps.
