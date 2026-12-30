# Grand Theft Auto: Vice City Stories · PSP

A work-in-progress matching decompilation of **Grand Theft Auto: Vice City Stories** for the PlayStation Portable. The target is the US release, **ULUS10160 v1.03**. The goal is readable C++ that compiles to the same instructions as the original executable.

**13.36% matched** · 481,396 of 3,602,092 executable bytes · 3,251 exact function entries

[Browse the source](src/) · [Function index](progress.csv) · [Progress](docs/progress.md) · [Verification](docs/verification.md) · [Contributing](CONTRIBUTING.md)

Checkpoint **0234** includes the reconstructed source and a [complete verification replay](docs/verification.md#checkpoint-verification). It cannot boot the game. No game image, game assets, original executable, SDK or compiler are included. The published totals can be checked with Python alone.

## Where to start

| Area | Example | What to look for |
| --- | --- | --- |
| Rendering | [Camera projection](src/camera_matrix/matrix.cpp) | How the engine sends a matrix to the PSP graphics engine, one column at a time |
| Graphics state | [Render defaults](src/render_default/defaults.cpp) | Command packing and the reversed depth range |
| Streaming | [Read queue](src/channel/queue.cpp) | How a read request moves through the queue and what happens on cancellation |
| Models | [Entity models](src/model_stream/models.cpp) | Model assignment and instance lifetime |
| HUD | [Radar icons](src/radaricons/radar_icons.cpp) | How the radar icon table gets its sprite pointers |
| Scripting | [Table nodes](src/script_nodes/nodes.cpp) | Key lookup, insertion and resizing in the embedded Lua interpreter |

Names, inferred types and file boundaries may change as more code is understood. Each source directory has a `unit.json` with addresses, dependencies and the compiler profile for each translation unit.

## Check the snapshot

From the repository root, run the following with Python 3.10 or later. No third-party Python packages are needed.

```sh
python tools/check.py
```

This checks the source hashes and index, then recomputes coverage. With your own matching module or SN Systems compiler, you can also [check original function ranges or recompile the C++](docs/verification.md).

The count includes only entire functions that passed the project's verification process. Four additional entries in the source tree are [known mismatches](docs/progress.md#known-mismatches) and earn zero bytes. The percentage measures executable code. It says nothing about how much of the game is playable.

The [full replay](docs/verification.md#checkpoint-verification) verifies checkpoints 0232 and 0234 in sequence. For each checkpoint it compiles the C++ twice, checks bytes and relocations, links at two addresses, compares objects with objdiff and runs isolated PPSSPPHeadless tests. A [disc compatibility check](docs/verification.md#disc-compatibility) is available before setup.

The emulator uses the [default WSL2 distribution](docs/verification.md#choose-a-wsl2-distribution). Ubuntu and other compatible x86-64 distributions are supported. Add `--wsl-distro NAME` to select one for a single run.

## Project notes

OpenAI Codex and Claude were used for reconstruction and testing.

This is an independent research project, unaffiliated with Rockstar Games, Rockstar Leeds, Take-Two Interactive or Sony. All game names and trademarks belong to their respective owners. See [third-party notices](docs/notices.md) for Lua and PPSSPP credits.

## Contributing a function

Start with the [queue pair example](examples/queue_pair/) and the [submission guide](CONTRIBUTING.md). Run `python -I -B tools/check_submissions.py` to check a candidate batch without game files. The [candidate checker](docs/candidates.md) can also compile and compare new functions before integration.

Keep game files, commercial tools and personal information out of public issues and pull requests.
