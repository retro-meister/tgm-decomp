# func_80053C6C

Best: 97.29%

# func_80053C6C — best 97.29% (draft.c)

Per-player "continue / hurry" overlay task (switch on state 0..3, Unk801606D0 work at 0x801DEFD0/0x801E7400).
Logic is fully correct; only register allocation / one scheduling spot differ.

## Blocker
- Global-alloc order in the 6-line text loop: target gives y=s1, s=s2, i=s3, msg-ptr giv=s4, %hi(D_8007A6D8)=s5, p=s6;
  ours gives s (work ptr) lower priority than the msg-ptr giv (s 25 refs / live 134 vs giv 11 / 39), so s lands in s4.
- First text line (i == 0): target computes `x - 2` into a0 and keeps the `s->timer & 2` load in v1; ours keeps x across
  both arms in s0 (shared `x` local with the strlen arm).

## Tried
- separate local for the strlen arm (x2): fixes a0 for arm 1 but lhu goes to a1 (96.37%).
- `y = i * 10 + 80` inside the loop (alt_ygiv.c, 97.00%): makes y a giv initialised after the hoisted luis exactly
  like the target, but s/p still swapped. Passing `i * 10 + 80` inline: 96.74%.
- timer condition spellings (>= 181, != 0, (u16), % 4): no gain.
- case 3 must be three separate statements (`&= ~8; &= ~0x100000; |= 0x200000`) or GCC folds the masks.
