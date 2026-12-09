"""Record matching progress history and render README progress SVGs (treemap + chart)."""

import argparse
from datetime import datetime
import json
import subprocess
from xml.sax.saxutils import escape
import yaml

from common import ROOT, TARGETS, read_json
from inventory import build_inventory
from split import SIZE_RE, SYMBOL_RE

HISTORY = ROOT / "config/progress-history.json"
GRAPH_DIR = ROOT / "docs"
GRAPH_NAME = "progress.svg"
MAP_NAMES = {"MAIN.BIN": "progress-map-main.svg"}
LABELS = {"MAIN.BIN": "Main game"}
TITLES = {"MAIN.BIN": "Tetris: The Grand Master (MAIN.BIN)"}


def parse_timestamp(snapshot):
    raw = snapshot.get("timestamp") or snapshot["date"]
    dt = datetime.fromisoformat(raw)
    if dt.tzinfo is not None:
        dt = dt.astimezone().replace(tzinfo=None)
    return dt


def git_output(*args):
    res = subprocess.run(["git", *args], cwd=ROOT, capture_output=True, text=True, check=False)
    return res.stdout if res.returncode == 0 else None


def parse_units_from_text(yaml_text, sym_text):
    cfg = yaml.safe_load(yaml_text)
    symbols = {}
    if sym_text:
        for line in sym_text.splitlines():
            m = SYMBOL_RE.match(line)
            if not m:
                continue
            sym_name, addr_str, rest = m.groups()
            sz_m = SIZE_RE.search(rest)
            size = int(sz_m.group(1), 0) if sz_m else None
            symbols[int(addr_str, 0)] = (sym_name, size)
    main = next(
        (seg for seg in cfg.get("segments", []) if isinstance(seg, dict) and seg.get("name") == "main"),
        None,
    )
    if main is None:
        return []
    file_addr = int(main["vram"]) - int(main["start"])
    subs = main.get("subsegments", [])
    units = []
    for idx, sub in enumerate(subs):
        if not (isinstance(sub, list) and len(sub) >= 3 and sub[1] == "c"):
            continue
        offset = int(sub[0])
        addr = file_addr + offset
        _, sym_size = symbols.get(addr, (None, None))
        next_offset = int(subs[idx + 1][0]) if idx + 1 < len(subs) else offset
        span = next_offset - offset
        size = sym_size if sym_size is not None else span
        units.append((addr, addr + max(size, span), size))
    return units


def count_matched_from_units(units, known):
    matched_fns = 0
    matched_bytes = 0
    for start, end, size in units:
        inside = [(a, sz) for a, sz in known if start <= a < end]
        if len(inside) > 1:
            matched_fns += len(inside)
            matched_bytes += sum(sz for _, sz in inside)
        elif len(inside) == 1:
            matched_fns += 1
            matched_bytes += inside[0][1]
        else:
            matched_fns += 1
            matched_bytes += size
    return matched_fns, matched_bytes


def backfill_from_git():
    inventory = build_inventory()
    fn_map = {name: sorted((fn["address"], fn["size"]) for fn in inventory[name]) for name in TARGETS}
    totals = {
        name: {
            "total_functions": len(fn_map[name]),
            "total_bytes": sum(sz for _, sz in fn_map[name]),
        }
        for name in TARGETS
    }
    log = git_output("log", "--reverse", "--format=%h %aI", "--", "config/splat.yaml")
    if not log:
        raise ValueError("No git history found for config/splat.yaml")

    history = []
    for line in log.splitlines():
        if not line.strip():
            continue
        commit, ts = line.split(" ", 1)
        targets = {}
        for name in TARGETS:
            yaml_text = git_output("show", f"{commit}:config/splat.yaml")
            if not yaml_text:
                targets[name] = {
                    "functions": 0,
                    "total_functions": totals[name]["total_functions"],
                    "bytes": 0,
                    "total_bytes": totals[name]["total_bytes"],
                }
                continue
            sym_text = git_output("show", f"{commit}:config/symbols.txt") or ""
            units = parse_units_from_text(yaml_text, sym_text)
            mfns, mbytes = count_matched_from_units(units, fn_map[name])
            targets[name] = {
                "functions": mfns,
                "total_functions": totals[name]["total_functions"],
                "bytes": mbytes,
                "total_bytes": totals[name]["total_bytes"],
            }
        if history and history[-1]["targets"] == targets:
            continue
        history.append({"timestamp": ts, "commit": commit, "targets": targets})

    pending = HISTORY.with_suffix(".tmp")
    pending.write_text(json.dumps(history, indent=2) + "\n", encoding="utf-8")
    pending.replace(HISTORY)
    return history


