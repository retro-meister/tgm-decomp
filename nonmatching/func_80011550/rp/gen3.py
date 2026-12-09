import json, itertools
D="build/match/func_80011550/rp"
b=open(D+"/base.c").read()
body=b[b.index("case 0:\n")+8:b.rindex("    }\n}")]
OLD = """            if (!(k & 0x100)) {
                SOUND_CLEAR_800();
                key = 1;
                p->unk_28 = key;
            } else {
                key = 1;
                p->unk_28 = key;
            }
"""
assert OLD in body
V=[]
def add(name, new, decls=""):
    V.append({"name":name, "body": body.replace(OLD, new), "decls":decls})
I="            "
forms = {
 "ternary_assign": I+"p->unk_28 = key = (k & 0x100) ? 1 : (D_801C005C &= ~0x800, 1);\n",
 "ternary2": I+"key = (k & 0x100) ? 1 : (D_801C005C &= ~0x800, 1);\n"+I+"p->unk_28 = key;\n",
 "comma_if": I+"if (!(k & 0x100)) D_801C005C &= ~0x800, key = 1, p->unk_28 = key; else key = 1, p->unk_28 = key;\n",
 "and_and": I+"(k & 0x100) || (D_801C005C &= ~0x800);\n"+I+"key = 1;\n"+I+"p->unk_28 = key;\n",
 "switch": I+"switch (k & 0x100) {\n"+I+"case 0:\n"+I+"    SOUND_CLEAR_800();\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"    break;\n"+I+"default:\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"    break;\n"+I+"}\n",
 "switch_ft": I+"switch (k & 0x100) {\n"+I+"case 0:\n"+I+"    SOUND_CLEAR_800();\n"+I+"default:\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "goto": I+"if (k & 0x100) goto skip;\n"+I+"SOUND_CLEAR_800();\n"+I+"key = 1;\n"+I+"p->unk_28 = key;\n"+I+"if (0) {\n"+I+"skip:\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "key_before_if": I+"key = 1;\n"+I+"if (!(k & 0x100)) {\n"+I+"    SOUND_CLEAR_800();\n"+I+"    p->unk_28 = key;\n"+I+"} else {\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "s_ptr_arm": I+"if (!(k & 0x100)) {\n"+I+"    s = &D_801C005C;\n"+I+"    *s &= ~0x800;\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"} else {\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "s_ptr_both": I+"if (!(k & 0x100)) {\n"+I+"    s = &D_801C005C;\n"+I+"    *s &= ~0x800;\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"} else {\n"+I+"    s = &D_801C005C;\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "dbl_if": I+"if (!(k & 0x100)) SOUND_CLEAR_800();\n"+I+"if (!(k & 0x100)) {\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"} else {\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "dbl_if2": I+"if (!(k & 0x100)) {\n"+I+"    SOUND_CLEAR_800();\n"+I+"}\n"+I+"if (!(k & 0x100)) {\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"} else {\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "nested_same": I+"if (!(k & 0x100)) {\n"+I+"    SOUND_CLEAR_800();\n"+I+"    if (!(k & 0x100)) {\n"+I+"        key = 1;\n"+I+"        p->unk_28 = key;\n"+I+"    }\n"+I+"} else {\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"}\n",
 "while_once": I+"while (!(k & 0x100)) {\n"+I+"    SOUND_CLEAR_800();\n"+I+"    break;\n"+I+"}\n"+I+"key = 1;\n"+I+"p->unk_28 = key;\n",
 "for_once": I+"for (;;) {\n"+I+"    if (!(k & 0x100)) {\n"+I+"        SOUND_CLEAR_800();\n"+I+"        key = 1;\n"+I+"        p->unk_28 = key;\n"+I+"        break;\n"+I+"    }\n"+I+"    key = 1;\n"+I+"    p->unk_28 = key;\n"+I+"    break;\n"+I+"}\n",
}
for n,f in forms.items(): add(n, f, "    u32 *s;\n" if "s =" in f else "")
json.dump(V,open(D+"/v3.json","w"))
print(len(V))
