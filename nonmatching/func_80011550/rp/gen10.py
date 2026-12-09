import json, itertools, random
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
PRE=b[:b.index("            key = 1;\n")]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
EXTRA = {"m":"        m = ~0x20; D_801C005C &= m;\n", "s":"        s = &D_801C1208; *s |= 0x20;\n", "t":"        t = D_801C1208; D_801C005C = t;\n"}
# RMW styles: list of (stmt, deps, provides)
styles = {
 "lit_g":   [("D_801C005C &= ~0x800;", set(), {"rmw"})],
 "m_g":     [("m = ~0x800;", set(), {"m"}), ("D_801C005C &= m;", {"m"}, {"rmw"})],
 "s_lit":   [("s = &D_801C005C;", set(), {"s"}), ("*s &= ~0x800;", {"s"}, {"rmw"})],
 "s_m":     [("s = &D_801C005C;", set(), {"s"}), ("m = ~0x800;", set(), {"m"}), ("*s &= m;", {"s","m"}, {"rmw"})],
 "t_g_lit": [("t = D_801C005C;", set(), {"t"}), ("t &= ~0x800;", {"t"}, {"t2"}), ("D_801C005C = t;", {"t2"}, {"rmw"})],
 "t_g_m":   [("m = ~0x800;", set(), {"m"}), ("t = D_801C005C;", set(), {"t"}), ("t &= m;", {"t","m"}, {"t2"}), ("D_801C005C = t;", {"t2"}, {"rmw"})],
 "t_s_m":   [("s = &D_801C005C;", set(), {"s"}), ("m = ~0x800;", set(), {"m"}), ("t = *s;", {"s"}, {"t"}), ("t &= m;", {"t","m"}, {"t2"}), ("*s = t;", {"t2","s"}, {"rmw"})],
 "t_s_m2":  [("s = &D_801C005C;", set(), {"s"}), ("m = ~0x800;", set(), {"m"}), ("t = *s & m;", {"s","m"}, {"t2"}), ("*s = t;", {"t2","s"}, {"rmw"})],
 "t_g_m2":  [("m = ~0x800;", set(), {"m"}), ("t = D_801C005C & m;", {"m"}, {"t2"}), ("D_801C005C = t;", {"t2"}, {"rmw"})],
}
tails = {
 "key2": [("key = 1;", set(), {"k"}), ("p->unk_28 = key;", {"k"}, {"st"})],
 "lit":  [("p->unk_28 = 1;", set(), {"st"})],
}
def topo(stmts):
    n=len(stmts); out=[]
    def rec(done, order, avail):
        if len(order)==n: out.append(list(order)); return
        for i,(s,dep,prov) in enumerate(stmts):
            if i in done: continue
            if dep <= avail:
                done.add(i); order.append(i); rec(done, order, avail|prov); order.pop(); done.discard(i)
    rec(set(), [], set())
    return out
V=[]
for (sn, st), (tn, tl) in itertools.product(styles.items(), tails.items()):
    stmts = st + tl
    for order in topo(stmts):
        if tn=="lit" and False: pass
        seq=[stmts[i][0] for i in order]
        # wrapping options: none, or do-while around the rmw-only statements if contiguous
        rmw_idx=[k for k,i in enumerate(order) if i < len(st)]
        wraps=["none"]
        if rmw_idx == list(range(rmw_idx[0], rmw_idx[-1]+1)): wraps.append("dw")
        for w in wraps:
            s2=list(seq)
            if w=="dw":
                a,bb=rmw_idx[0],rmw_idx[-1]
                s2=s2[:a]+["do { "+" ".join(s2[a:bb+1])+" } while (0);"]+s2[bb+1:]
            arm1=" ".join(s2)
            arm2 = "key = 1; p->unk_28 = key;" if tn=="key2" else "p->unk_28 = 1;"
            used = set(x for x in "mst" if any(("%s ="%x) in q or ("*%s"%x) in q or ("%s &="%x) in q for q in seq))
            for extra in [0,1]:
                if extra and not used: continue
                body = PRE + f"            if (!(k & 0x100)) {{ {arm1} }} else {{ {arm2} }}\n" + POST
                if extra: body = body.rstrip() + "\n        break;\n    case 7:\n" + "".join(EXTRA[x] for x in sorted(used))
                V.append(dict(name=f"{sn}|{tn}|{w}|x{extra}|{arm1}", body=body, decls="    u32 m;\n    u32 t;\n    u32 *s;\n"))
json.dump(V, open(D+"v10.json","w"))
print(len(V))
