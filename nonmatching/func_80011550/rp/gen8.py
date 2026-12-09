import json, itertools
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
PRE=b[:b.index("            key = 1;\n")]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
V=[]
rmws = {
 "s_m1_m2": "s = &D_801C005C; m1 = ~0x800; m2 = m1; *s &= m2;",
 "s_m1_m2_g": "s = &D_801C005C; m1 = ~0x800; m2 = m1; D_801C005C &= m2;",
 "m1_s_m2": "m1 = ~0x800; s = &D_801C005C; m2 = m1; *s &= m2;",
 "s_m1_t_m2": "s = &D_801C005C; m1 = ~0x800; t = *s; m2 = m1; *s = t & m2;",
 "s_m1_t_and": "s = &D_801C005C; m1 = ~0x800; t = *s; t &= m1; *s = t;",
 "s_m1_and": "s = &D_801C005C; m1 = ~0x800; *s = *s & m1;",
 "s_m1_andr": "s = &D_801C005C; m1 = ~0x800; *s = m1 & *s;",
 "inl": "clr(&D_801C005C, ~0x800);",
 "inl2": "clr2(&D_801C005C, ~0x800);",
 "inl3": "clr3(&D_801C005C, 0x800);",
 "inl4": "clr4(0x800);",
 "inl5": "clr5(~0x800);",
}
INL = """static inline void clr(u32 *a, u32 m) { *a &= m; }
static inline void clr2(u32 *a, u32 m) { u32 t = m; *a &= t; }
static inline void clr3(u32 *a, u32 b) { *a &= ~b; }
static inline void clr4(u32 b) { D_801C005C &= ~b; }
static inline void clr5(u32 m) { D_801C005C &= m; }
"""
for (rn, r), tn, wrap in itertools.product(rmws.items(), ["key","const"], ["plain","dw"]):
    t1 = "key = 1; p->unk_28 = key;" if tn=="key" else "p->unk_28 = 1;"
    rr = r if wrap=="plain" else "do { " + r + " } while (0);"
    inner = f"            if (!(k & 0x100)) {{ {rr} {t1} }} else {{ {t1} }}\n"
    V.append(dict(name=f"{rn}-{tn}-{wrap}", body=PRE+inner+POST, decls="    u32 m1;\n    u32 m2;\n    u32 t;\n    u32 *s;\n", inl=INL))
json.dump(V, open(D+"v8.json","w"))
print(len(V))
