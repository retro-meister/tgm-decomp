"""Turn SJIS("...") literals in a UTF-8 C source into Shift-JIS byte strings.

The game's text is Shift-JIS (Windows code page 932). The source keeps it readable as UTF-8 inside
SJIS(...), and this writes each one out as an ordinary literal with every non-ASCII byte as an
octal escape, so neither compiler sees raw Shift-JIS (some second bytes are 0x5C, a backslash).
Any other non-ASCII text in the source is an error, so text left unwrapped can't slip through.

Used by tools/compile.py for the PS1 build and by port/CMakeLists.txt for the port.
"""

import re
import sys
from pathlib import Path

SJIS_CALL = re.compile(r'\bSJIS\s*\(((?:\s*"(?:[^"\\\n]|\\.)*")+)\s*\)')
C_STRING = re.compile(r'"((?:[^"\\\n]|\\.)*)"')
SIMPLE_ESCAPES = {"n": 10, "t": 9, "r": 13, "a": 7, "b": 8, "f": 12, "v": 11, "\\": 92, '"': 34, "'": 39, "?": 63}


def literal_bytes(body):
    """The bytes a C string literal body stands for, with its text in code page 932."""
    out = bytearray()
    i = 0
    while i < len(body):
        c = body[i]
        if c != "\\":
            out += c.encode("cp932")
            i += 1
            continue
        e = body[i + 1]
        if e in SIMPLE_ESCAPES:
            out.append(SIMPLE_ESCAPES[e])
            i += 2
        elif e in "01234567":
            m = re.match(r"[0-7]{1,3}", body[i + 1:])
            out.append(int(m.group(0), 8) & 0xFF)
            i += 1 + len(m.group(0))
        elif e == "x":
            m = re.match(r"[0-9A-Fa-f]+", body[i + 2:])
            out.append(int(m.group(0), 16) & 0xFF)
            i += 2 + len(m.group(0))
        else:
            raise ValueError(f"unknown escape \\{e}")
    return bytes(out)


def escape(data):
    out = []
    for b in data:
        if b == 0x22:
            out.append('\\"')
        elif b == 0x5C:
            out.append("\\\\")
        elif b == 0x0A:
            out.append("\\n")
        elif 0x20 <= b < 0x7F:
            out.append(chr(b))
        else:
            out.append(f"\\{b:03o}")
    return '"' + "".join(out) + '"'


def expand(text, name="<source>"):
    def call(m):
        data = b"".join(literal_bytes(s.group(1)) for s in C_STRING.finditer(m.group(1)))
        return escape(data) + "\n" * m.group(0).count("\n")

    try:
        out = SJIS_CALL.sub(call, text)
    except (UnicodeEncodeError, ValueError) as err:
        raise SystemExit(f"{name}: {err}")
    for n, line in enumerate(out.splitlines(), 1):
        if not line.isascii():
            raise SystemExit(f"{name}:{n}: non-ASCII text outside SJIS(...)")
    return out


def main():
    source, dest = map(Path, sys.argv[1:])
    text = expand(source.read_text(encoding="utf-8"), str(source))
    dest.parent.mkdir(parents=True, exist_ok=True)
    dest.write_text(f'#line 1 "{source.as_posix()}"\n{text}', encoding="utf-8")


if __name__ == "__main__":
    main()
