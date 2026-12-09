import json, itertools
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
PRE=b[:b.index("            key = 1;\n")]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
pre_k = PRE.index("        k = D_801C1208;\n")
V=[]
rmws = {
 "andeq":"D_801C005C &= m;",
 "eqand":"D_801C005C = D_801C005C & m;",
 "eqmand":"D_801C005C = m & D_801C005C;",
 "dw_andeq":"do { D_801C005C &= m; } while (0);",
 "dw_eqmand":"do { D_801C005C = m & D_801C005C; } while (0);",
 "ptr":"{ u32 *s = &D_801C005C; *s &= m; }",
}
mpos = ["top","beforek","beforeinner","arm1"]
tails = {
 "key": ("key = 1; p->unk_28 = key;", "key = 1; p->unk_28 = key;"),
 "keyfirst": ("RMW_FIRST", "key = 1; p->unk_28 = key;"),
 "const": ("p->unk_28 = 1;", "p->unk_28 = 1;"),
}
for (rn, r), mp, (tn,(t1,t2)), mt in itertools.product(rmws.items(), mpos, tails.items(), ["u32","s32"]):
    pre = PRE
    decl = f"    {mt} m;\n"
    ms = "m = ~0x800;"
    arm1 = ""
    if mp=="top": pre = "        " + ms + "\n" + pre
    elif mp=="beforek": pre = PRE[:pre_k] + "        " + ms + "\n" + PRE[pre_k:]
    if mp=="arm1": arm1 += ms + " "
    if t1=="RMW_FIRST":
        arm1 = "key = 1; " + arm1 + r + " p->unk_28 = key;"
    else:
        arm1 += r + " " + t1
    inner = f"            if (!(k & 0x100)) {{ {arm1} }} else {{ {t2} }}\n"
    if mp=="beforeinner": inner = "            " + ms + "\n" + inner
    V.append(dict(name=f"{rn}-{mp}-{tn}-{mt}", body=pre+inner+POST, decls=decl))
json.dump(V, open(D+"v5.json","w"))
print(len(V))
