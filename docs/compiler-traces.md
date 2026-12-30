# Reading SNC's built-in traces

The stock compiler can print its own intermediate state. `-tr19` shows the instruction order the scheduler chose, which helps explain why a candidate's instructions come out in a different order from the original. No modified tools are involved.

These switches are undocumented. The descriptions below come from observed output. Fields that have not been worked out are listed as such.

## Reproduce the example

Tested with SNC 1.2.7503.0, `pspsnc.exe` SHA-256 `b02e70f0319f1309171deeac730e6b821a0a91afb536e65ee61e2a85962621c2`, under Wine 11.21 on macOS. Native Windows was not tested.

Save this as `order.cpp`. It was written for this example and is not from the game.

```cpp
extern "C" int order(int *p, int a, int b)
{
    int x = p[0] * a;
    int y = p[1] + b;
    p[2] = y;
    return x + y;
}
```

Then run

```sh
pspsnc.exe -O2 -tr19 -c order.cpp -o order.o
```

Under Wine, put `wine` in front of the command. The trace goes to standard output. This is the instruction table, without the long `key:` legend on the header line:

```text
  ----- Instructions and LR's upon exiting CG_Schedule, pass=1, BB1, crit_path_len=10
 seq lsrt cc CGINS
   0    0  0 OP_NOOP_START	--> $TN76 {} ->6b,5b,4b,2b,1b
   1    1  0 MOP_ldw	TN64,0(TN2) {lr5:-li11} ->2b
   4    6  0 MOP_ldw	TN68,4(TN2) {lr3:-li11} ->5b
   2    3 11 MOP_mult	TN64,TN3	--> $TN75 {lr5,li10} ->3o
   5    8  0 MOP_add	TN69,TN68,TN4 {lr2:-lr3,li9} ->7b,6b
   6    9  0 MOP_st	TN69,8(TN2)	--> $TN72 {lr2,li11} ->8n
   3    8  4 MOP_mflo	TN65 {lr4:-} ->7b
   7    9  0 MOP_add	TN18,TN65,TN69 {lr1:-lr4,lr2} ->8n
   8   10  0 OP_NOOP_STOP	--> $TN77 {} ->
```

Rows are printed in scheduled order. `seq` appears to be the order before scheduling: here it follows the source, and with scheduling off the rows print in plain `seq` order.

## Compare with the object

| Trace row | `seq` | Instruction in `order.o` |
| --- | ---: | --- |
| `MOP_ldw TN64,0(TN2)` | 1 | `lw $7, 0($4)` |
| `MOP_ldw TN68,4(TN2)` | 4 | `lw $8, 4($4)` |
| `MOP_mult TN64,TN3` | 2 | `mult $7, $5` |
| `MOP_add TN69,TN68,TN4` | 5 | `addu $2, $8, $6` |
| `MOP_st TN69,8(TN2)` | 6 | `sw $2, 8($4)` |
| `MOP_mflo TN65` | 3 | `mflo $4` |
| | | `jr $ra` |
| `MOP_add TN18,TN65,TN69` | 7 | `addu $2, $4, $2` |

The scheduler moved the second load ahead of the multiply, and the add and store ahead of `mflo`. The return is not in the trace. In the object, the final add sits in its delay slot, so that placement is not visible in this table.

## Control: scheduling off

```sh
pspsnc.exe -O2 -Xsched=0 -tr19 -c order.cpp -o order.o
```

The rows now print with `seq` running from 0 to 10, and the object follows the source order:

```text
lw    $7, 0($4)
mult  $7, $5
mflo  $5
lw    $7, 4($4)
addu  $7, $7, $6
sw    $7, 8($4)
addu  $2, $5, $7
jr    $ra
nop
```

The two `MOP_or` rows in this trace do not appear as separate instructions in the object. `seq` values also differ between the two traces, so compare rows by operation instead of number.

## Tracing did not change the code

SHA-256 of `order.o` for each set of flags:

| Flags | SHA-256 |
| --- | --- |
| `-O2`, alone or with `-tr8`, `-tr14` or `-tr19` | `63481de772f69fac3e46c3f08699c4417338e158afcf73897019a87c1b789e38` |
| `-O2 -Xsched=0`, alone or with `-tr19` | `0ed88cf4e30b032cd0c6923768b983db4e8cfaddf187a36dd8f91255c2247178` |

Two `-O2 -tr19` builds gave identical objects and identical traces. For this function, `-Xsched=1` gave the same trace and object as the default.

With the `gp` profile (`-O2 -g -G8`), the trace also contains `MOP_lineno` rows. The instructions were the same with and without `-tr19`. Object hashes were not compared there because `-g` objects contain a timestamp.

## Other traces

| Switch | Heading in the output | Useful for |
| --- | --- | --- |
| `-tr8` | `TN's, XTN's, and alias vectors after Alias Analysis` | Which loads and stores the compiler treats as possible aliases |
| `-tr14` | `BB's after Global Register Allocation` | Which `TN` holds each argument. Here `TN2`, `TN3` and `TN4` are live on entry in registers 4, 5 and 6 |

## Limits

- Only one small function with a single basic block is shown. It produced one `pass=1` table. Other passes were not examined.
- The meanings of `lsrt` and `cc`, and most of the legend, have not been established.
- A trace explains compiler output. It is not evidence of a match. Use the [candidate checker](candidates.md) for that.
