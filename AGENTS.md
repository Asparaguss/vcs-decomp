# Working on PSP candidates

Read [CONTRIBUTING.md](CONTRIBUTING.md) and the [candidate guide](docs/candidates.md) before editing. The target is US PSP **ULUS10160 v1.03**. A candidate can be useful with an unresolved symbol or a known difference. State exactly what was tested.

## Before writing code

1. Run `python -I -B tools/check.py` on a clean checkout. This checks the published snapshot. It does not test files in `candidates/`.
2. Search [progress.csv](progress.csv) for the address and overlapping ranges. Check the [function index](verification/kit/outputs/VCS-Research/clean-match-r1/reference/functions.csv) for the original entry and length, including the return delay slot. If either is uncertain, report the evidence and uncertainty. Never infer the original length from the candidate's compiled size.
3. Check callers, callees, existing `src/` declarations and `unit.json` imports. Record argument and return types, field offsets, ownership, alignment, aliasing and side effects where relevant. Reuse compatible names and declarations.

## Prepare a submission

- For new functions, place the source and [manifest](docs/candidate.schema.json) in `candidates/<area>/`. Use one manifest entry per address. The [queue pair example](examples/queue_pair/) shows how to fill in each field. For a correction to an existing unit, edit its source directly.
- Give each external call or global its real symbol and verified address. Use JSON `null` for an unknown target. Check the full destination, including signed GP offsets and both halves of address calculations. Matching relocation sites alone cannot establish a match.
- Write readable C++ with defined behavior. Check bounds before access, initialize every value read and keep declarations consistent across units. Disclose empty compiler barriers separately from explicit instructions. Never force matches with assembly, copied instructions, edited objects or ignored relocations.
- Keep game files, proprietary tools, generated objects, personal paths and raw logs outside the repository. Leave published totals, checksums, pinned verification inputs and approvals unchanged in a candidate PR.

## Before opening a PR

Run these commands from the repository root, substituting the candidate folder for `area`.

```sh
python -I -B tools/check_submissions.py
python -I -B tools/candidate.py --manifest candidates/area/manifest.json --lint
```

If local inputs are available, follow the [candidate guide](docs/candidates.md) for a compiler and link check. Report the environment, profile, actual result and first difference per function. Mark skipped checks explicitly. Include a proposed test that catches a plausible wrong implementation.

Even a `LINKED_MATCH` earns no checkpoint credit. Maintainers still require independent source and harness review, repeated stock SNC builds, full byte and relocation checks, both link bases, objdiff, PPSSPPHeadless interpreter and JIT at 333 MHz, negative controls, independent audits and full regressions. See [checkpoint verification](docs/verification.md#checkpoint-verification).
