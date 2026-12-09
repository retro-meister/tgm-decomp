"""Live progress dashboard with interactive treemap, SSE updates, timelapse replay, and Cloudflare Tunnel."""

import argparse
import fcntl
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import json
import re
import shutil
import subprocess
import threading
import time
from urllib.parse import parse_qs, urlparse

from common import CONFIG, ROOT
from inventory import build_inventory
from match import find_function_asm
from split import splat_yaml_path, split_dir, symbols_path

MATCH_LOG = CONFIG / "match-log.jsonl"
TRYCLOUDFLARE_RE = re.compile(r"https://[a-zA-Z0-9-]+\.trycloudflare\.com")


def load_function_detail(addr_hex):
    target_addr = int(addr_hex, 16)
    folder = split_dir("MAIN.BIN")
    lock_path = folder / ".split.lock"
    if lock_path.is_file():
        with lock_path.open("r", encoding="utf-8") as lock_fh:
            fcntl.flock(lock_fh.fileno(), fcntl.LOCK_SH)
            funcs = build_inventory(allow_split=False)["MAIN.BIN"]
            name, addr, asm_text = find_function_asm(folder, addr_hex)
    else:
        funcs = build_inventory(allow_split=False)["MAIN.BIN"]
        name, addr, asm_text = find_function_asm(folder, addr_hex)

    meta = next((f for f in funcs if f["address"] == target_addr), None)
    matched = bool(meta and meta["matched"])
    source_rel = meta.get("source") if matched else None
    c_code = None
    if source_rel:
        src_path = ROOT / source_rel
        if src_path.is_file():
            c_code = src_path.read_text(encoding="utf-8")
    if not matched:
        work = ROOT / "build" / "match" / (meta["name"] if meta else name)
        stamp = work / "matched.json"
        if stamp.is_file():
            snap = work / "matched.c"
            if not snap.is_file():
                try:
                    snap = ROOT / json.loads(stamp.read_text(encoding="utf-8")).get("source", "")
                except ValueError:
                    snap = None
            if snap and snap.is_file():
                matched = True
                source_rel = f"{snap.relative_to(ROOT)} (awaiting promote)"
                c_code = snap.read_text(encoding="utf-8")
    stalled_pct = None
    if not matched:
        folder = ROOT / "nonmatching" / (meta["name"] if meta else name)
        if (folder / "draft.c").is_file():
            c_code = (folder / "draft.c").read_text(encoding="utf-8")
            try:
                stalled_pct = json.loads((folder / "status.json").read_text(encoding="utf-8")).get("percent")
            except (OSError, ValueError):
                stalled_pct = None
            source_rel = f"nonmatching/{folder.name}/draft.c"
            notes = folder / "notes.md"
            if notes.is_file():
                c_code += "\n\n/* ---- notes.md ----\n" + notes.read_text(encoding="utf-8") + "\n*/\n"

    # Trim boilerplate header lines from extracted asm for clean display
    asm_lines = asm_text.splitlines()
    start_idx = next((i for i, ln in enumerate(asm_lines) if ln.startswith("glabel ")), 0)
    clean_asm = "\n".join(asm_lines[start_idx:])
    return {
        "name": meta["name"] if meta else name,
        "address": f"{addr:#010x}",
        "size": meta["size"] if meta else 0,
        "matched": matched,
        "source": source_rel,
        "asm": clean_asm,
        "c": c_code,
        "stalled": stalled_pct is not None or (source_rel or "").startswith("nonmatching/"),
        "stalled_pct": stalled_pct,
    }


def load_stalled():
    """Stalled drafts in nonmatching/<func>/: {func_name: percent or None}."""
    out = {}
    for folder in (ROOT / "nonmatching").glob("func_*"):
        if not (folder / "draft.c").is_file():
            continue
        pct = None
        try:
            pct = json.loads((folder / "status.json").read_text(encoding="utf-8")).get("percent")
        except (OSError, ValueError):
            pass
        out[folder.name] = pct
    return out


def load_match_log():
    if not MATCH_LOG.is_file():
        return []
    entries = []
    for line in MATCH_LOG.read_text(encoding="utf-8").splitlines():
        line = line.strip()
        if not line:
            continue
        try:
            entries.append(json.loads(line))
        except ValueError:
            pass
    return entries


def watch_fingerprint():
    parts = []
    for path in (MATCH_LOG, ROOT / "build" / "split" / "split-state.json"):
        if path.is_file():
            st = path.stat()
            parts.append(f"{path.name}:{st.st_mtime_ns}:{st.st_size}")
    for name, st in sorted(load_stamps(raw=True).items()):
        parts.append(f"{name}:{st}")
    return "|".join(parts)


def load_stamps(raw=False):
    """First-100% stamps written by tools/match.py: {func_name: ts} (or mtime when raw)."""
    out = {}
    for path in (ROOT / "build" / "match").glob("*/matched.json"):
        try:
            if raw:
                out[path.parent.name] = path.stat().st_mtime_ns
            else:
                out[path.parent.name] = json.loads(path.read_text(encoding="utf-8")).get("ts")
        except (OSError, ValueError):
            pass
    return out


