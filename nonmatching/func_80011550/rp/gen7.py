import json, itertools
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
PRE=b[:b.index("            key = 1;\n")]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
EXM="        break;\n    case 1:\n        m = ~0x20;\n        D_801C005C &= m;\n"
EXS="        break;\n    case 2:\n        s = &D_801C1208;\n        *s |= 0x20;\n"
V=[]
rmw_forms = {
 "m_s":   "{M} {S} *s &= m;",
 "s_m":   "{S} {M} *s &= m;",
 "s_dw_m":"{S} do {{ {M} *s &= m; }} while (0);",
 "dw_s_m":"do {{ {S} {M} *s &= m; }} while (0);",
 "m_dw_s":"{M} do {{ {S} *s &= m; }} while (0);",
 "s_m_dw":"{S} {M} do {{ *s &= m; }} while (0);",
 "s_m_eq":"{S} {M} *s = *s & m;",
 "s_m_eqr":"{S} {M} *s = m & *s;",
 "g_m":   "{M} D_801C005C &= m;",
 "g_m_dw":"{M} do {{ D_801C005C &= m; }} while (0);",
 "g_dw_m":"do {{ {M} D_801C005C &= m; }} while (0);",
 "s_g":   "{S} *s &= ~0x800;",
 "s_dw_g":"{S} do {{ *s &= ~0x800; }} while (0);",
 "dw_s_g":"do {{ {S} *s &= ~0x800; }} while (0);",
}
tails = {
 "key_after": ("key = 1; p->unk_28 = key;", "key = 1; p->unk_28 = key;", 0),
 "key_before": ("key = 1;", "key = 1; p->unk_28 = key;", 1),
}
for (fn, f), (tn,(t1,t2,kb)), exm, exs in itertools.product(rmw_forms.items(), tails.items(), [0,1], [0,1]):
    if "m" not in fn.replace("dw","") and exm: continue
    if "s" not in fn and exs: continue
    r = f.format(M="m = ~0x800;", S="s = &D_801C005C;")
    if kb: arm1 = t1 + " " + r + " p->unk_28 = key;"
    else: arm1 = r + " " + t1
    inner = f"            if (!(k & 0x100)) {{ {arm1} }} else {{ {t2} }}\n"
    body = PRE+inner+POST
    if exm: body = body.rstrip() + "\n" + EXM
    if exs: body = body.rstrip() + "\n" + EXS
    V.append(dict(name=f"{fn}-{tn}-xm{exm}-xs{exs}", body=body, decls="    u32 m;\n    u32 *s;\n"))
json.dump(V, open(D+"v7.json","w"))
print(len(V))
