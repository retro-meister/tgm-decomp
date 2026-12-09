import re, subprocess, sys, os, concurrent.futures as cf
ROOT = "/Users/retro/repos/tgmj-decomp"
D = ROOT + "/build/match/func_80011550/rp"
CPP = [ROOT + "/.tools/compilers/2.7.2-cdk/cpp", "-undef", "-D__GNUC__=2", "-D__OPTIMIZE__", "-Dmips", "-D__mips__", "-D__mips", "-Dpsx", "-D__psx__", "-D__psx", "-D_PSYQ", "-DMIPSEL", "-D_MIPSEL", "-D__MIPSEL__", "-I" + ROOT + "/include"]
CC1 = [os.environ.get("RP_CC1", ROOT + "/.tools/compilers/2.7.2-cdk/cc1"), "-O2", "-G0", "-quiet", "-mcpu=3000", "-mgas", "-msoft-float"]
base = open(D + "/base.c").read()
head = base[:base.index("void rp(")]
def build(body, decls="", inl=""):
    return head + inl + "void rp(PlayerState *p) {\n    s32 i;\n    s32 j;\n    s32 k;\n    s32 key;\n" + decls + "    switch (p->unk_24) {\n    case 0:\n" + body + "\n    }\n}\n"
def asm(src):
    cpp = subprocess.run(CPP, input=src.encode(), capture_output=True)
    if cpp.returncode: return "CPPERR " + cpp.stderr.decode()[:300]
    r = subprocess.run(CC1, input=cpp.stdout, capture_output=True)
    if r.returncode: return "CC1ERR " + r.stderr.decode()[:300]
    return r.stdout.decode()
def arm1(a):
    L = [l.strip() for l in a.split("\n")]
    for i, l in enumerate(L):
        if "%hi(D_801C005C)" in l:
            return " ; ".join(x for x in L[max(0, i - 3):i + int(os.environ.get("RP_AFTER","9"))] if x and not x.startswith("."))
    return "NO-RMW"
TARGET = "lui\t$4,%hi(D_801C005C) ; lw\t$2,%lo(D_801C005C)($4)"
if __name__ == "__main__":
    import json
    variants = json.load(open(sys.argv[1]))
    def run(v):
        a = asm(build(v["body"], v.get("decls", "")))
        return v["name"], arm1(a)
    with cf.ThreadPoolExecutor(16) as ex:
        for name, r in ex.map(run, variants):
            hit = "HIT " if ("lui\t$4,%hi(D_801C005C)" in r and "lw\t$2,%lo(D_801C005C)($4)" in r and "and\t$2,$2,$3" in r) else "    "
            print(hit + name + ": " + r.replace("\t", " ")[:260])