class StateCache:
    def __init__(self):
        self._lock = threading.Lock()
        self._fp = None
        self._payload = None
        self._version = 0
        self._cond = threading.Condition(self._lock)

    def refresh(self, force=False):
        fp = watch_fingerprint()
        with self._lock:
            if not force and fp == self._fp and self._payload is not None:
                return False
        lock_path = ROOT / "build" / "split" / ".split.lock"
        if lock_path.is_file():
            with lock_path.open("r", encoding="utf-8") as lock_fh:
                fcntl.flock(lock_fh.fileno(), fcntl.LOCK_SH)
                raw_funcs = build_inventory(allow_split=False)["MAIN.BIN"]
        else:
            raw_funcs = build_inventory(allow_split=False)["MAIN.BIN"]
        by_addr = {}
        for fn in raw_funcs:
            prev = by_addr.get(fn["address"])
            if prev is None or (fn["matched"] and not prev["matched"]):
                by_addr[fn["address"]] = fn
        funcs = sorted(by_addr.values(), key=lambda f: f["address"])
        if len(funcs) < 400:
            return False
        log = load_match_log()
        log_by_addr = {e.get("address", "").lower(): e for e in log}
        handwritten_addrs = {e.get("address", "").lower() for e in log if e.get("event") == "asm"}
        stamps = load_stamps()
        stalled = load_stalled()
        for fn in funcs:
            if not fn["matched"] and f"{fn['address']:#010x}" not in handwritten_addrs and fn["name"] in stamps:
                fn["matched"] = True
        matched_funcs = sum(1 for fn in funcs if fn["matched"] or f"{fn['address']:#010x}" in handwritten_addrs)
        matched_bytes = sum(fn["size"] for fn in funcs if fn["matched"] or f"{fn['address']:#010x}" in handwritten_addrs)
        total_bytes = sum(fn["size"] for fn in funcs)
        compact_funcs = [
            {
                "name": fn["name"],
                "address": f"{fn['address']:#010x}",
                "size": fn["size"],
                "tier": fn["tier"],
                "matched": fn["matched"],
                "handwritten": (not fn["matched"]) and (f"{fn['address']:#010x}" in handwritten_addrs),
                "stalled": (not fn["matched"]) and fn["name"] in stalled,
                "stalled_pct": stalled.get(fn["name"]),
                "pending": False,
                "ts": log_by_addr.get(f"{fn['address']:#010x}", {}).get("ts") or stamps.get(fn["name"]),
            }
            for fn in funcs
        ]
        state = {
            "target": "MAIN.BIN",
            "title": "Tetris: The Grand Master (tgmj)",
            "matched_functions": matched_funcs,
            "total_functions": len(funcs),
            "matched_bytes": matched_bytes,
            "total_bytes": total_bytes,
            "percent_bytes": round(100.0 * matched_bytes / total_bytes, 3) if total_bytes else 0.0,
            "percent_functions": round(100.0 * matched_funcs / len(funcs), 3) if funcs else 0.0,
            "pending_functions": sum(1 for f in compact_funcs if f["pending"]),
            "pending_bytes": sum(f["size"] for f in compact_funcs if f["pending"]),
            "functions": compact_funcs,
            "log": sorted(
                log
                + [
                    {"ts": f["ts"], "event": "match", "name": f["name"], "address": f["address"], "size": f["size"], "tier": f["tier"]}
                    for f in compact_funcs
                    if f["matched"] and f["address"] not in log_by_addr and f["name"] in stamps
                ],
                key=lambda e: e.get("ts") or "",
            ),
            "updated_at": time.time(),
        }
        encoded = json.dumps(state, separators=(",", ":")).encode("utf-8")
        with self._cond:
            self._fp = fp
            self._payload = encoded
            self._version += 1
            self._cond.notify_all()
        return True

    def get(self):
        with self._lock:
            return self._version, self._payload

    def wait_for_update(self, last_version, timeout=15.0):
        with self._cond:
            if self._version == last_version:
                self._cond.wait(timeout=timeout)
            return self._version, self._payload


