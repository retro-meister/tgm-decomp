# func_80015DF8

Best: 96.67%

# func_80015DF8 — init per-player cell/bar primitive lists (stalled, 96.67%)

Best: `draft.c` (96.67%), register allocation only (same instruction stream, 22 reg-only diffs).
Structure mirrors matched src/func_80017A24.c (PanelCell/PanelBar), with 200 POLY_FT4 pairs
(stride 0x78) and 800 POLY_F4 pairs (stride 0x5C), then func_80017060(p, &D_80117E10[p->unk_34])
(element 0x48EC) and DR_TPAGE pair D_8012B010[id][2]: tpage set on [0], copied to [1].

Blocker: GCC global-alloc priority. Target: i=s2, const16=s3 / bar=s3, const8=s4, cell=s5.
Ours: bar (prio 10434) outranks i (7636) → bar=s2, i=s3, cell=s4, 8=s5, 16=s2.
Tried (no change or worse): prim pointer stepped with j (91%), cell++ at loop end, cell init in
for-init, local POLY_F4 *f in bar loop, separate counter for bar loop, reordered bl->unk_02 store,
index-based cells/bars (86-95%). Good permuter candidate.
