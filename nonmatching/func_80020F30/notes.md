# func_80020F30

Best: 74.0%

CSE puts the 0x80000 constant in a saved register shared by the two flag tests; the target reloads it with lui each time. Permuter (4 threads, 10 min) only got closer with fake if/else around the first call, which is not plausible C. The original probably has extra control flow in front of func_80022D74(0). regtrace pinned it on a single pseudo (the CSE'd constant) but gave no fix.