HTML_PAGE = """<!doctype html>
<html lang="en">
<head>
<meta charset="utf-8" />
<meta name="viewport" content="width=device-width,initial-scale=1" />
<meta name="darkreader-lock" />
<meta name="color-scheme" content="dark" />
<title>tgmj-decomp — Live Progress</title>
<style>
  :root {
    --bg: #0d1117;
    --panel: #161b22;
    --border: #30363d;
    --text: #e6edf3;
    --muted: #8b949e;
    --matched: #3fb950;
    --matched-hi: #56d364;
    --unmatched: #da3633;
    --accent: #58a6ff;
  }
  * { box-sizing: border-box; }
  body {
    margin: 0;
    background: var(--bg);
    color: var(--text);
    font: 14px/1.45 -apple-system, BlinkMacSystemFont, "Segoe UI", Roboto, sans-serif;
  }
  header {
    display: flex;
    flex-wrap: wrap;
    align-items: center;
    justify-content: space-between;
    gap: 12px;
    padding: 16px 20px;
    border-bottom: 1px solid var(--border);
    background: var(--panel);
  }
  .title { font-size: 18px; font-weight: 700; letter-spacing: -0.01em; }
  .sub { color: var(--muted); font-size: 12px; }
  .stats { display: flex; flex-wrap: wrap; gap: 18px; align-items: center; }
  .stat { text-align: right; }
  .stat .val { font-size: 18px; font-weight: 700; font-variant-numeric: tabular-nums; }
  .stat .lbl { font-size: 11px; color: var(--muted); text-transform: uppercase; letter-spacing: 0.04em; }
  .pill {
    display: inline-flex; align-items: center; gap: 6px;
    padding: 4px 10px; border-radius: 999px;
    font-size: 12px; background: #1c2430; border: 1px solid var(--border);
  }
  .dot { width: 8px; height: 8px; border-radius: 50%; background: var(--matched-hi); }
  .dot.off { background: #d29922; }
  .bar-wrap { height: 6px; background: #1d232c; width: 100%; }
  .bar-fill { height: 100%; background: linear-gradient(90deg, #2ea043, #56d364); width: 0%; transition: width 0.35s ease; }
  main {
    display: grid;
    grid-template-columns: minmax(0, 1fr) 320px;
    gap: 16px;
    padding: 16px 20px;
    max-width: 1600px;
    margin: 0 auto;
  }
  @media (max-width: 960px) { main { grid-template-columns: 1fr; } }
  .card {
    background: var(--panel);
    border: 1px solid var(--border);
    border-radius: 8px;
    overflow: hidden;
  }
  .card-head {
    display: flex; align-items: center; justify-content: space-between; gap: 8px;
    padding: 10px 14px;
    border-bottom: 1px solid var(--border);
    font-weight: 600; font-size: 13px;
  }
  .controls { display: flex; gap: 6px; align-items: center; }
  button, select {
    background: #21262d; color: var(--text);
    border: 1px solid var(--border); border-radius: 6px;
    padding: 4px 10px; font-size: 12px; cursor: pointer;
  }
  button:hover { border-color: var(--accent); }
  #map-wrap { position: relative; width: 100%; aspect-ratio: 1172 / 380; background: #0d1117; padding: 10px; }
  svg#treemap { width: 100%; height: 100%; display: block; border: 1px solid var(--border); }
  .cell { stroke: #0d1117; stroke-width: 0.6; cursor: pointer; }
  .cell:hover { stroke: #ffffff; stroke-width: 1.5; }
  .cell.sel { stroke: #ffffff; stroke-width: 1.4; }
  #hl-rect { fill: none; stroke: #ffffff; stroke-width: 2; vector-effect: non-scaling-stroke; pointer-events: none; }
  #treemap.has-sel .cell:not(.sel) { opacity: 0.35; }
  #treemap { user-select: none; -webkit-user-select: none; touch-action: none; }
  #sel-box { position: absolute; display: none; border: 1px solid #58a6ff; background: rgba(88,166,255,0.15); pointer-events: none; z-index: 5; }
  #sel-stats { padding: 10px 14px; font-size: 13px; color: var(--muted); border-top: 1px solid var(--border); min-height: 40px; }
  #sel-stats b { color: var(--text); }
  #sel-stats button { margin-left: 10px; background: none; border: 1px solid var(--border); color: var(--muted); border-radius: 6px; padding: 2px 8px; cursor: pointer; font-size: 12px; }
  .legend { display: inline-flex; gap: 12px; align-items: center; font-size: 12px; color: var(--muted); }
  .swatch { display: inline-block; width: 11px; height: 11px; border-radius: 2px; margin-right: 4px; vertical-align: -1px; }
  #tip {
    position: fixed; pointer-events: none; z-index: 99;
    background: rgba(14, 17, 22, 0.96);
    border: 1px solid var(--border); border-radius: 6px;
    padding: 8px 10px; font-size: 12px; display: none;
    box-shadow: 0 8px 24px rgba(0,0,0,0.45);
  }
  .feed { max-height: 560px; overflow-y: auto; }
  .feed-item {
    padding: 8px 14px; border-bottom: 1px solid var(--border);
    display: flex; flex-direction: column; gap: 2px; cursor: pointer;
  }
  .feed-item:hover { background: #1c222b; }
  .feed-item:last-child { border-bottom: none; }
  .cell { cursor: pointer; }
  .modal-bg {
    position: fixed; inset: 0; z-index: 200;
    background: rgba(5, 8, 13, 0.78);
    display: none; align-items: center; justify-content: center;
    padding: 20px;
  }
  .modal-bg.open { display: flex; }
  .modal {
    width: min(1280px, 96vw); height: min(760px, 84vh);
    background: var(--panel); border: 1px solid var(--border);
    border-radius: 10px; display: flex; flex-direction: column;
    overflow: hidden; box-shadow: 0 20px 60px rgba(0,0,0,0.6);
  }
  .modal-head {
    display: flex; align-items: center; justify-content: space-between; gap: 12px;
    padding: 12px 16px; border-bottom: 1px solid var(--border);
  }
  .modal-title { font-family: ui-monospace, SFMono-Regular, monospace; font-weight: 700; font-size: 14px; }
  .modal-body {
    display: grid; grid-template-columns: 1fr 1fr;
    gap: 1px; background: var(--border);
    overflow: hidden; flex: 1; min-height: 320px;
  }
  @media (max-width: 900px) { .modal-body { grid-template-columns: 1fr; } }
  .pane {
    background: #0d1117; display: flex; flex-direction: column;
    min-height: 0; overflow: hidden;
  }
  .pane-head {
    padding: 8px 12px; background: #161b22;
    border-bottom: 1px solid var(--border);
    font-size: 12px; font-weight: 600; color: var(--muted);
  }
  .pane pre {
    margin: 0; padding: 12px; overflow: auto; flex: 1;
    font: 12px/1.5 ui-monospace, SFMono-Regular, Menlo, Consolas, monospace;
    color: #e6edf3; white-space: pre;
  }
  .pane .empty { color: var(--muted); font-style: italic; }
  .feed-top { display: flex; justify-content: space-between; gap: 8px; font-weight: 600; font-family: ui-monospace, SFMono-Regular, monospace; font-size: 12px; }
  .feed-meta { color: var(--muted); font-size: 11px; display: flex; justify-content: space-between; }
  .tag { color: var(--matched-hi); }
</style>
</head>
<body>
<header>
  <div>
    <div class="title">Tetris: The Grand Master (<code>tgmj</code>) — Live Decomp Progress</div>
    <div class="sub">MAIN.BIN Arika game code (0x800100c4–0x8005446c)</div>
  </div>
  <div class="stats">
    <div class="stat"><div class="val" id="s-pct">—</div><div class="lbl">Bytes Matched</div></div>
    <div class="stat"><div class="val" id="s-bytes">—</div><div class="lbl">Code Size</div></div>
    <div class="stat"><div class="val" id="s-funcs">—</div><div class="lbl">Functions</div></div>
    <button id="sound-btn" title="Toggle match ping sound">Sound: On</button>
    <div class="pill"><span class="dot" id="live-dot"></span><span id="live-txt">Live</span></div>
  </div>
</header>
<div class="bar-wrap"><div class="bar-fill" id="bar"></div></div>

<main>
  <section class="card">
    <div class="card-head">
      <div class="controls">
        <span>Function Treemap (sized by bytes)</span>
        <span class="legend">
          <span><span class="swatch" style="background:#3fb950"></span>matched</span>
          <span><span class="swatch" style="background:#58a6ff"></span>hand-asm</span>
          <span><span class="swatch" style="background:#d29922"></span>stalled draft (click for best attempt)</span>
          <span><span class="swatch" style="background:#da3633"></span>asm</span>
        </span>
      </div>
      <div class="controls">
        <button id="replay-btn">Replay timelapse</button>
        <select id="speed-sel" title="Replay speed">
          <option value="250">1x</option>
          <option value="80" selected>3x</option>
          <option value="25">10x</option>
        </select>
      </div>
    </div>
    <div id="map-wrap"><svg id="treemap" viewBox="0 0 1172 380" preserveAspectRatio="none"></svg><div id="sel-box"></div></div>
    <div id="sel-stats">Drag across the map to select functions and see stats for the selection. Click anywhere to deselect.</div>
  </section>

  <aside class="card">
    <div class="card-head">
      <span>Recent Matches</span>
      <span class="sub" id="log-count">0</span>
    </div>
    <div class="feed" id="feed"></div>
  </aside>
</main>
<div id="tip"></div>
<div class="modal-bg" id="modal-bg">
  <div class="modal" role="dialog" aria-modal="true">
    <div class="modal-head">
      <div>
        <span class="modal-title" id="m-title"></span>
        <span class="sub" id="m-meta" style="margin-left:10px"></span>
      </div>
      <button id="m-close">Close (Esc)</button>
    </div>
    <div class="modal-body">
      <div class="pane">
        <div class="pane-head">MIPS Assembly</div>
        <pre id="m-asm"></pre>
      </div>
      <div class="pane">
        <div class="pane-head" id="m-c-head">Matched C</div>
        <pre id="m-c"></pre>
      </div>
    </div>
  </div>
</div>

<script>
const W = 1172, H = 380;
let state = null;
let prevMatched = new Set();
let replayTimer = null;
let cellMap = new Map();
let layoutCount = 0;
let soundOn = true;
let audioCtx = null;

function ensureAudio() {
  if (!audioCtx) {
    const Ctx = window.AudioContext || window.webkitAudioContext;
    if (Ctx) audioCtx = new Ctx();
  }
  if (audioCtx && audioCtx.state === "suspended") {
    return audioCtx.resume().catch(() => {});
  }
  return Promise.resolve();
}

async function playMatchPing() {
  if (!soundOn) return;
  await ensureAudio();
  if (!audioCtx || audioCtx.state !== "running") return;
  const now = audioCtx.currentTime;
  const osc = audioCtx.createOscillator();
  const gain = audioCtx.createGain();
  osc.type = "sine";
  osc.frequency.setValueAtTime(784, now);
  osc.frequency.exponentialRampToValueAtTime(1046.5, now + 0.08);
  gain.gain.setValueAtTime(0.0001, now);
  gain.gain.linearRampToValueAtTime(0.06, now + 0.012);
  gain.gain.exponentialRampToValueAtTime(0.0001, now + 0.22);
  osc.connect(gain);
  gain.connect(audioCtx.destination);
  osc.start(now);
  osc.stop(now + 0.23);
}

for (const ev of ["pointerdown", "click", "keydown"]) {
  window.addEventListener(ev, () => { ensureAudio(); }, { passive: true });
}
document.getElementById("sound-btn").addEventListener("click", () => {
  ensureAudio();
  soundOn = !soundOn;
  document.getElementById("sound-btn").textContent = soundOn ? "Sound: On" : "Sound: Off";
  if (soundOn) playMatchPing();
});

function squarify(items, x, y, w, h) {
  const out = [];
  const sorted = [...items].filter(it => it.size > 0).sort((a, b) => b.size - a.size);
  const total = sorted.reduce((a, b) => a + b.size, 0);
  if (!total || !sorted.length) return out;
  const scaled = sorted.map(it => ({ ...it, area: (it.size / total) * w * h }));

  function worst(row, side) {
    if (!row.length || side <= 0) return Infinity;
    let sum = 0, mx = 0, mn = Infinity;
    for (const r of row) { sum += r.area; if (r.area > mx) mx = r.area; if (r.area < mn) mn = r.area; }
    const s2 = side * side;
    return Math.max((s2 * mx) / (sum * sum), (sum * sum) / (s2 * mn));
  }

  let rx = x, ry = y, rw = w, rh = h;
  let i = 0;
  while (i < scaled.length) {
    const horiz = rw >= rh;
    const side = horiz ? rh : rw;
    const row = [scaled[i++]];
    while (i < scaled.length) {
      const next = scaled[i];
      if (worst(row.concat(next), side) <= worst(row, side)) {
        row.push(next);
        i++;
      } else {
        break;
      }
    }
    const rowArea = row.reduce((a, b) => a + b.area, 0);
    const thick = side > 0 ? rowArea / side : 0;
    let cursor = horiz ? ry : rx;
    for (const r of row) {
      const len = thick > 0 ? r.area / thick : 0;
      if (horiz) {
        out.push({ ...r, x: rx, y: cursor, w: thick, h: len });
      } else {
        out.push({ ...r, x: cursor, y: ry, w: len, h: thick });
      }
      cursor += len;
    }
    if (horiz) { rx += thick; rw -= thick; } else { ry += thick; rh -= thick; }
  }
  return out;
}

function buildCells(data) {
  const svg = document.getElementById("treemap");
  const rects = squarify(data.functions, 0, 0, W, H);
  const frag = document.createDocumentFragment();
  cellMap.clear();
  for (const r of rects) {
    const el = document.createElementNS("http://www.w3.org/2000/svg", "rect");
    el.setAttribute("x", r.x.toFixed(2));
    el.setAttribute("y", r.y.toFixed(2));
    el.setAttribute("width", Math.max(0.5, r.w).toFixed(2));
    el.setAttribute("height", Math.max(0.5, r.h).toFixed(2));
    el.setAttribute("class", "cell");
    el.setAttribute("fill", "#da3633");
    el.dataset.name = r.name;
    el.dataset.addr = r.address;
    el.dataset.size = r.size;
    el.dataset.tier = r.tier;
    cellMap.set(r.address, el);
    frag.appendChild(el);
  }
  svg.replaceChildren(frag);
  layoutCount = data.functions.length;
}

function render(data, overrideMatched = null) {
  if (cellMap.size === 0 || layoutCount !== data.functions.length) {
    buildCells(data);
  }
  const newlyMatched = new Set();

  let mFuncs = 0, mBytes = 0;
  for (const fn of data.functions) {
    const shownNow = overrideMatched ? overrideMatched.has(fn.address) : true;
    const isHandwritten = shownNow && !fn.matched && !!fn.handwritten;
    const isMatched = shownNow && !isHandwritten && (overrideMatched ? true : fn.matched);
    const isPending = !isMatched && !isHandwritten && !overrideMatched && !!fn.pending;
    const isStalled = !isMatched && !isHandwritten && !overrideMatched && !!fn.stalled;
    if (isMatched || isHandwritten) {
      mFuncs++;
      mBytes += fn.size;
    }
    if (isMatched || isHandwritten || isPending) {
      if (!overrideMatched && prevMatched.size > 0 && !prevMatched.has(fn.address)) {
        newlyMatched.add(fn.address);
      }
    }
    const el = cellMap.get(fn.address);
    if (!el) continue;
    el.setAttribute("fill", isMatched ? "#3fb950" : (isHandwritten ? "#58a6ff" : (isStalled ? "#d29922" : "#da3633")));
    el.dataset.stalled = isStalled ? "1" : "0";
    el.dataset.stalledPct = fn.stalled_pct == null ? "" : String(fn.stalled_pct);
    el.dataset.pending = isPending ? "1" : "0";
    el.dataset.name = fn.name;
    el.dataset.tier = fn.tier;
    el.dataset.matched = isMatched ? "1" : "0";
    el.dataset.handwritten = isHandwritten ? "1" : "0";
    el.dataset.ts = fn.ts || "";
    if (newlyMatched.has(fn.address) && el.animate) {
      const baseCol = isHandwritten ? "#58a6ff" : "#3fb950";
      const hiCol = isHandwritten ? "#dbeaff" : "#d8ffe0";
      el.animate(
        [
          { fill: baseCol, stroke: "#0d1117", strokeWidth: "0.6" },
          { fill: hiCol, stroke: "#ffffff", strokeWidth: "1.8", offset: 0.4 },
          { fill: baseCol, stroke: "#0d1117", strokeWidth: "0.6" },
        ],
        { duration: 1200, iterations: 3, easing: "ease-in-out" }
      );
    }
  }

  try { if (selected.size > 0) updateSelStats(); } catch (err) {}

  if (!overrideMatched) {
    if (newlyMatched.size > 0) playMatchPing();
    prevMatched = new Set(data.functions.filter(f => f.matched || f.handwritten || f.pending).map(f => f.address));
    const pc = document.getElementById("pendingCount");
    if (pc) pc.textContent = data.pending_functions ? ` (${data.pending_functions} · ${data.pending_bytes.toLocaleString()} B)` : "";
  }

  const pct = data.total_bytes ? (100 * mBytes / data.total_bytes) : 0;
  document.getElementById("s-pct").textContent = pct.toFixed(2) + "%";
  document.getElementById("s-bytes").textContent = `${mBytes.toLocaleString()} / ${data.total_bytes.toLocaleString()} B`;
  document.getElementById("s-funcs").textContent = `${mFuncs} / ${data.total_functions}`;
  document.getElementById("bar").style.width = pct.toFixed(3) + "%";

  const feed = document.getElementById("feed");
  const log = [...(data.log || [])].reverse();
  document.getElementById("log-count").textContent = `${log.length} logged`;
  feed.replaceChildren(...log.map(item => {
    const row = document.createElement("div");
    row.className = "feed-item";
    row.dataset.addr = item.address;
    const t = item.ts ? new Date(item.ts).toLocaleString() : "";
    const isAsm = item.event === "asm";
    const nameCls = isAsm ? 'style="color:#58a6ff"' : 'class="tag"';
    const badge = isAsm ? "hand-asm" : (item.tier || "");
    row.innerHTML = `<div class="feed-top"><span ${nameCls}>${item.name}</span><span>${item.size} B</span></div>`
      + `<div class="feed-meta"><span>${item.address} · ${badge}</span><span>${t}</span></div>`;
    return row;
  }));
}

const modalBg = document.getElementById("modal-bg");
function closeModal() { modalBg.classList.remove("open"); }
document.getElementById("m-close").addEventListener("click", closeModal);
modalBg.addEventListener("click", e => { if (e.target === modalBg) closeModal(); });
window.addEventListener("keydown", e => { if (e.key === "Escape") closeModal(); });

async function openFunction(addr) {
  if (!addr) return;
  const fn = state && state.functions ? state.functions.find(f => f.address === addr) : null;
  document.getElementById("m-title").textContent = fn ? fn.name : addr;
  document.getElementById("m-meta").innerHTML = fn
    ? `${fn.address} · ${fn.size} B · ` + (fn.matched ? '<span class="tag">MATCHED</span>' : "unmatched")
    : "Loading…";
  document.getElementById("m-asm").textContent = "";
  document.getElementById("m-c-head").textContent = "Matched C";
  document.getElementById("m-c").textContent = "";
  modalBg.classList.add("open");
  try {
    const res = await fetch(`/api/func?addr=${encodeURIComponent(addr)}`, { cache: "no-store" });
    if (!res.ok) throw new Error(`HTTP ${res.status}`);
    const info = await res.json();
    document.getElementById("m-title").textContent = info.name;
    document.getElementById("m-meta").innerHTML = `${info.address} · ${info.size} B · `
      + (info.matched ? '<span class="tag">MATCHED</span>'
        : (info.stalled ? `<span style="color:#d29922">STALLED DRAFT${info.stalled_pct != null ? " · best " + info.stalled_pct + "%" : ""}</span>` : 'unmatched'));
    document.getElementById("m-asm").textContent = info.asm || "(assembly unavailable)";
    const cHead = document.getElementById("m-c-head");
    const cPre = document.getElementById("m-c");
    if (info.stalled && info.c) {
      cHead.textContent = `Best attempt so far${info.stalled_pct != null ? " (" + info.stalled_pct + "%)" : ""}: ${info.source}`;
      cPre.classList.remove("empty");
      cPre.textContent = info.c;
    } else if (info.matched && info.c) {
      cHead.textContent = info.source || "Matched C";
      cPre.classList.remove("empty");
      cPre.textContent = info.c;
    } else {
      cHead.textContent = "Matched C";
      cPre.classList.add("empty");
      cPre.textContent = "Not matched yet.";
    }
  } catch (err) {
    document.getElementById("m-asm").textContent = `Failed to load: ${err}`;
  }
}

const selected = new Set();
let dragState = null;
let suppressClick = false;
const selBox = document.getElementById("sel-box");
const selStats = document.getElementById("sel-stats");
const SEL_HINT = "Drag across the map to select functions and see stats for the selection. Click anywhere to deselect.";

function updateSelStats() {
  const svg = document.getElementById("treemap");
  svg.classList.toggle("has-sel", selected.size > 0);
  for (const [addr, el] of cellMap) el.classList.toggle("sel", selected.has(addr));
  if (selected.size === 0) { selStats.textContent = SEL_HINT; return; }
  let n = 0, bytes = 0, mN = 0, mB = 0, hN = 0, hB = 0, pN = 0, pB = 0;
  for (const addr of selected) {
    const el = cellMap.get(addr);
    if (!el) continue;
    const size = Number(el.dataset.size) || 0;
    n++; bytes += size;
    if (el.dataset.matched === "1") { mN++; mB += size; }
    else if (el.dataset.handwritten === "1") { hN++; hB += size; }
    else if (el.dataset.stalled === "1") { pN++; pB += size; }
  }
  const doneN = mN + hN, doneB = mB + hB;
  const pct = (a, b) => b ? (100 * a / b).toFixed(1) + "%" : "0%";
  const fmt = x => x.toLocaleString();
  let html = `Selection: <b>${fmt(n)}</b> functions · <b>${fmt(bytes)}</b> B`
    + ` &nbsp;|&nbsp; matched <b>${fmt(doneN)}</b> / ${fmt(n)} functions (${pct(doneN, n)})`
    + ` · <b>${fmt(doneB)}</b> / ${fmt(bytes)} B (${pct(doneB, bytes)})`
    + ` &nbsp;|&nbsp; remaining <b>${fmt(n - doneN)}</b> functions · <b>${fmt(bytes - doneB)}</b> B`;
  if (hN) html += ` &nbsp;|&nbsp; of matched, hand-asm ${fmt(hN)} · ${fmt(hB)} B`;
  if (pN) html += ` &nbsp;|&nbsp; stalled drafts ${fmt(pN)} · ${fmt(pB)} B`;
  html += `<button id="sel-clear">Clear</button>`;
  selStats.innerHTML = html;
}
selStats.addEventListener("click", e => {
  if (e.target && e.target.id === "sel-clear") { selected.clear(); updateSelStats(); }
});
document.addEventListener("click", e => {
  if (suppressClick || selected.size === 0) return;
  if (e.target.closest && (e.target.closest("#sel-stats") || e.target.closest("#modal-bg"))) return;
  selected.clear();
  updateSelStats();
});

(function setupDragSelect() {
  const svg = document.getElementById("treemap");
  const wrap = document.getElementById("map-wrap");
  svg.addEventListener("pointerdown", e => {
    if (e.button !== 0) return;
    dragState = { x0: e.clientX, y0: e.clientY, active: false, add: e.shiftKey };
  });
  window.addEventListener("pointermove", e => {
    if (!dragState) return;
    const dx = e.clientX - dragState.x0, dy = e.clientY - dragState.y0;
    if (!dragState.active && Math.hypot(dx, dy) < 5) return;
    dragState.active = true;
    tip.style.display = "none";
    const wr = wrap.getBoundingClientRect();
    const x = Math.min(e.clientX, dragState.x0), y = Math.min(e.clientY, dragState.y0);
    selBox.style.display = "block";
    selBox.style.left = (x - wr.left) + "px";
    selBox.style.top = (y - wr.top) + "px";
    selBox.style.width = Math.abs(dx) + "px";
    selBox.style.height = Math.abs(dy) + "px";
  });
  window.addEventListener("pointerup", e => {
    if (!dragState) return;
    const st = dragState;
    dragState = null;
    selBox.style.display = "none";
    if (!st.active) return;
    suppressClick = true;
    setTimeout(() => { suppressClick = false; }, 0);
    const l = Math.min(e.clientX, st.x0), r = Math.max(e.clientX, st.x0);
    const t = Math.min(e.clientY, st.y0), b = Math.max(e.clientY, st.y0);
    if (!st.add) selected.clear();
    for (const [addr, el] of cellMap) {
      const c = el.getBoundingClientRect();
      if (c.right > l && c.left < r && c.bottom > t && c.top < b) selected.add(addr);
    }
    updateSelStats();
  });
  window.addEventListener("keydown", e => {
    if (e.key === "Escape" && selected.size > 0 && !modalBg.classList.contains("open")) { selected.clear(); updateSelStats(); }
  });
})();

document.getElementById("treemap").addEventListener("click", e => {
  if (suppressClick) return;
  if (selected.size > 0) return;
  const el = e.target;
  if (el.classList && el.classList.contains("cell")) openFunction(el.dataset.addr);
});
document.getElementById("feed").addEventListener("click", e => {
  const row = e.target.closest(".feed-item");
  if (row && row.dataset.addr) openFunction(row.dataset.addr);
});

function highlightCell(addr) {
  const map = document.getElementById("treemap");
  const old = document.getElementById("hl-rect");
  if (old) old.remove();
  if (!addr) return;
  const want = addr.toLowerCase();
  const cell = [...map.querySelectorAll(".cell")].find(c => (c.dataset.addr || "").toLowerCase() === want);
  if (!cell) return;
  const box = document.createElementNS("http://www.w3.org/2000/svg", "rect");
  box.id = "hl-rect";
  for (const k of ["x", "y", "width", "height"]) box.setAttribute(k, cell.getAttribute(k));
  map.appendChild(box);
}
document.getElementById("feed").addEventListener("mouseover", e => {
  const row = e.target.closest(".feed-item");
  highlightCell(row ? row.dataset.addr : null);
});
document.getElementById("feed").addEventListener("mouseleave", () => highlightCell(null));

const tip = document.getElementById("tip");
document.getElementById("treemap").addEventListener("mousemove", e => {
  const el = e.target;
  if (!el.classList || !el.classList.contains("cell")) { tip.style.display = "none"; return; }
  const status = el.dataset.matched === "1"
    ? '<span class="tag">MATCHED</span>'
    : (el.dataset.handwritten === "1" ? '<span style="color:#58a6ff">HAND-WRITTEN ASM</span>'
      : (el.dataset.stalled === "1" ? `<span style="color:#d29922">STALLED DRAFT${el.dataset.stalledPct ? " · best " + el.dataset.stalledPct + "%" : ""}</span>` : "unmatched"));
  const tsLine = el.dataset.ts ? `<br/><span class="sub">${new Date(el.dataset.ts).toLocaleString()}</span>` : "";
  tip.innerHTML = `<b>${el.dataset.name}</b> (${status})<br/>${el.dataset.addr} · ${el.dataset.size} B · ${el.dataset.tier}${tsLine}`;
  tip.style.left = Math.min(window.innerWidth - 240, e.clientX + 14) + "px";
  tip.style.top = Math.min(window.innerHeight - 90, e.clientY + 14) + "px";
  tip.style.display = "block";
});
document.getElementById("treemap").addEventListener("mouseleave", () => { tip.style.display = "none"; });

document.getElementById("replay-btn").addEventListener("click", () => {
  if (!state) return;
  if (replayTimer) {
    clearInterval(replayTimer);
    replayTimer = null;
    document.getElementById("replay-btn").textContent = "Replay timelapse";
    render(state);
    return;
  }
  const log = (state.log || []).filter(e => e.address);
  if (!log.length) return;
  const shown = new Set();
  let idx = 0;
  document.getElementById("replay-btn").textContent = "Stop replay";
  render(state, shown);
  const stepMs = Number(document.getElementById("speed-sel").value) || 80;
  replayTimer = setInterval(() => {
    if (idx >= log.length) {
      clearInterval(replayTimer);
      replayTimer = null;
      document.getElementById("replay-btn").textContent = "Replay timelapse";
      return;
    }
    shown.add(log[idx].address.toLowerCase());
    idx++;
    render(state, shown);
  }, stepMs);
});

let pollTimer = null;
async function pollState() {
  try {
    const res = await fetch("/api/state", { cache: "no-store" });
    if (!res.ok) return;
    const next = await res.json();
    const dot = document.getElementById("live-dot");
    const txt = document.getElementById("live-txt");
    dot.className = "dot";
    txt.textContent = "Live";
    if (!state || next.updated_at !== state.updated_at) {
      state = next;
      if (!replayTimer) render(state);
    }
  } catch (_) {}
}

function connectSSE() {
  const dot = document.getElementById("live-dot");
  const txt = document.getElementById("live-txt");
  const es = new EventSource("/events");
  es.onopen = () => { dot.className = "dot"; txt.textContent = "Live"; };
  es.onmessage = ev => {
    state = JSON.parse(ev.data);
    if (!replayTimer) render(state);
  };
  es.onerror = () => {
    dot.className = "dot off";
    txt.textContent = "Polling";
  };
  if (!pollTimer) pollTimer = setInterval(pollState, 3000);
}

pollState().then(connectSSE);
</script>
</body>
</html>
"""


