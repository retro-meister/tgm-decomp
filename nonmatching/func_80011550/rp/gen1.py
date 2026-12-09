import json
D="build/match/func_80011550/rp"
b=open(D+"/base.c").read()
body=b[b.index("case 0:\n")+8:b.rindex("    }\n}")]
ARM = "                SOUND_CLEAR_800();\n"
assert ARM in body
V=[]
def add(name, arm, decls="", whole=None):
    V.append({"name":name, "body": whole if whole else body.replace(ARM, arm), "decls":decls})
alts = {
 "ptr_in": "                { u32 *s = &D_801C005C; *s &= ~0x800; }\n",
 "ptr_dw": "                { u32 *s = &D_801C005C; do { *s &= ~0x800; } while (0); }\n",
 "ptr_loop": "                { u32 *s = &D_801C005C; do { *s &= ~0x800; } while (*s & 0x800); }\n",
 "ptr_while": "                { u32 *s = &D_801C005C; while (*s & 0x800) { *s &= ~0x800; } }\n",
 "ptr_if": "                { u32 *s = &D_801C005C; if (s) *s &= ~0x800; }\n",
 "ptr_ifbit": "                { u32 *s = &D_801C005C; if (*s & 0x800) *s &= ~0x800; }\n",
 "dw_loop_g": "                do { D_801C005C &= ~0x800; } while (D_801C005C & 0x800);\n",
 "dw_u8": "                do { D_801C005C &= ~0x800; } while ((u8)k > 255);\n",
 "dw_k": "                do { D_801C005C &= ~0x800; } while (k & 0x100);\n",
 "dw_key": "                do { D_801C005C &= ~0x800; } while (key > 1);\n",
 "for1": "                for (i = 0; i < 1; i++) { D_801C005C &= ~0x800; }\n",
 "for1b": "                for (i = 1; i != 0; i--) { D_801C005C &= ~0x800; }\n",
 "tmp1": "                { u32 t = D_801C005C; t &= ~0x800; D_801C005C = t; }\n",
 "if_k": "                if (!(k & 0x100)) D_801C005C &= ~0x800;\n",
 "if_true": "                if (k == k) D_801C005C &= ~0x800;\n",
 "dbl": "                D_801C005C &= ~0x800; D_801C005C &= ~0x800;\n",
 "plain": "                D_801C005C &= ~0x800;\n",
 "eq": "                D_801C005C = D_801C005C & ~0x800;\n",
 "xor": "                D_801C005C ^= D_801C005C & 0x800;\n",
}
for n,a in alts.items(): add(n,a)
json.dump(V,open(D+"/v1.json","w"))
print(len(V))
