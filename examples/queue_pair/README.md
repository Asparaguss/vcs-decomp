# Example contribution · startQueuePair

This example uses an existing [C++ function](../../src/queue_pair/member.cpp) from the published checkpoint. Its [manifest](manifest.json) points directly to that file so the example can be checked without submitting a duplicate.

## Establish the target

| Manifest field | Evidence |
| --- | --- |
| Address and size | The [function index](../../verification/kit/outputs/VCS-Research/clean-match-r1/reference/functions.csv) lists `08819dd4` through `08819e24` exclusive. The difference is `0x50`, or 80 executable bytes. |
| Name and symbol | The source declares `startQueuePair` with C linkage. Its [unit description](../../src/queue_pair/unit.json) maps that symbol to `08819dd4`. |
| Profile | [`gp`](../../config/profiles.json) selects `-O2 -g -G8` with stock SNC 1.2.7503.0. |
| Binding | Calls at offsets `+0x20` and `+0x28` both target [`initQueue`](../../src/cost_queue/queue.cpp) at `0x08b65ea0`. One binding covers both sites. |

[progress.csv](../../progress.csv) records the function as `bound`. The two call destinations must be resolved before the 80 bytes agree with the reference.

## Run the checks

From the repository root, check the manifest without any local game files or compiler.

```sh
python -I -B tools/candidate.py --manifest examples/queue_pair/manifest.json --example --lint
```

For the compiler and link comparison, supply the [pinned tools](../../docs/verification.md#full-replay), your own unrelocated US v1.03 module and a fresh work directory outside the checkout. Adjust the paths in this PowerShell command.

```powershell
python -I -B tools/candidate.py `
  --manifest examples/queue_pair/manifest.json --example `
  --reference C:/inputs/ULUS10160_EBOOT.BIN `
  --snc C:/inputs/pspsnc_1.2.7503.0.tar.gz `
  --objdiff C:/inputs/objdiff-cli.exe `
  --zig C:/inputs/zig.exe --work C:/vcs-check01
```

The expected result is `LINKED_MATCH`. The metadata check alone cannot establish that result. A successful comparison still leaves source review and [checkpoint verification](../../docs/verification.md#checkpoint-verification) to the maintainers.

## Propose a behavioral test

The [queue layout](../../src/cost_queue/types.hpp) contains ten 16-bit heads per queue. The receiver occupies 52 bytes on PSP. Fill both queues with nonzero heads, set a non-null current entry and use distinct valid pointers for the source entry and service. Put guard words immediately outside the receiver.

Observe two calls to `initQueue` with pointers to byte offsets 4 and 24 in the receiver, in that order. Check that the base pointer at offset 0 already equals `*source` on the first call. On return, all twenty heads should be zero, the service pointer should occupy offset 44, the current pointer at offset 48 should be null, the guards should be unchanged and the return value should equal `self`.

As a negative control, pass the first queue to both calls in a test double. The wrong second argument pointer and the nonzero second queue should both be detected. This is a proposed test case.

## Adapt the example

1. Choose a new target and establish its extent independently. Check for overlaps with [progress.csv](../../progress.csv).
2. Place your source and `manifest.json` under `candidates/<area>/`. Replace the historical fields with your own evidence, including the repository-relative source path and the actual environment. Use JSON `null` for unresolved addresses in `bindings`.
3. Use your new manifest path and **omit `--example`**. Run `python -I -B tools/check_submissions.py` and the [candidate checks](../../docs/candidates.md) available locally. Record the results and any checks skipped.
4. Open a PR with the proposed source, manifest and test plan. Leave the published checkpoint files unchanged.
