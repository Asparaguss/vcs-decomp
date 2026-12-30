# Checking a new function

Use [tools/candidate.py](../tools/candidate.py) to test a proposed function before integration. The published checkpoint stays unchanged. Python 3.11 or newer is required. Run the commands from the repository root.

## Try a known result

The [worked example](../examples/queue_pair/) covers an 80-byte function with two calls to the same target. To check its manifest without a compiler or game files, run

```sh
python -I -B tools/candidate.py --manifest examples/queue_pair/manifest.json --example --lint
```

The expected result is `LINT_OK`. The [native example](../examples/queue_pair/#run-the-checks) also exercises both links and objdiff. Only the historical example accepts `--example`.

## Prepare one batch

Put a `manifest.json`, one or more C++ files and any local headers under `candidates/<area>/`. Copy the [example manifest](../examples/queue_pair/manifest.json) and replace the example values. Use one entry per function and one profile per source file. Each file should define only the functions listed for that file. Include headers with quoted paths relative to the source file. The checker follows dependencies within the batch and the published `src/` tree.

The [JSON schema](candidate.schema.json) describes the version 1 format. Set `compiler` to the target version `1.2.7503.0`. Use `environment` to say what actually ran, including Wine or an unavailable compiler.

| Field | What to record |
| --- | --- |
| `address`, `size`, `boundary` | Original entry at base `0x08804000`, decimal byte length including the return delay slot, and evidence for the extent. Use the [function index](../verification/kit/outputs/VCS-Research/clean-match-r1/reference/functions.csv) independently of the compiled size. |
| `source`, `name`, `symbol` | Repository-relative path such as `candidates/queue/0x08812340.cpp`, C++ name and actual emitted symbol. Avoid reusing a symbol for different targets. |
| `profile` | One key from [profiles.json](../config/profiles.json). The checker uses only those recorded flags. |
| `bindings` | Every referenced external symbol and its original virtual address. Use `null` if unresolved and `{}` if there are no external references. Include calls between functions in the same submission. |
| `assembly` | `none`, `barrier` for empty assembly constraints, or `instructions` for emitted instructions. Include headers. The latter two require separate review. |
| `behavior`, `assumptions` | Return value, call order, side effects, layout, signedness, ownership, alignment, aliasing and any remaining uncertainty. |
| `checks`, `test` | Actual checks and first difference, checks skipped, expected behavior and a plausible error the proposed test should catch. |

Use an eight-digit hexadecimal address with `0x`. Unknown boundaries and symbol targets can be submitted for review. A provisional size needs supporting evidence and cannot earn a linked result until independently indexed. Do not copy target instructions, patch objects or add assembly to force a match.

## Run the static checks

```sh
python -I -B tools/check_submissions.py
python -I -B tools/candidate.py --manifest candidates/queue/manifest.json --lint
```

The first command checks all batches together. It catches overlapping ranges, conflicts with published addresses or symbol names, missing files, unlisted sources, unknown profiles and inconsistent assembly declarations. It also checks simple C-linkage definitions and scalar prototypes for conflicts. The second command checks one manifest. Both flag entries that need boundary, binding or assembly review. The source scan cannot establish type compatibility across arbitrary C++ declarations, prove the absence of undefined behavior or validate calling conventions.

[GitHub Actions](../.github/workflows/candidates.yml) uses the base branch's checker and reference tables for pull requests. It reads candidate files as data and requires no compiler, proprietary files or private credentials. A green check only describes the submission format. The existing [snapshot check](verification.md) covers the published source.

## Compile and link on Windows

Review source and includes before compiling them. Use a clean checkout, your own [unrelocated US v1.03 module and pinned tools](verification.md#full-replay), and a new short work path outside the repository. This comparison needs neither an ISO nor WSL.

```powershell
python -I -B tools/candidate.py `
  --manifest candidates/queue/manifest.json `
  --reference C:/inputs/ULUS10160_EBOOT.BIN `
  --snc C:/inputs/pspsnc_1.2.7503.0.tar.gz `
  --objdiff C:/inputs/objdiff-cli.exe `
  --zig C:/inputs/zig.exe --work C:/vcs-candidate01
```

The checker verifies the module and tool hashes, copies the source and headers into the private work directory and runs stock SNC twice. Compiler diagnostics stop the unit. The original objects are retained. The comparison normalizes only the permitted SNC debug timestamp.

For each declared entry, the [existing binder](../verification/kit/work/vcs/engine/clean/tools/objects.py) checks full instructions, ordered relocation records, target addresses, paired high and low references and GP displacements. For example, two loads using identical registers can still refer to different globals. A jump with the correct relocation site can still have the wrong opcode or destination.

When every member in a source agrees, the [existing linker and objdiff checks](../verification/kit/work/vcs/engine/clean/tools/linkage.py) run for both emissions. Each link places the submitted functions at their original offsets at bases `0x08804000` and `0x0880c000`. The resulting evidence must agree. These comparison fragments cannot boot the game.

## Compare supplied objects on other hosts

For a manifest containing one source file, two unedited SNC objects can be checked on any supported Python host. This is useful for experiments with Wine. Supply distinct files from separate builds and record the actual commands used.

```sh
python -I -B tools/candidate.py --manifest candidates/queue/manifest.json \
  --reference ../inputs/ULUS10160_EBOOT.BIN \
  --objects ../trial1/unit.o ../trial2/unit.o --work ../candidate-check01
```

The checker compares both supplied objects with the reference. It cannot establish that they came from the submitted source or the stated compiler. An object-only run never issues `LINKED_MATCH`.

## Interpret the result

| Status | Exit | Meaning |
| --- | ---: | --- |
| `LINT_OK` | 0 | Requested metadata checks passed. No code comparison was run. |
| `LINKED_MATCH` | 0 | Both native builds, full function comparisons, both real links and objdiff agreed. |
| `MISMATCH` | 1 | At least one length, instruction or relocation comparison failed. |
| `OBJECT_MATCH` | 2 | Object comparisons agreed. A supplied pair or another incomplete member prevented a full native result. |
| `INCOMPLETE` | 2 | Evidence is missing, validation failed or a tool check did not complete. |

The exit code covers the whole invocation. A mismatch takes priority over an incomplete result. A successful native exit requires every entry to pass. Invalid arguments also return 2. Inspect `summary.json` in the work directory for per-function results and relative evidence paths. An input error can stop the run before that file is created. Keep the directory private, including tools, objects, diagnostics and link outputs. Use a fresh directory for a retry.

Report each result in the PR and include the first difference where known. A linked result earns zero credit by itself. Independent C++ and test review, the PPSSPPHeadless interpreter and JIT, controls, audits and regressions remain part of [checkpoint acceptance](../CONTRIBUTING.md#how-a-match-receives-credit).