def make_handler(cache):
    class Handler(BaseHTTPRequestHandler):
        def log_message(self, fmt, *args):
            return

        def do_GET(self):
            parsed = urlparse(self.path)
            path = parsed.path
            if path in ("/", "/index.html"):
                body = HTML_PAGE.encode("utf-8")
                self.send_response(200)
                self.send_header("Content-Type", "text/html; charset=utf-8")
                self.send_header("Content-Length", str(len(body)))
                self.end_headers()
                self.wfile.write(body)
            elif path == "/api/state":
                _, payload = cache.get()
                self.send_response(200)
                self.send_header("Content-Type", "application/json")
                self.send_header("Cache-Control", "no-store")
                self.send_header("Content-Length", str(len(payload)))
                self.end_headers()
                self.wfile.write(payload)
            elif path == "/api/func":
                qs = parse_qs(parsed.query)
                addr_q = (qs.get("addr") or [""])[0].strip()
                if not re.fullmatch(r"0x[0-9a-fA-F]{8}", addr_q):
                    self.send_error(400)
                    return
                try:
                    info = load_function_detail(addr_q)
                    body = json.dumps(info).encode("utf-8")
                    self.send_response(200)
                    self.send_header("Content-Type", "application/json")
                    self.send_header("Cache-Control", "no-store")
                    self.send_header("Content-Length", str(len(body)))
                    self.end_headers()
                    self.wfile.write(body)
                except ValueError:
                    self.send_error(404)
            elif path == "/events":
                self.send_response(200)
                self.send_header("Content-Type", "text/event-stream")
                self.send_header("Cache-Control", "no-cache")
                self.send_header("X-Accel-Buffering", "no")
                self.send_header("Connection", "keep-alive")
                self.end_headers()
                last_ver, payload = cache.get()
                try:
                    self.wfile.write(b"data: " + payload + b"\n\n")
                    self.wfile.flush()
                    while True:
                        ver, payload = cache.wait_for_update(last_ver, timeout=15.0)
                        if ver != last_ver:
                            last_ver = ver
                            self.wfile.write(b"data: " + payload + b"\n\n")
                        else:
                            self.wfile.write(b": keepalive\n\n")
                        self.wfile.flush()
                except (BrokenPipeError, ConnectionResetError, OSError):
                    return
            else:
                self.send_error(404)

    return Handler


