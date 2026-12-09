import json
D="build/match/func_80011550/rp/"
v=json.load(open(D+"v3.json"))
b=[e for e in v if e["name"]=="key_before_if"][0]["body"]
pre_end=b.index("            key = 1;\n")
PRE=b[:pre_end]
POST=b[b.index("            if (--p->unk_28 == 0) {"):]
S="D_801C005C &= ~0x800;"
SD="do { D_801C005C &= ~0x800; } while (0);"
V={}
def add(name, arms, decls=""):
    V[name]=dict(name=name, body=PRE+arms+POST, decls=decls)
add("join_store", f"            if (!(k & 0x100)) {{ {SD} }}\n            p->unk_28 = 1;\n")
add("join_store_plain", f"            if (!(k & 0x100)) {{ {S} }}\n            p->unk_28 = 1;\n")
add("join_key", f"            if (!(k & 0x100)) {{ {SD} }}\n            key = 1;\n            p->unk_28 = key;\n")
add("arm_key_eq", f"            if (!(k & 0x100)) {{ {SD} p->unk_28 = key = 1; }} else {{ p->unk_28 = key = 1; }}\n")
add("arm_j", f"            if (!(k & 0x100)) {{ {SD} j = 1; p->unk_28 = j; }} else {{ j = 1; p->unk_28 = j; }}\n")
add("arm_i", f"            if (!(k & 0x100)) {{ {SD} i = 1; p->unk_28 = i; }} else {{ i = 1; p->unk_28 = i; }}\n")
add("arm_const", f"            if (!(k & 0x100)) {{ {SD} p->unk_28 = 1; }} else {{ p->unk_28 = 1; }}\n")
add("arm_const_plain", f"            if (!(k & 0x100)) {{ {S} p->unk_28 = 1; }} else {{ p->unk_28 = 1; }}\n")
add("copy_key_t", f"            if (!(k & 0x100)) {{ {SD} key = 1; p->unk_28 = key; }} else {{ key = 1; p->unk_28 = key; }}\n")
add("key_set_in_arm1_first", f"            if (!(k & 0x100)) {{ key = 1; {SD} p->unk_28 = key; }} else {{ key = 1; p->unk_28 = key; }}\n")
add("key_k", f"            if (!(k & 0x100)) {{ {SD} k = 1; p->unk_28 = k; }} else {{ k = 1; p->unk_28 = k; }}\n")
add("key_local_t", f"            if (!(k & 0x100)) {{ {SD} t = 1; p->unk_28 = t; }} else {{ t = 1; p->unk_28 = t; }}\n", "    s32 t;\n")
add("u16key", f"            if (!(k & 0x100)) {{ {SD} key16 = 1; p->unk_28 = key16; }} else {{ key16 = 1; p->unk_28 = key16; }}\n", "    u16 key16;\n")
add("s16key", f"            if (!(k & 0x100)) {{ {SD} key16 = 1; p->unk_28 = key16; }} else {{ key16 = 1; p->unk_28 = key16; }}\n", "    s16 key16;\n")
add("key_then_copy", f"            if (!(k & 0x100)) {{ {SD} key = 1; }} else {{ key = 1; }}\n            p->unk_28 = key;\n")
add("key_ternary_join", f"            key = 1;\n            if (!(k & 0x100)) {{ {SD} }}\n            p->unk_28 = key;\n")
json.dump(list(V.values()), open(D+"v4.json","w"))
