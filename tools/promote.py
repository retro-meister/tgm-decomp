"""Promote a matched C function into config/splat.yaml + config/symbols.txt, verify, and log timestamp."""

import argparse
from datetime import datetime, timezone
import json
from pathlib import Path
import re
import shutil
import subprocess
import sys

from common import CONFIG, ROOT, TARGETS, objdiff_path
from inventory import build_inventory
from split import load_splat_config, splat_yaml_path, symbols_path

MATCH_LOG = CONFIG / "match-log.jsonl"
SUBSEG_LINE_RE = re.compile(r"^(\s*)-\s*\[\s*(0x[0-9a-fA-F]+|\d+)\s*,\s*(\w+)\s*,\s*([^\]]+?)\s*\]\s*$")
ASM_HACK_RE = re.compile(r"\b(?:__asm__|__asm|asm)\b")
PRAGMA_RE = re.compile(r"^\s*#\s*pragma\b", re.MULTILINE)
VOLATILE_RE = re.compile(r"\bvolatile\b")


def validate_c_source(src_path, allow_volatile=False, allow_pragma=False):
    text = Path(src_path).read_text(encoding="utf-8")
    if ASM_HACK_RE.search(text):
        raise ValueError(f"Banned inline/register asm hack in {src_path}")
    if not allow_pragma and PRAGMA_RE.search(text):
        raise ValueError(f"Banned #pragma in {src_path} (pass --allow-pragma only if genuine dev pragma)")
    if not allow_volatile and VOLATILE_RE.search(text):
        raise ValueError(f"Unapproved volatile in {src_path} (pass --allow-volatile only if genuine MMIO/dev usage)")


def find_function_meta(query):
    inv = build_inventory()["MAIN.BIN"]
    addr_q = None
    if query.lower().startswith("0x") or re.fullmatch(r"[0-9a-fA-F]{8}", query):
        addr_q = int(query, 16)
    for fn in inv:
        if fn["name"] == query or (addr_q is not None and fn["address"] == addr_q):
            return fn
    raise ValueError(f"Function not found in MAIN.BIN game inventory: {query}")


def update_symbols_txt(sym_path, name, addr, size):
    text = sym_path.read_text(encoding="utf-8")
    entry = f"{name} = {addr:#010x}; // type:func size:{size:#x}"
    pattern = re.compile(rf"^\s*{re.escape(name)}\s*=\s*0x[0-9a-fA-F]+.*$", re.MULTILINE)
    if pattern.search(text):
        new_text = pattern.sub(entry, text, count=1)
    else:
        anchor = "// Known Arika game functions\n"
        if anchor in text:
            new_text = text.replace(anchor, anchor + entry + "\n", 1)
        else:
            new_text = text.rstrip("\n") + "\n" + entry + "\n"
    sym_path.write_text(new_text, encoding="utf-8")


def split_splat_yaml(yaml_path, rom_start, rom_end, unit_name):
    """Split the enclosing asm subsegment in config/splat.yaml to insert [rom_start, c, unit_name]."""
    cfg = load_splat_config("MAIN.BIN")
    main = next(seg for seg in cfg["segments"] if isinstance(seg, dict) and seg.get("name") == "main")
    subs = main["subsegments"]

    # Determine end offset of each subsegment
    seg_end = int(cfg["segments"][1][0])
    target_idx = None
    enclosing_start = None
    enclosing_end = None
    for idx, sub in enumerate(subs):
        start = int(sub[0])
        end = int(subs[idx + 1][0]) if idx + 1 < len(subs) else seg_end
        if sub[1] == "asm" and start <= rom_start and rom_end <= end:
            target_idx = idx
            enclosing_start = start
            enclosing_end = end
            break
    if target_idx is None:
        raise ValueError(
            f"No single asm subsegment encloses ROM range {rom_start:#x}..{rom_end:#x} in {yaml_path.relative_to(ROOT)}"
        )

    lines = yaml_path.read_text(encoding="utf-8").splitlines(keepends=True)
    out_lines = []
    replaced = False
    for line in lines:
        m = SUBSEG_LINE_RE.match(line.rstrip("\r\n"))
        if m and not replaced:
            indent, off_str, kind, _seg_name = m.groups()
            off = int(off_str, 0)
            if off == enclosing_start and kind == "asm":
                if enclosing_start < rom_start:
                    out_lines.append(f"{indent}- [{enclosing_start:#x}, asm, game_{enclosing_start:06x}]\n")
                out_lines.append(f"{indent}- [{rom_start:#x}, c, {unit_name}]\n")
                if rom_end < enclosing_end:
                    out_lines.append(f"{indent}- [{rom_end:#x}, asm, game_{rom_end:06x}]\n")
                replaced = True
                continue
        out_lines.append(line)

    if not replaced:
        raise ValueError(f"Failed to locate subsegment line at {enclosing_start:#x} in {yaml_path}")
    yaml_path.write_text("".join(out_lines), encoding="utf-8")


