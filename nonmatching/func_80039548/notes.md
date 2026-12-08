# func_80039548

Best: 99.55%

# func_80039548 (print the two BIOS-area name strings at 0x1FBFFFC0)

Best: 99.55% (draft.c). The only differences are register choices:
- `addu s0,v1,s3` vs ours `addu s0,s3,v1` (operand order of `&buf[i]`).
- In the trim loop the target has n in a2 and `&s[n]` in a1; ours has n in a1 and the address in v1.

Tried: a pointer for the trim loop (90%), a `NameBuf *b` (91.6%), while/for/break forms of the trim loop, and swapping the nul/copy statement order. None helped.
