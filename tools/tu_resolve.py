"""Resolve declarations that differ between the files merged into one translation unit.

Usage: uv run tools/tu_resolve.py src/<name>.c [--keep-going]

After tools/merge_tu.py a merged file can hold several declarations of one name (a typedef, an extern or
a prototype) because each function was matched with its own guess. This tool keeps one declaration per
name and searches which one, scoring every choice with the real build: compile errors first, then the
number of functions whose bytes differ from MAIN.BIN. It stops at a byte-identical build; if none is
found it leaves the best choice and lists what still differs, for fixing by hand.
"""
import argparse
from pathlib import Path
import re
import subprocess
import sys

from common import BASEROM, ROOT
from merge_tu import DEFINE_RE, decl_name, norm, top_level_items

FUNC_SYM_RE = re.compile(r"^\s*(\w+)\s*=\s*(0x[0-9a-fA-F]+);.*type:func")


def func_symbols():
    syms = []
    for line in (ROOT / "config" / "symbols.txt").read_text().splitlines():
        m = FUNC_SYM_RE.match(line)
        if m:
            syms.append((int(m.group(2), 16), m.group(1)))
    return sorted(syms)


def size_mismatches(source):
    """Functions of the built object whose size differs from config/symbols.txt."""
    from common import require_local

    src = Path(source).resolve().relative_to(ROOT)
    obj = ROOT / "build" / "split" / "objects" / (src.as_posix() + ".o")
    objdump = Path(require_local()["binutils"]["as"]).with_name("mips-ps2-decompals-objdump")
    want = {}
    for line in (ROOT / "config" / "symbols.txt").read_text().splitlines():
        m = re.match(r"^\s*(\w+)\s*=.*type:func.*size:(0x[0-9a-fA-F]+)", line)
        if m:
            want[m.group(1)] = int(m.group(2), 16)
    out = subprocess.run([str(objdump), "-t", "-h", str(obj)], capture_output=True, text=True).stdout
    text_size = next((int(l.split()[2], 16) for l in out.splitlines() if re.match(r"\s*\d+ \.text\s", l)), 0)
    funcs = sorted((int(l.split()[0], 16), l.split()[-1]) for l in out.splitlines() if re.match(r"^[0-9a-f]{8} g\s+F \.text", l))
    bad = []
    for k, (off, name) in enumerate(funcs):
        size = (funcs[k + 1][0] if k + 1 < len(funcs) else text_size) - off
        if name in want and want[name] != size:
            bad.append(f"{name} size {size:#x}, want {want[name]:#x}")
    return bad


def build_score(syms, source=None):
    """(errors, mismatching functions, detail) for the current tree."""
    proc = subprocess.run(["ninja"], cwd=ROOT, capture_output=True, text=True)
    out = proc.stdout + proc.stderr
    if "OK MAIN.BIN" in out and proc.returncode == 0:
        return (0, 0, [])
    built = ROOT / "build" / "MAIN.BIN"
    errs = [l for l in out.splitlines() if re.match(r"src/.*:\d+: (?!warning)", l) or "undefined reference" in l]
    if errs or "FAILED" in out and "VERIFY" not in out:
        return (max(1, len(errs)), 0, errs[:12])
    if source is not None:
        sizes = size_mismatches(source)
        if sizes:
            return (0, len(sizes), sizes[:12])
    a, b = (BASEROM / "MAIN.BIN").read_bytes(), built.read_bytes()
    bad = {}
    for off in range(0, min(len(a), len(b)), 4):
        if a[off : off + 4] != b[off : off + 4]:
            addr = 0x80010000 + off
            name = next((n for ad, n in reversed(syms) if ad <= addr), "?") if addr < 0x8005446C else f"data {addr & ~0xFF:08X}"
            bad[name] = bad.get(name, 0) + 1
    if len(a) != len(b):
        bad["size"] = 1
    return (0, len(bad), [f"{k} ({v} words)" for k, v in list(bad.items())[:12]])


def conflicts_of(items):
    groups = {}
    for idx, (kind, text) in enumerate(items):
        if kind == "func" or (kind == "pp" and text.startswith("#include")):
            continue
        if kind == "pp":
            m = DEFINE_RE.match(text)
            key = ("define", m.group(1)) if m else None
        else:
            what, name = decl_name(text)
            key = (what, name) if name else None
        if key:
            groups.setdefault(key, []).append(idx)
    return {k: v for k, v in groups.items() if len({norm(items[i][1]) for i in v}) > 1}


def render(items, conflicts, choice):
    drop = set()
    for key, idxs in conflicts.items():
        keep = idxs[choice[key]]
        drop |= {i for i in idxs if i != keep}
    parts, prev = [], None
    for i, (kind, text) in enumerate(items):
        if i in drop:
            continue
        if parts:
            parts.append("\n\n" if kind == "func" or prev == "func" or (prev == "pp") != (kind == "pp") and "#include" in (text + items[i - 1][1]) else "\n")
        parts.append(text)
        prev = kind
    return "".join(parts) + "\n"


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("source", type=Path)
    ap.add_argument("--rounds", type=int, default=3)
    args = ap.parse_args()
    path = args.source if args.source.is_absolute() else ROOT / args.source
    original = path.read_text(encoding="utf-8")
    items = top_level_items(original)
    conflicts = conflicts_of(items)
    syms = func_symbols()
    if not conflicts:
        print("no conflicting declarations;", build_score(syms, path))
        return
    choice = {k: 0 for k in conflicts}

    def score():
        path.write_text(render(items, conflicts, choice), encoding="utf-8")
        return build_score(syms, path)

    best = score()
    print(f"{len(conflicts)} conflicting names, start score {best[:2]}")
    for _ in range(args.rounds):
        improved = False
        for key, idxs in conflicts.items():
            if best[:2] == (0, 0):
                break
            for alt in range(len(idxs)):
                if alt == choice[key] or norm(items[idxs[alt]][1]) == norm(items[idxs[choice[key]]][1]):
                    continue
                old = choice[key]
                choice[key] = alt
                s = score()
                if s[:2] < best[:2]:
                    best, improved = s, True
                    print(f"  {key[0]} {key[1]} -> variant {alt}: {s[:2]}")
                else:
                    choice[key] = old
        if best[:2] == (0, 0) or not improved:
            break
    final = score()
    if final[:2] == (0, 0):
        print("OK: byte-identical")
    else:
        print(f"left at errors={final[0]} mismatching functions={final[1]}")
        for d in final[2]:
            print("  ", d)
        for key, idxs in conflicts.items():
            print(f"  kept {key[0]} {key[1]}: {norm(items[idxs[choice[key]]][1])[:100]}")
        sys.exit(1)


if __name__ == "__main__":
    main()
