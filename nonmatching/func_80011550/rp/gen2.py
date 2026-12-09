import json
D="build/match/func_80011550/rp"
b=open(D+"/base.c").read()
body=b[b.index("case 0:\n")+8:b.rindex("    }\n}")]
ARM = "                SOUND_CLEAR_800();\n"
V=[]
def add(name, body2, decls=""):
    V.append({"name":name, "body": body2, "decls":decls})
B1 = body.replace(ARM, "                *s &= ~0x800;\n")
# placements
add("s_casestart", B1.replace("        if (p->flags & 0x10) {", "        s = &D_801C005C;\n        if (p->flags & 0x10) {",1), "    u32 *s;\n")
add("s_beforek", B1.replace("        k = D_801C1208;", "        s = &D_801C005C;\n        k = D_801C1208;",1), "    u32 *s;\n")
add("s_afterk", B1.replace("        k = D_801C1208;", "        k = D_801C1208;\n        s = &D_801C005C;",1), "    u32 *s;\n")
add("s_inif3", B1.replace("        if (!(k & 3)) {\n", "        if (!(k & 3)) {\n            s = &D_801C005C;\n",1), "    u32 *s;\n")
add("s_decl_top", B1, "    u32 *s = &D_801C005C;\n")
json.dump(V,open(D+"/v2.json","w"))