def start_watcher(cache, interval=1.5):
    def loop():
        while True:
            time.sleep(interval)
            try:
                cache.refresh()
            except Exception:
                pass

    t = threading.Thread(target=loop, daemon=True)
    t.start()
    return t


def start_cloudflared(port, tunnel_name=None):
    exe = shutil.which("cloudflared")
    if not exe:
        raise ValueError("cloudflared not found on PATH (install with: brew install cloudflared)")
    cmd = (
        [exe, "tunnel", "run", tunnel_name]
        if tunnel_name
        else [exe, "tunnel", "--no-autoupdate", "--url", f"http://127.0.0.1:{port}"]
    )
    proc = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, bufsize=1)

    def pump():
        announced = False
        for line in proc.stdout:
            if not announced:
                m = TRYCLOUDFLARE_RE.search(line)
                if m:
                    print(f"Public URL: {m.group(0)}", flush=True)
                    announced = True

    threading.Thread(target=pump, daemon=True).start()
    return proc


def main():
    parser = argparse.ArgumentParser(description="Serve live decompilation progress treemap (with optional Cloudflare Tunnel).")
    parser.add_argument("--host", default="127.0.0.1")
    parser.add_argument("--port", type=int, default=8765)
    parser.add_argument("--tunnel", action="store_true", help="Expose via cloudflared quick tunnel (trycloudflare.com)")
    parser.add_argument("--tunnel-name", help="Run a named cloudflared tunnel instead of a quick tunnel")
    args = parser.parse_args()

    cache = StateCache()
    cache.refresh(force=True)
    start_watcher(cache)

    server = ThreadingHTTPServer((args.host, args.port), make_handler(cache))
    print(f"Local URL:  http://{args.host}:{args.port}", flush=True)

    tunnel_proc = None
    if args.tunnel or args.tunnel_name:
        tunnel_proc = start_cloudflared(args.port, args.tunnel_name)

    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    finally:
        server.server_close()
        if tunnel_proc is not None:
            tunnel_proc.terminate()
            try:
                tunnel_proc.wait(timeout=3)
            except subprocess.TimeoutExpired:
                tunnel_proc.kill()


if __name__ == "__main__":
    main()
