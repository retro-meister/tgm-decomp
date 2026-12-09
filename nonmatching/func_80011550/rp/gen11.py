import json, itertools
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
PRE=b[:b.index("            key = 1;\n")]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
conds = {"gt":"(k & 0xFF) > 0xFF", "u8":"(u8)k & 0x100", "u8gt":"(u8)k > 0xFF", "sh":"((u32)k >> 31) > 1", "u16":"(u16)k >= 0x10000"}
thens = {"or80":"D_801C005C |= 0x80;", "key":"key = 2;", "unk25":"p->unk_25++;"}
V=[]
for (cn,c),(tn,t),tail in itertools.product(conds.items(), thens.items(), ["key","lit"]):
    t1 = "key = 1; p->unk_28 = key;" if tail=="key" else "p->unk_28 = 1;"
    arm1 = f"s = &D_801C005C; if ({c}) {{ {t} }} *s &= ~0x800; {t1}"
    body = PRE + f"            if (!(k & 0x100)) {{ {arm1} }} else {{ {t1} }}\n" + POST
    V.append(dict(name=f"{cn}|{tn}|{tail}", body=body, decls="    u32 *s;\n"))
json.dump(V, open(D+"v11.json","w")); print(len(V))