def record_snapshot(history):
    inventory = build_inventory()
    handwritten = load_handwritten_addrs()
    targets = {}
    for name in TARGETS:
        funcs = inventory[name]
        matched = [fn for fn in funcs if fn["matched"] or fn["address"] in handwritten]
        targets[name] = {
            "functions": len(matched),
            "total_functions": len(funcs),
            "bytes": sum(fn["size"] for fn in matched),
            "total_bytes": sum(fn["size"] for fn in funcs),
        }
    if history and history[-1]["targets"] == targets:
        return
    now = datetime.now().astimezone().isoformat(timespec="seconds")
    history.append({"timestamp": now, "targets": targets})
    pending = HISTORY.with_suffix(".tmp")
    pending.write_text(json.dumps(history, indent=2) + "\n", encoding="utf-8")
    pending.replace(HISTORY)


def squarify(items, x, y, w, h):
    """Bruls-Huizing-van Wijk squarified treemap layout."""
    if not items or w <= 0 or h <= 0:
        return []
    total = sum(v for v, _ in items)
    if total <= 0:
        return []
    scale = (w * h) / total
    areas = [(v * scale, p) for v, p in items]
    rects = []

    def worst(row, side):
        s = sum(a for a, _ in row)
        if s <= 0 or side <= 0:
            return float("inf")
        rmax = max(a for a, _ in row)
        rmin = min(a for a, _ in row)
        s2 = s * s
        side2 = side * side
        return max((side2 * rmax) / s2, s2 / (side2 * rmin))

    def layout_row(row, rx, ry, rw, rh):
        s = sum(a for a, _ in row)
        if rw >= rh:
            col_w = s / rh if rh > 0 else 0
            cy = ry
            for a, p in row:
                ch = a / col_w if col_w > 0 else 0
                rects.append((rx, cy, col_w, ch, p))
                cy += ch
            return rx + col_w, ry, rw - col_w, rh
        row_h = s / rw if rw > 0 else 0
        cx = rx
        for a, p in row:
            cw = a / row_h if row_h > 0 else 0
            rects.append((cx, ry, cw, row_h, p))
            cx += cw
        return rx, ry + row_h, rw, rh - row_h

    rx, ry, rw, rh = x, y, w, h
    row = []
    for item in areas:
        side = min(rw, rh)
        if not row or worst(row + [item], side) <= worst(row, side):
            row.append(item)
        else:
            rx, ry, rw, rh = layout_row(row, rx, ry, rw, rh)
            row = [item]
    if row:
        layout_row(row, rx, ry, rw, rh)
    return rects


