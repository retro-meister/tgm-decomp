#!/usr/bin/env python3
"""Rename struct fields, following the types with the compiler.

    uv run tools/rename_field.py fields.txt

fields.txt has one `Struct old new` line per field (# starts a comment).
A text rename cannot do this, since many structs have an `unk_34`. The
field is renamed in its struct's definition, then every game and port
source is checked with clang (the port's flags, from
build/port/compile_commands.json); each "no member named 'old' in 'Struct'"
it reports is fixed at that line and column, until none are left.
Afterwards run `uv run tools/configure.py && uv run ninja`: GCC builds every
file again, and the checksum proves no bytes changed.
"""
import json
import re
import shlex
import subprocess
import sys
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEF_FILES = ["include/*.h", "src/**/*.c", "port/src/*.c", "port/src/*.h"]


def load(path):
    out = []
    for n, line in enumerate(Path(path).read_text(encoding="utf-8").splitlines(), 1):
        line = line.split("#", 1)[0].strip()
        if not line:
            continue
        parts = line.split()
        if len(parts) != 3:
            sys.exit(f"{path}:{n}: expected `Struct old new`")
        out.append(tuple(parts))
    return out


def rename_in_definition(struct, old, new):
    """Rename the member inside `typedef struct ... { ... } struct;`."""
    end = re.compile(r"^\}\s*" + re.escape(struct) + r"\s*;", re.M)
    for pat in DEF_FILES:
        for p in sorted(ROOT.glob(pat)):
            text = p.read_text(encoding="utf-8")
            m = end.search(text)
            if not m:
                continue
            depth = 0
            i = m.start()
            while i > 0:
                c = text[i]
                if c == "}":
                    depth += 1
                elif c == "{":
                    depth -= 1
                    if depth == 0:
                        break
                i -= 1
            body = text[i:m.end()]
            hits = len(re.findall(r"\b" + re.escape(old) + r"\b", body))
            if hits == 0 and re.search(r"\b" + re.escape(new) + r"\b", body):
                return p
            if hits != 1:
                sys.exit(f"{struct}.{old}: found {hits} times in its definition in {p.relative_to(ROOT)}")
            if re.search(r"\b" + re.escape(new) + r"\b", body):
                sys.exit(f"{struct} already has a member {new}")
            body = re.sub(r"\b" + re.escape(old) + r"\b", new, body)
            p.write_text(text[:i] + body + text[m.end():], encoding="utf-8")
            return p
    sys.exit(f"no definition of {struct} found")


def compile_flags():
    cc = json.loads((ROOT / "build/port/compile_commands.json").read_text())
    game = next(e for e in cc if "/src/" in e["file"] and "/port/" not in e["file"])
    port = next(e for e in cc if "/port/src/" in e["file"] and e["file"].endswith(".c"))

    def strip(e):
        args = shlex.split(e["command"]) if "command" in e else e["arguments"]
        keep = []
        skip = False
        for a in args[1:]:
            if skip:
                skip = False
                continue
            if a in ("-o", "-c", "-MF", "-MT"):
                skip = True
                continue
            if a == e["file"] or a.startswith("-W") or a in ("-MD", "-g"):
                continue
            keep.append(a)
        return args[0], keep, e["directory"]

    return strip(game), strip(port)


def check(files, flags):
    (cc, args, cwd) = flags

    def one(f):
        r = subprocess.run([cc, *args, "-fsyntax-only", "-w", "-ferror-limit=0", str(f)],
                           cwd=cwd, capture_output=True, text=True)
        return r.stderr

    with ThreadPoolExecutor(16) as ex:
        return "".join(ex.map(one, files))


def main():
    if len(sys.argv) != 2:
        sys.exit(__doc__)
    fields = load(sys.argv[1])
    for struct, old, new in fields:
        p = rename_in_definition(struct, old, new)
        print(f"{struct}.{old} -> {new} ({p.relative_to(ROOT)})")

    game_flags, port_flags = compile_flags()
    game_files = sorted(ROOT.glob("src/**/*.c"))
    port_files = sorted(ROOT.glob("port/src/*.c"))
    olds = {(s, o): n for s, o, n in fields}
    err = re.compile(
        r"^(.*?):(\d+):(\d+): error: (?:no member named '(\w+)' in '(?:struct )?(\w+)'"
        r"|field designator '(\w+)' does not refer to any field in type '(?:struct )?(\w+)')")
    note_re = re.compile(r"^(.*?):(\d+):(\d+): note: expanded from macro")
    total = 0
    for rnd in range(20):
        out = check(game_files, game_flags) + check(port_files, port_flags)
        fixes = {}
        lines_out = out.splitlines()
        for k, line in enumerate(lines_out):
            m = err.match(line)
            if not m:
                continue
            old = m.group(4) or m.group(6)
            struct = m.group(5) or m.group(7)
            if (struct, old) not in olds:
                continue
            where = (m.group(1), m.group(2), m.group(3))
            for note in lines_out[k + 1:]:
                n = note_re.match(note)
                if not n:
                    if " note: " in note or note.startswith(" ") or note.startswith("\t"):
                        continue
                    break
                where = n.groups()
            fixes.setdefault(Path(where[0]).resolve(), set()).add((int(where[1]), int(where[2]), old, olds[(struct, old)]))
        if not fixes:
            break
        for path, spots in fixes.items():
            lines = path.read_text(encoding="utf-8").split("\n")
            for ln, col, old, new in sorted(spots, key=lambda s: -s[1]):
                s = lines[ln - 1]
                i = col - 1
                if s[i:i + len(old)] != old:
                    i = s.find(old, i)
                if i < 0 or s[i:i + len(old)] != old:
                    sys.exit(f"{path}:{ln}:{col}: cannot find {old}")
                lines[ln - 1] = s[:i] + new + s[i + len(old):]
                total += 1
            path.write_text("\n".join(lines), encoding="utf-8")
    print(f"{total} uses renamed")
    left = [l for l in (check(game_files, game_flags) + check(port_files, port_flags)).splitlines()
            if any(f"'{o}'" in l for _, o in olds)]
    if left:
        print("still unresolved:\n" + "\n".join(left[:20]))
        sys.exit(1)


if __name__ == "__main__":
    main()