def find_jump_tables(name):
    """Return the contiguous ROM range [start, end) of the jump tables a function's asm references, or None."""
    base_vram = int(TARGETS["MAIN.BIN"]["vram"], 0)
    asm_dir = ROOT / "build" / "split" / "asm"
    body = None
    for path in sorted(p for p in asm_dir.rglob("*.s") if not {"data", "matchings"} & set(p.relative_to(asm_dir).parts[:-1])):
        text = path.read_text(encoding="utf-8")
        m = re.search(rf"^glabel {re.escape(name)}$.*?^endlabel {re.escape(name)}$", text, re.M | re.S)
        if m:
            body = m.group(0)
            break
    if body is None:
        return None
    tables = sorted(set(re.findall(r"\bjtbl_([0-9A-Fa-f]{8})\b", body)))
    if not tables:
        return None
    ranges = []
    rodata = "".join(p.read_text(encoding="utf-8") for p in sorted((asm_dir / "data").rglob("*.rodata.s")))
    for tb in tables:
        m = re.search(rf"^dlabel jtbl_{tb}$(.*?)^enddlabel jtbl_{tb}$", rodata, re.M | re.S)
        if not m:
            raise ValueError(f"Jump table jtbl_{tb} not found in split rodata")
        words = len(re.findall(r"\.word", m.group(1)))
        start = int(tb, 16) - base_vram
        ranges.append((start, start + words * 4))
    ranges.sort()
    for (_, e0), (s1, _) in zip(ranges, ranges[1:]):
        if s1 - e0 not in (0, 4):
            raise ValueError(f"Jump tables of {name} are not contiguous in rodata: {[(hex(a), hex(b)) for a, b in ranges]}")
    return ranges[0][0], ranges[-1][1]


def split_rodata_yaml(yaml_path, rom_start, rom_end, unit_name):
    """Carve [rom_start, rom_end) out of the enclosing `rodata` subsegment as [rom_start, .rodata, unit_name]."""
    cfg = load_splat_config("MAIN.BIN")
    main = next(seg for seg in cfg["segments"] if isinstance(seg, dict) and seg.get("name") == "main")
    subs = main["subsegments"]
    seg_end = int(cfg["segments"][1][0])
    enclosing = None
    for idx, sub in enumerate(subs):
        start = int(sub[0])
        end = int(subs[idx + 1][0]) if idx + 1 < len(subs) else seg_end
        if sub[1] == "rodata" and start <= rom_start and rom_end <= end:
            enclosing = (start, end)
            break
    if enclosing is None:
        raise ValueError(f"No rodata subsegment encloses ROM range {rom_start:#x}..{rom_end:#x}")
    lines = yaml_path.read_text(encoding="utf-8").splitlines(keepends=True)
    out, replaced = [], False
    for line in lines:
        m = SUBSEG_LINE_RE.match(line.rstrip("\r\n"))
        if m and not replaced:
            indent, off_str, kind, seg_name = m.groups()
            if int(off_str, 0) == enclosing[0] and kind == "rodata":
                if enclosing[0] < rom_start:
                    out.append(f"{indent}- [{enclosing[0]:#x}, rodata, {seg_name.strip()}]\n")
                out.append(f"{indent}- [{rom_start:#x}, .rodata, {unit_name}]\n")
                if rom_end < enclosing[1]:
                    out.append(f"{indent}- [{rom_end:#x}, rodata, rodata_{rom_end:06x}]\n")
                replaced = True
                continue
        out.append(line)
    if not replaced:
        raise ValueError(f"Failed to locate rodata subsegment line at {enclosing[0]:#x}")
    yaml_path.write_text("".join(out), encoding="utf-8")


def append_match_log(name, address, size, source_rel, tier, agent=None, note=None, event="match"):
    now = datetime.now(timezone.utc).strftime("%Y-%m-%dT%H:%M:%S.%f")[:-3] + "Z"
    ts = now
    stamp = ROOT / "build" / "match" / name / "matched.json"
    if event == "match" and stamp.is_file():
        try:
            first = json.loads(stamp.read_text(encoding="utf-8")).get("ts")
            if first and first < now:
                ts = first
        except (OSError, ValueError):
            pass
    record = {
        "ts": ts,
        "event": event,
        "target": "MAIN.BIN",
        "name": name,
        "address": f"{address:#010x}",
        "size": size,
        "tier": tier,
    }
    if source_rel:
        record["source"] = source_rel
    if agent:
        record["agent"] = agent
    if note:
        record["note"] = note
    if ts != now:
        record["promoted_ts"] = now
    with MATCH_LOG.open("a", encoding="utf-8") as fh:
        fh.write(json.dumps(record, separators=(",", ":")) + "\n")
    return record