def render_progress_map(target, funcs):
    width = 1200
    pad_x = 14
    inner_w = width - 2 * pad_x
    header_h = 84
    bottom_pad = 14
    colors = {"matched": "#3fb950", "handwritten": "#d29922", "asm": "#da3633"}

    total_bytes = sum(f["size"] for f in funcs)
    matched_bytes = sum(f["size"] for f in funcs if f["status"] in ("matched", "handwritten"))
    matched_fns = sum(1 for f in funcs if f["status"] in ("matched", "handwritten"))
    pct = (matched_bytes / total_bytes * 100.0) if total_bytes else 0.0
    tile_h = 380.0
    total_h = int(round(header_h + tile_h + bottom_pad))
    stats_x = pad_x + round(len(f"{pct:.2f}% matched") * 12.1) + 14

    out = [
        f'<svg xmlns="http://www.w3.org/2000/svg" width="{width}" height="{total_h}" viewBox="0 0 {width} {total_h}" font-family="ui-monospace,Menlo,Consolas,monospace">',
        f'<rect width="{width}" height="{total_h}" fill="#0d1117"/>',
        f'<text x="{pad_x}" y="34" fill="#e6edf3" font-size="24" font-weight="700">{escape(TITLES[target])}</text>',
        f'<text x="{pad_x}" y="62" fill="#3fb950" font-size="20" font-weight="700">{pct:.2f}% matched</text>',
        f'<text x="{stats_x}" y="62" fill="#8b949e" font-size="14">{matched_bytes:,} / {total_bytes:,} bytes · {matched_fns:,} / {len(funcs):,} functions</text>',
    ]
    for lname, lcol, lx in (("matched", "#3fb950", 870), ("hand-asm", "#d29922", 975), ("asm", "#da3633", 1090)):
        out.append(f'<rect x="{lx}" y="48" width="14" height="14" rx="2" fill="{lcol}"/>')
        out.append(f'<text x="{lx + 20}" y="60" fill="#e6edf3" font-size="13">{lname}</text>')

    out.append(f'<rect x="{pad_x}" y="{header_h}" width="{inner_w}" height="{tile_h:.2f}" fill="none" stroke="#30363d" stroke-width="1"/>')
    rects = squarify([(f["size"], f) for f in funcs if f["size"] > 0], pad_x, header_h, inner_w, tile_h)
    for rx, ry, rw, rh, fn in rects:
        title = escape(f"{fn['name']}  ·  {fn['size']:,} bytes  ·  {fn['status']}")
        col = colors[fn["status"]]
        out.append(
            f'<rect x="{rx:.2f}" y="{ry:.2f}" width="{rw:.2f}" height="{rh:.2f}" '
            f'fill="{col}" stroke="#0d1117" stroke-width="0.6"><title>{title}</title></rect>'
        )
    out.append("</svg>\n")
    path = GRAPH_DIR / MAP_NAMES[target]
    path.write_text("\n".join(out), encoding="utf-8")
    return path


def load_handwritten_addrs():
    log_path = ROOT / "config" / "match-log.jsonl"
    addrs = set()
    if not log_path.is_file():
        return addrs
    for line in log_path.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line:
            continue
        try:
            ev = json.loads(line)
        except ValueError:
            continue
        if ev.get("event") == "asm" and ev.get("address"):
            addrs.add(int(ev["address"], 16))
    return addrs


def plot_progress_maps():
    inventory = build_inventory()
    handwritten = load_handwritten_addrs()
    GRAPH_DIR.mkdir(exist_ok=True)
    written = []
    for name in MAP_NAMES:
        funcs = [
            {
                "name": fn["name"],
                "size": fn["size"],
                "status": "matched" if fn["matched"] else ("handwritten" if fn["address"] in handwritten else "asm"),
            }
            for fn in inventory[name]
        ]
        funcs.sort(key=lambda f: f["size"], reverse=True)
        written.append(render_progress_map(name, funcs))
    return written


def log_points(target, totals):
    """One point per logged match, using the per-function match time from config/match-log.jsonl."""
    log_path = ROOT / "config/match-log.jsonl"
    if not log_path.is_file():
        return []
    events = []
    for line in log_path.read_text(encoding="utf-8").splitlines():
        if not line.strip():
            continue
        e = json.loads(line)
        if e.get("target", target) == target and e.get("ts"):
            events.append(e)
    events.sort(key=lambda e: e["ts"])
    points, funcs, size, seen = [], 0, 0, set()
    for e in events:
        key = e.get("address") or e.get("name")
        if key in seen:
            continue
        seen.add(key)
        funcs += 1
        size += int(e.get("size", 0))
        stamp = datetime.fromisoformat(e["ts"].replace("Z", "+00:00")).astimezone().isoformat()
        points.append({"timestamp": stamp, "targets": {target: {**totals, "functions": funcs, "bytes": size}}})
    return points


