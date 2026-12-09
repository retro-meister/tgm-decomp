"""C declarations of a source file with MIPS o32 sizes, for tools that turn ROM bytes into initializers.

`Decls(path)` preprocesses the file with the project's cpp, drops function bodies and parses the rest with
pycparser. `decls.externs[name]` is the type of a declared object, `decls.defined` the names the file
defines itself. Types are small tuples:

    ("int", size, signed)        ("ptr", pointee)        ("func",)        ("void",)
    ("array", elem, count|None)  ("struct"|"union", name, [(field, type, offset)], size, align)
"""
from pathlib import Path
import re
import subprocess

from pycparser import c_ast, c_parser

from common import ROOT, TOOLCHAINS, compiler_dir, require_local, target_compiler

INTS = {
    "char": (1, True), "signed char": (1, True), "unsigned char": (1, False),
    "short": (2, True), "unsigned short": (2, False),
    "int": (4, True), "unsigned": (4, False), "long": (4, True), "unsigned long": (4, False),
}


def preprocess(path):
    local = require_local()
    cpp = compiler_dir(target_compiler("MAIN.BIN", local)) / "cpp"
    proc = subprocess.run([str(cpp), *TOOLCHAINS["cpp_flags"], str(path)], cwd=ROOT, capture_output=True)
    if proc.returncode != 0:
        raise SystemExit(proc.stderr.decode("utf-8", "replace"))
    return proc.stdout.decode("latin-1")


def strip_bodies(text):
    """Replace every function body by `;` and blank out string and char literals' contents."""
    out, i, n, depth = [], 0, len(text), 0
    last = ""
    while i < n:
        c = text[i]
        if c in "\"'":
            j = i + 1
            while j < n and text[j] != c:
                j += 2 if text[j] == "\\" else 1
            out.append(c + ("x" if c == "'" else "") + c)
            i = j + 1
            last = c
            continue
        if c == "{" and depth == 0 and last == ")":
            j, d = i, 0
            while True:
                ch = text[j]
                if ch in "\"'":
                    j += 1
                    while text[j] != ch:
                        j += 2 if text[j] == "\\" else 1
                elif ch == "{":
                    d += 1
                elif ch == "}":
                    d -= 1
                    if d == 0:
                        break
                j += 1
            out.append(";")
            i = j + 1
            last = ";"
            continue
        if c == "{":
            depth += 1
        elif c == "}":
            depth -= 1
        if not c.isspace():
            last = c
        out.append(c)
        i += 1
    return "".join(out)


def sizeof(t):
    k = t[0]
    if k == "int":
        return t[1]
    if k == "ptr":
        return 4
    if k == "array":
        return None if t[2] is None else sizeof(t[1]) * t[2]
    if k in ("struct", "union"):
        return t[3]
    raise ValueError(f"no size for {k}")


def alignof(t):
    k = t[0]
    if k == "int":
        return t[1]
    if k == "ptr":
        return 4
    if k == "array":
        return alignof(t[1])
    if k in ("struct", "union"):
        return t[4]
    raise ValueError(f"no alignment for {k}")


