# func_800500F8

Best: 93.38%

# func_800500F8 — stalled at 93.38%

Best plausible draft: `draft.c` (same as `w13.c`). Shape: `loop: while (D & 0x40) f(); next: do f(); while (D & 1); if (!(D & 0x40)) goto next; goto loop;`

## Blocker
- Entry `while` test: our CSE shares the `lui %hi(D_801C1208)` between the first loop test and the loop's hoisted invariant (`move s0,v1`). The target keeps them separate: the test uses `lui v0`, and `lui s0` sits in the `beqz` delay slot, which branches to 0x48 (stolen from the do-loop preheader).
- Tail: the target ends with `bnez → 0x24` (the while preheader, past the test) plus `j 0x48`. Ours ends with `beqz → next` plus `j` back to the duplicated top test. Branch polarity `if (D&0x40) goto loop; goto next;` (w9, 81.9%) gets the tail branch shape right but loses the delay-slot fill and the prologue ordering.

## Tried / ruled out
- for(;;)/while(1)/do-while(1) outer loops (w1, w3, w6, w10, w12: 64–69%): the outer loop hoists `lui` to the function entry (extra s1).
- Original goto draft (82.5%), real do-while inner (w2, 81%), nested do-while with `!(D&0x40)` exit (w11, 84.9%).
- `if (D&0x40) { loop: do f(); while (D&0x40); }` (w14/w15: 82%/71%).
- Branch polarity variants via variants.py: only `!(..) goto next; goto loop;` helps (93.38%).
- A permuter run (before the no-permuter rule) found nothing usable.

## Not plausible / no hack versions saved.