def plot_history(history):
    import matplotlib
    matplotlib.use("Agg")
    matplotlib.rcParams["svg.fonttype"] = "path"
    matplotlib.rcParams["svg.hashsalt"] = "tgmj"
    import matplotlib.dates as mdates
    import matplotlib.pyplot as plt
    from matplotlib.ticker import FuncFormatter, PercentFormatter

    colors = {"MAIN.BIN": "#1766af"}
    GRAPH_DIR.mkdir(exist_ok=True)
    fig, axis = plt.subplots(figsize=(10, 5.5), layout="constrained")
    all_dates = []
    for target, label in LABELS.items():
        points = [s for s in history if target in s["targets"]]
        if not points:
            continue
        points = log_points(target, points[-1]["targets"][target]) or points
        dates = [parse_timestamp(s) for s in points]
        all_dates.extend(dates)
        last = points[-1]["targets"][target]
        for key, style, width in (("functions", "-", 2.5), ("bytes", "--", 1.5)):
            total = last.get(f"total_{key}", 0)
            values = [min(s["targets"][target][key] / total * 100, 100) if total else 0 for s in points]
            if key == "functions":
                lbl = f"{label}: {values[-1]:.2f}% ({last['functions']:,} / {total:,} functions)"
            else:
                lbl = f"{label}, bytes ({values[-1]:.2f}%)"
            if len(dates) == 1:
                axis.plot(dates, values, marker="o", color=colors[target], linestyle=style, label=lbl, clip_on=True)
            else:
                axis.step(dates, values, where="post", color=colors[target], linewidth=width, linestyle=style, label=lbl, clip_on=True)

    fig.suptitle("Tetris: The Grand Master (tgmj) decompilation progress", fontsize=15, fontweight="bold")
    axis.set_title("Percentage of Arika game functions (solid) and bytes (dashed) matched to C", fontsize=11)
    axis.set_ylim(0, 100)
    axis.set_ylabel("Decompilation progress")
    axis.set_xlabel("Date")
    axis.yaxis.set_major_formatter(PercentFormatter(decimals=0))
    axis.grid(alpha=0.3)
    fig.legend(loc="outside lower center", ncol=2, frameon=True)

    if len(set(all_dates)) == 1:
        center = mdates.date2num(all_dates[0])
        axis.set_xlim(center - 1, center + 1)
        axis.set_xticks([center], [all_dates[0].isoformat(timespec="minutes")])
    else:
        start_day = min(all_dates).replace(hour=0, minute=0, second=0, microsecond=0)
        end_date = max(all_dates)
        if (end_date - min(all_dates)).total_seconds() <= 36 * 3600:
            ordered = sorted(set(all_dates))
            span = ordered[-1] - ordered[0]
            left = ordered[0]
            if len(ordered) > 2 and (ordered[1] - ordered[0]) > span * 0.08:
                left = ordered[1] - span * 0.02
            axis.set_xlim(left=left)
            locator = mdates.AutoDateLocator(minticks=4, maxticks=10)
            axis.xaxis.set_major_locator(locator)
            axis.xaxis.set_major_formatter(mdates.DateFormatter("%H:%M"))
            axis.set_xlabel(f"Local time, {min(all_dates).day} {min(all_dates).strftime('%b %Y')}")
        elif (end_date - start_day).days <= 14:
            axis.set_xlim(left=start_day)
            axis.xaxis.set_major_locator(mdates.DayLocator())
            axis.xaxis.set_major_formatter(FuncFormatter(lambda x, _: f"{mdates.num2date(x).day} {mdates.num2date(x).strftime('%b')}"))
            years = f"{start_day.year}" if start_day.year == end_date.year else f"{start_day.year}–{end_date.year}"
            axis.set_xlabel(f"Date ({years})")
        else:
            locator = mdates.AutoDateLocator(minticks=3, maxticks=6)
            axis.xaxis.set_major_locator(locator)
            axis.xaxis.set_major_formatter(mdates.ConciseDateFormatter(locator))

    path = GRAPH_DIR / GRAPH_NAME
    fig.savefig(path, facecolor="white", metadata={"Date": None, "Creator": "tools/progress.py"})
    plt.close(fig)
    return [path, *plot_progress_maps()]


def main():
    parser = argparse.ArgumentParser(description="Record matching progress history and render progress SVGs.")
    parser.add_argument("--record", action="store_true", help="Record a snapshot into config/progress-history.json")
    parser.add_argument("--backfill", action="store_true", help="Rebuild history from git commits")
    parser.add_argument("--plot", action="store_true", help="Render docs/progress.svg and docs/progress-map-main.svg")
    args = parser.parse_args()

    if args.backfill:
        history = backfill_from_git()
        print(HISTORY.relative_to(ROOT))
    else:
        history = read_json(HISTORY) if HISTORY.is_file() else []
    if args.record:
        record_snapshot(history)
        print(HISTORY.relative_to(ROOT))
    if args.plot or (not args.record and not args.backfill):
        if not history:
            raise ValueError("No snapshots. Run with --record first.")
        for path in plot_history(history):
            print(path.relative_to(ROOT))


if __name__ == "__main__":
    try:
        main()
    except (ImportError, OSError, ValueError, subprocess.CalledProcessError) as err:
        raise SystemExit(f"Progress graph failed: {err}")