class Decls:
    def __init__(self, path):
        self.path = Path(path)
        text = strip_bodies(preprocess(self.path))
        text = re.sub(r"\b(static\s+)?inline\b", "", text)
        text = re.sub(r"\b__inline__\b|\b__extension__\b", "", text)
        self.ast = c_parser.CParser().parse(text, str(path))
        self.typedefs, self.tags, self.externs, self.defined, self.funcs = {}, {}, {}, set(), set()
        self.enums = {}
        for node in self.ast.ext:
            if isinstance(node, c_ast.Typedef):
                self.typedefs[node.name] = node.type
                self._note_tags(node.type)
            elif isinstance(node, c_ast.Decl):
                self._note_tags(node.type)
                if node.name is None:
                    continue
                if isinstance(node.type, c_ast.FuncDecl):
                    self.funcs.add(node.name)
                    continue
                try:
                    self.externs[node.name] = self.resolve(node.type)
                except (ValueError, KeyError) as err:
                    self.externs[node.name] = ("unknown", str(err))
                if node.init is not None or "extern" not in node.storage:
                    self.defined.add(node.name)

    def _note_tags(self, node):
        while isinstance(node, (c_ast.TypeDecl, c_ast.PtrDecl, c_ast.ArrayDecl)):
            node = node.type
        if isinstance(node, (c_ast.Struct, c_ast.Union)) and node.decls is not None:
            if node.name:
                self.tags[node.name] = node
            for d in node.decls:
                self._note_tags(d.type)
        if isinstance(node, c_ast.Enum) and node.values is not None:
            val = 0
            for e in node.values.enumerators:
                if e.value is not None:
                    val = self.const(e.value)
                self.enums[e.name] = val
                val += 1

    def const(self, node):
        if isinstance(node, c_ast.Constant):
            v = node.value.rstrip("uUlL")
            return int(v, 0)
        if isinstance(node, c_ast.ID):
            return self.enums[node.name]
        if isinstance(node, c_ast.UnaryOp):
            if node.op == "sizeof":
                return sizeof(self.resolve(node.expr.type if isinstance(node.expr, c_ast.Typename) else node.expr))
            v = self.const(node.expr)
            return {"-": -v, "+": v, "~": ~v}[node.op]
        if isinstance(node, c_ast.BinaryOp):
            a, b = self.const(node.left), self.const(node.right)
            return {"+": a + b, "-": a - b, "*": a * b, "/": a // b if b else 0, "<<": a << b, ">>": a >> b,
                    "|": a | b, "&": a & b}[node.op]
        if isinstance(node, c_ast.Cast):
            return self.const(node.expr)
        raise ValueError(f"not a constant: {type(node).__name__}")

    def resolve(self, node):
        if isinstance(node, c_ast.Typename):
            return self.resolve(node.type)
        if isinstance(node, c_ast.TypeDecl):
            return self.resolve(node.type)
        if isinstance(node, c_ast.PtrDecl):
            if isinstance(node.type, c_ast.FuncDecl):
                return ("ptr", ("func",))
            try:
                return ("ptr", self.resolve(node.type))
            except (ValueError, KeyError):
                return ("ptr", ("void",))
        if isinstance(node, c_ast.FuncDecl):
            return ("func",)
        if isinstance(node, c_ast.ArrayDecl):
            return ("array", self.resolve(node.type), None if node.dim is None else self.const(node.dim))
        if isinstance(node, c_ast.IdentifierType):
            names = [x for x in node.names if x not in ("const", "volatile")]
            key = " ".join(names)
            if key in self.typedefs:
                return self.resolve(self.typedefs[key])
            if key == "void":
                return ("void",)
            words = [w for w in names if w != "int"] or ["int"]
            if "signed" in words and len(words) > 1 and words != ["signed", "char"]:
                words.remove("signed")
            if words == ["signed"]:
                words = ["int"]
            if "unsigned" in words:
                words = ["unsigned"] + [w for w in words if w != "unsigned"]
            key = " ".join(words)
            if key in INTS:
                return ("int", *INTS[key])
            raise ValueError(f"unknown type {key}")
        if isinstance(node, c_ast.Enum):
            return ("int", 4, True)
        if isinstance(node, (c_ast.Struct, c_ast.Union)):
            if node.decls is None:
                if node.name not in self.tags:
                    raise ValueError(f"incomplete {node.name}")
                node = self.tags[node.name]
            fields, off, align, size = [], 0, 1, 0
            for d in node.decls:
                if getattr(d, "bitsize", None) is not None:
                    raise ValueError("bitfield")
                t = self.resolve(d.type)
                a, s = alignof(t), sizeof(t)
                if s is None:
                    raise ValueError("flexible member")
                align = max(align, a)
                if isinstance(node, c_ast.Union):
                    fields.append((d.name, t, 0))
                    size = max(size, s)
                else:
                    off = (off + a - 1) // a * a
                    fields.append((d.name, t, off))
                    off += s
                    size = off
            size = (size + align - 1) // align * align
            return ("union" if isinstance(node, c_ast.Union) else "struct", node.name, fields, size, align)
        raise ValueError(f"unhandled {type(node).__name__}")
