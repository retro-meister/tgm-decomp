import re, sys, json, os, concurrent.futures as cf
sys.path.insert(0, os.path.dirname(__file__))
from rp import asm, build
def seg(a):
    L=[l.strip() for l in a.split("\n")]
    for i,l in enumerate(L):
        if "%hi(D_801C005C)" in l and any("-2049" in x for x in L[max(0,i-3):i+7]):
            lo=max(0,i-4)
            return [x for x in L[lo:i+12] if x and not x.startswith(".") and not x.startswith("#")]
    return []
def norm(s): return re.sub(r"\s+"," ",re.sub(r"#.*","",s)).strip()
def hit(s):
    t=" ; ".join(norm(x) for x in s)
    rmw = bool(re.search(r"lui (\$\d+),%hi\(D_801C005C\) ; lw \$2,%lo\(D_801C005C\)\(\1\) ; li \$3,-2049 ; and \$2,\$2,\$3", t))
    pre = "li $4,1 ; lui $4,%hi(D_801C005C)" in t
    return rmw, pre, t
if __name__=="__main__":
    V=json.load(open(sys.argv[1]))
    def run(v):
        return v["name"], hit(seg(asm(build(v["body"], v.get("decls",""), v.get("inl","")))))
    with cf.ThreadPoolExecutor(16) as ex:
        for name,(rmw,pre,t) in ex.map(run,V):
            tag = "FULL" if rmw and pre else ("RMW " if rmw else "    ")
            if tag.strip() or os.environ.get("ALL"): print(tag, name, ":", t[:330])