def main():
    parser = argparse.ArgumentParser(description="Promote a matched C function (or mark confirmed hand-written asm) and log exact UTC timestamp.")
    parser.add_argument("func", help="Function name or hex VRAM (e.g. 0x80031068)")
    parser.add_argument("--name", help="New symbol name (and default src/<name>.c filename)")
    parser.add_argument("--c", type=Path, help="Path to matched C file (copied to src/<unit>.c if outside src/)")
    parser.add_argument("--asm", action="store_true", help="Mark as confirmed hand-written assembly in config/match-log.jsonl")
    parser.add_argument("--agent", help="Optional agent/model tag recorded in config/match-log.jsonl")
    parser.add_argument("--note", help="Optional short note recorded in config/match-log.jsonl")
    parser.add_argument("--allow-volatile", action="store_true", help="Allow legitimate hardware/dev volatile usage")
    parser.add_argument("--allow-pragma", action="store_true", help="Allow legitimate dev #pragma usage")
    parser.add_argument("--rodata-from", help="VRAM where this function's own .rodata starts (e.g. string literals right before its jump table); carved together with the jump tables")
    parser.add_argument("--rodata-to", help="VRAM just past the end of this function's own .rodata; needed with --rodata-from when the function has no jump table (e.g. strings only)")
    args = parser.parse_args()

    fn = find_function_meta(args.func)
    if args.asm:
        if fn["matched"]:
            raise ValueError(f"{fn['name']} @ {fn['address']:#010x} is already matched in C")
        record = append_match_log(
            name=args.name or fn["name"],
            address=fn["address"],
            size=fn["size"],
            source_rel=None,
            tier=fn["tier"],
            agent=args.agent,
            note=args.note,
            event="asm",
        )
        print(f"Marked hand-written asm {record['name']} @ {record['address']} ({fn['size']} B) [{record['ts']}]")
        return

    if not args.c:
        raise ValueError("--c is required unless --asm is set")
    if fn["matched"]:
        raise ValueError(f"{fn['name']} @ {fn['address']:#010x} is already matched")

    sym_name = args.name or fn["name"]
    src_in = args.c.resolve()
    if not src_in.is_file():
        raise ValueError(f"C source file not found: {args.c}")
    validate_c_source(src_in, allow_volatile=args.allow_volatile, allow_pragma=args.allow_pragma)

    dst_src = ROOT / "src" / f"{sym_name}.c"
    created_src = False
    if src_in != dst_src.resolve():
        dst_src.write_text(src_in.read_text(encoding="utf-8"), encoding="utf-8")
        created_src = True

    base_vram = int(TARGETS["MAIN.BIN"]["vram"], 0)
    rom_start = fn["address"] - base_vram
    rom_end = rom_start + fn["size"]

    yaml_p = splat_yaml_path("MAIN.BIN")
    sym_p = symbols_path("MAIN.BIN")
    orig_yaml = yaml_p.read_text(encoding="utf-8")
    orig_sym = sym_p.read_text(encoding="utf-8")

    try:
        update_symbols_txt(sym_p, sym_name, fn["address"], fn["size"])
        jt = find_jump_tables(fn["name"])
        if args.rodata_from:
            ro_start = int(args.rodata_from, 0) - base_vram
            if jt and ro_start > jt[0]:
                raise ValueError("--rodata-from must not be after the function's jump tables")
            if args.rodata_to:
                ro_end = int(args.rodata_to, 0) - base_vram
                if jt and ro_end != jt[1]:
                    raise ValueError(f"--rodata-to must equal the end of the jump tables ({jt[1] + base_vram:#010x})")
            elif jt:
                ro_end = jt[1]
            else:
                raise ValueError("--rodata-from without a jump table needs --rodata-to to end the carved range")
            if ro_end <= ro_start:
                raise ValueError("--rodata-to must be after --rodata-from")
            jt = (ro_start, ro_end)
        elif args.rodata_to:
            raise ValueError("--rodata-to needs --rodata-from")
        split_splat_yaml(yaml_p, rom_start, rom_end, sym_name)
        if jt:
            split_rodata_yaml(yaml_p, jt[0], jt[1], sym_name)
        subprocess.run([sys.executable, "tools/configure.py"], cwd=ROOT, check=True)
        subprocess.run(["ninja"], cwd=ROOT, check=True)
        od = objdiff_path()
        if od.is_file():
            rep = subprocess.run(
                [str(od), "report", "generate", "-o", "-"],
                cwd=ROOT,
                capture_output=True,
                text=True,
                check=True,
            )
            data = json.loads(rep.stdout)
            unit = next((u for u in data["units"] if u["name"] == sym_name), None)
            if not unit or unit["measures"].get("fuzzy_match_percent") != 100.0:
                raise ValueError(f"objdiff did not report 100.0% match for {sym_name}")
    except Exception:
        yaml_p.write_text(orig_yaml, encoding="utf-8")
        sym_p.write_text(orig_sym, encoding="utf-8")
        if created_src and dst_src.is_file():
            dst_src.unlink()
        subprocess.run([sys.executable, "tools/configure.py"], cwd=ROOT, capture_output=True)
        raise

    stale = ROOT / "nonmatching" / sym_name
    if stale.is_dir():
        shutil.rmtree(stale)
    record = append_match_log(
        name=sym_name,
        address=fn["address"],
        size=fn["size"],
        source_rel=dst_src.relative_to(ROOT).as_posix(),
        tier=fn["tier"],
        agent=args.agent,
        note=args.note,
    )
    print(f"Promoted {sym_name} @ {fn['address']:#010x} ({fn['size']} B) -> {record['source']} [{record['ts']}]")


if __name__ == "__main__":
    try:
        main()
    except (OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Promote failed: {err}")
