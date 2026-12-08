# func_80051EB4

Best: 98.25%

# func_80051EB4

Best: 91.4%

# func_80051EB4 — best 91.40% (draft.c)

Ranking check: for each of two 3-entry rank tables (D_80170330, D_80171198; 0x14-byte entries,
u8 grade @0, u32 time @8) find the first entry beaten by the player (higher grade, or equal grade
and lower time p->unk_58) and OR in the matching byte of D_8007A108[3] / D_8007A10B[3].

Blocker: pure register rotation + placement of the `lhu grade` load.
- Target: flags=a3, i=t0, grade=t1; `lhu t1,0x64(a0)` is emitted right after `move t0,zero`,
  before the two `lui/addiu` table address loads.
- Ours: i=a3, grade=t0, flags=t1 (GCC priority: i 11052 > grade temp 7142 > flags 6521),
  and the lhu is scheduled after the address loads.

Tried / ruled out:
- indexed form `D_80170330[i]` / `D_8007A108[i]` (88-90%: flag byte address not strength-reduced)
- pointer form with `f++, i++, e++` increment order (needed for the 91.4% structure)
- `i` as u32/u8/s16/u16 (worse), separate `i`/`j` per loop (same), grade local vs `p->grade` (same),
  `s32 flags` + `& 0xFF` (91.32), while / do-while forms (same), static inline helper per table (81.75%).

- Permuter (user run, score 490 -> 100): local `grade` as u32 instead of u16 -> 98.25%. Remaining diff is the permuter score-100 residue.
