# Progress through checkpoint 0234

**481,396 of 3,602,092 executable bytes match (13.3643%).** The denominator covers the full executable code of ULUS10160 v1.03, including 1,936 bytes of import stubs and 15,836 bytes in unassigned ranges. The remaining 3,120,696 bytes have no credit.

| Status in [progress.csv](../progress.csv) | Entries | Credited bytes |
| --- | ---: | ---: |
| `raw` — already identical in the compiler object without fixups | 999 | 47,764 |
| `bound` — identical after resolving checked references | 2,252 | 433,632 |
| `unmatched` — investigated and still different | 4 | 0 |
| **Exact total** | **3,251** | **481,396** |

The index covers the functions represented in this snapshot. Most of the still-unmatched executable has no row yet. Each row gives the original address, reconstructed name, original size in bytes, match status, source path, compiler profile, canonical address and symbolic review flag.

## Reading the numbers

Physical coverage counts each matched address once. For example, two copies of a function can both count if each copy passes at its own address. An external call does not give the callee any credit.

Two additional measures group duplicate bodies by canonical address, taking original relocations and classification into account. **M1** counts 473,052 bytes of complete, distinct matched functions. **M2** counts the 202,132-byte subset with additional review of names, fields and symbolic dependencies. These measures overlap. Do not add them to physical coverage.

## Checkpoint history

| Checkpoint | Exact entries | Executable bytes | Gain |
| --- | ---: | ---: | ---: |
| 0206 | 3,107 | 422,312 | — |
| 0208 | 3,108 | 422,812 | +500 |
| 0210 | 3,115 | 424,540 | +1,728 |
| 0212 | 3,131 | 428,328 | +3,788 |
| 0214 | 3,136 | 430,800 | +2,472 |
| 0216 | 3,142 | 436,660 | +5,860 |
| 0218 | 3,151 | 441,712 | +5,052 |
| 0220 | 3,155 | 444,824 | +3,112 |
| 0222 | 3,158 | 453,124 | +8,300 |
| 0224 | 3,162 | 459,536 | +6,412 |
| 0226 | 3,166 | 462,832 | +3,296 |
| 0228 | 3,169 | 465,492 | +2,660 |
| 0230 | 3,171 | 467,528 | +2,036 |
| 0232 | 3,228 | 479,276 | +11,748 |
| **0234** | **3,251** | **481,396** | **+2,120** |

Checkpoint 0234 integrates 23 functions adapted from [NoahBPeterson’s PR #2](https://github.com/Asparaguss/vcs-decomp/pull/2). The additions cover 47 relocation sites across [radar setters](../src/radar_edits/radar.cpp), [script actions](../src/script_actions/script.cpp), [action selectors](../src/action_selectors/selectors.cpp), [slot updates](../src/slot_updates/slots.cpp) and [state changes](../src/state_calls/state.cpp).

Checkpoint 0232 added radar destruction, the HUD timer, two startup functions and 53 functions from the embedded scripting system. Those additions covered 559 relocation sites. See [verification](verification.md#final-audits-and-regressions) for the results of both checkpoints.

## Known mismatches

These four functions remain in the compiled source tree to preserve the checkpoint inputs. The sizes below describe their original ranges only.

| Address | Function | Bytes | Outstanding difference |
| --- | --- | ---: | --- |
| `0x08939c58` | [pauseReads](../src/channel/pause.cpp) | 140 | Instructions |
| `0x08abf110` | [allocatePages](../src/memory/pages.cpp) | 232 | Relocation site, kind or segment |
| `0x08ad3c1c` | [archiveLog](../src/archive/api.cpp) | 40 | Length |
| `0x08ad6460` | [emptyVehicleSlot](../src/archive/index.cpp) | 64 | Instructions |
