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

from common import CONFIG, ROOT
from inventory import build_inventory
from split import splat_yaml_path, symbols_path

MATCH_LOG = CONFIG / "match-log.jsonl"
TRYCLOUDFLARE_RE = re.compile(r"https://[a-zA-Z0-9-]+\.trycloudflare\.com")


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
    for path in (splat_yaml_path("MAIN.BIN"), symbols_path("MAIN.BIN"), MATCH_LOG, ROOT / "build" / "split" / "split-state.json"):
        if path.is_file():
            st = path.stat()
            parts.append(f"{path.name}:{st.st_mtime_ns}:{st.st_size}")
    return "|".join(parts)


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
                funcs = build_inventory(allow_split=False)["MAIN.BIN"]
        else:
            funcs = build_inventory(allow_split=False)["MAIN.BIN"]
        if len(funcs) < 400:
            return False
        log = load_match_log()
        log_by_addr = {e.get("address", "").lower(): e for e in log}
        matched_funcs = sum(1 for fn in funcs if fn["matched"])
        matched_bytes = sum(fn["size"] for fn in funcs if fn["matched"])
        total_bytes = sum(fn["size"] for fn in funcs)
        compact_funcs = [
            {
                "name": fn["name"],
                "address": f"{fn['address']:#010x}",
                "size": fn["size"],
                "tier": fn["tier"],
                "matched": fn["matched"],
                "ts": log_by_addr.get(f"{fn['address']:#010x}", {}).get("ts"),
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
            "functions": compact_funcs,
            "log": log,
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
  .cell { stroke: #0d1117; stroke-width: 0.6; transition: fill 0.25s ease; }
  .cell:hover { stroke: #ffffff; stroke-width: 1.5; }
  .cell.flash { animation: flash 1.2s ease-in-out 3; }
  @keyframes flash {
    0%, 100% { fill: var(--matched); stroke: #0d1117; stroke-width: 0.6; }
    40% { fill: #d2ffdc; stroke: #ffffff; stroke-width: 1.8; }
  }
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
    display: flex; flex-direction: column; gap: 2px;
  }
  .feed-item:last-child { border-bottom: none; }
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
    <div id="map-wrap"><svg id="treemap" viewBox="0 0 1172 380" preserveAspectRatio="none"></svg></div>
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
    audioCtx.resume().catch(() => {});
  }
}

function playMatchPing() {
  if (!soundOn) return;
  ensureAudio();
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

window.addEventListener("pointerdown", ensureAudio, { once: true });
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
    const isMatched = overrideMatched ? overrideMatched.has(fn.address) : fn.matched;
    if (isMatched) {
      mFuncs++;
      mBytes += fn.size;
      if (!overrideMatched && prevMatched.size > 0 && !prevMatched.has(fn.address)) {
        newlyMatched.add(fn.address);
      }
    }
    const el = cellMap.get(fn.address);
    if (!el) continue;
    el.setAttribute("fill", isMatched ? "#3fb950" : "#da3633");
    el.dataset.name = fn.name;
    el.dataset.tier = fn.tier;
    el.dataset.matched = isMatched ? "1" : "0";
    el.dataset.ts = fn.ts || "";
    if (newlyMatched.has(fn.address)) {
      el.classList.remove("flash");
      void el.getBoundingClientRect();
      el.classList.add("flash");
      setTimeout(() => el.classList.remove("flash"), 3700);
    }
  }

  if (!overrideMatched) {
    if (newlyMatched.size > 0) playMatchPing();
    prevMatched = new Set(data.functions.filter(f => f.matched).map(f => f.address));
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
    const t = item.ts ? new Date(item.ts).toLocaleString() : "";
    row.innerHTML = `<div class="feed-top"><span class="tag">${item.name}</span><span>${item.size} B</span></div>`
      + `<div class="feed-meta"><span>${item.address} · ${item.tier || ""}</span><span>${t}</span></div>`;
    return row;
  }));
}

const tip = document.getElementById("tip");
document.getElementById("treemap").addEventListener("mousemove", e => {
  const el = e.target;
  if (!el.classList || !el.classList.contains("cell")) { tip.style.display = "none"; return; }
  const status = el.dataset.matched === "1" ? '<span class="tag">MATCHED</span>' : "unmatched";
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
  const log = state.log || [];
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
            path = self.path.split("?", 1)[0]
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
