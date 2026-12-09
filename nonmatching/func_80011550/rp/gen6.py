import json, itertools
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
PRE=b[:b.index("            key = 1;\n")]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
EXTRA="        break;\n    case 1:\n        m = ~0x20;\n        D_801C005C &= m;\n"
V=[]
rmws = {
 "andeq":"m = ~0x800; D_801C005C &= m;",
 "dw":"do { m = ~0x800; D_801C005C &= m; } while (0);",
 "dw2":"m = ~0x800; do { D_801C005C &= m; } while (0);",
 "eqmand":"m = ~0x800; D_801C005C = m & D_801C005C;",
}
tails = {
 "key": ("key = 1; p->unk_28 = key;", "key = 1; p->unk_28 = key;"),
 "const": ("p->unk_28 = 1;", "p->unk_28 = 1;"),
}
for (rn, r), (tn,(t1,t2)), mt, ex in itertools.product(rmws.items(), tails.items(), ["u32","s32"], [0,1]):
    inner = f"            if (!(k & 0x100)) {{ {r} {t1} }} else {{ {t2} }}\n"
    body = PRE+inner+POST
    if ex: body = body.rstrip() + "\n" + EXTRA
    V.append(dict(name=f"{rn}-{tn}-{mt}-x{ex}", body=body, decls=f"    {mt} m;\n"))
json.dump(V, open(D+"v6.json","w"))
print(len(V))
