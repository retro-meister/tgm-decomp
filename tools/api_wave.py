"""Run matching workers on the Claude Messages API (key + optional headers from .env).

Each worker gets one function and a small tool set (read files, grep, write/edit its own
build/match/<func>/ files, run match/regtrace/schedtrace/variants). Hard per-function dollar
cap computed from token usage; the pool stops launching when spent + reserved + next cap would
exceed --total. Ledger: build/api_wave/ledger.jsonl (re-runs skip recorded functions).

usage: uv run --with anthropic tools/api_wave.py [--total 100] [--jobs 3] [--model claude-opus-5-5]
                                                 [--funcs f1,f2] [--stalled] [--dry-run]
"""
import argparse
import json
import os
import re
import shlex
import subprocess
import threading
import time
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "build" / "api_wave"
SKIP = {"func_80051890"}
PRICE = {"claude-opus-5-5": (4.0, 20.0, 5.0, 0.20), "claude-sonnet-5-5": (2.0, 10.0, 2.5, 0.10)}
ALLOWED_CMDS = ("uv run tools/match.py", "uv run tools/regtrace.py", "uv run tools/schedtrace.py",
                "uv run tools/variants.py")
MAX_OUT = 14000

TASK = """You are a matching-decompilation worker for {func} (address 0x{addr:08X}, {size} bytes) in the tgmj-decomp repo
(Tetris The Grand Master PS1, MAIN.BIN, GCC 2.7.2-cdk -O2 + maspsx). If the repo has project rules (AGENTS.md), they are in the system prompt.

Goal: C in build/match/{func}/draft.c that compiles byte-identical to the target, checked with
`uv run tools/match.py 0x{addr:08X} --c build/match/{func}/draft.c` (add --sbs for a side-by-side diff).

Constraints:
- You can only write files in build/match/{func}/. You can read any repo file (src/**/*.c holds matched siblings with
  the project's style, types and extern declarations; include/game.h holds the shared types).
- No asm, no #pragma, no volatile hacks, no comments in the C. Plausible idiomatic C; #include "game.h".
- {start}
- You have a limited budget (about ${cap:.2f}). Work efficiently: keep tool calls focused, don't re-read big files.
- Save improvements to draft.c as you go. If you reach 100.0%, say MATCHED and stop.
- Before stopping, write build/match/{func}/notes.md (best %, exact remaining blocker, what you tried and ruled out).
  End your final reply with a line: RESULT {func} <best percent>
"""

TOOLS = [
    {"name": "read_file", "description": "Read a text file from the repo (path relative to repo root). Optional 1-based start line and line count.",
     "input_schema": {"type": "object", "properties": {"path": {"type": "string"}, "start": {"type": "integer"}, "count": {"type": "integer"}},
                      "required": ["path"], "additionalProperties": False}},
    {"name": "grep", "description": "Search the repo with a regex (grep -rnE). Optional path (file or dir relative to repo root, default src/ include/).",
     "input_schema": {"type": "object", "properties": {"pattern": {"type": "string"}, "path": {"type": "string"}},
                      "required": ["pattern"], "additionalProperties": False}},
    {"name": "write_file", "description": "Write a whole file in build/match/<func>/ (give just the file name, e.g. draft.c or notes.md).",
     "input_schema": {"type": "object", "properties": {"name": {"type": "string"}, "content": {"type": "string"}},
                      "required": ["name", "content"], "additionalProperties": False}},
    {"name": "edit_file", "description": "Replace an exact, unique snippet in a file in build/match/<func>/.",
     "input_schema": {"type": "object", "properties": {"name": {"type": "string"}, "old": {"type": "string"}, "new": {"type": "string"}},
                      "required": ["name", "old", "new"], "additionalProperties": False}},
    {"name": "run", "description": "Run a matching tool. Allowed prefixes: " + ", ".join(ALLOWED_CMDS) + ". No shell pipes/redirects.",
     "input_schema": {"type": "object", "properties": {"cmd": {"type": "string"}}, "required": ["cmd"], "additionalProperties": False}},
]


def load_env():
    env = dict(os.environ)
    for line in (ROOT / ".env").read_text().splitlines():
        line = line.strip()
        if line and not line.startswith("#") and "=" in line:
            k, v = line.split("=", 1)
            env[k.strip()] = v.strip().strip('"').strip("'")
    return env


def inventory():
    subprocess.run(["uv", "run", "tools/inventory.py"], cwd=ROOT, capture_output=True, check=True)
    t = json.loads((ROOT / "build/inventory.json").read_text())["targets"]
    fs = t["MAIN.BIN"] if isinstance(t, dict) else t
    if isinstance(fs, dict):
        fs = fs.get("functions", fs)
    logged_asm = set()
    for line in (ROOT / "config/match-log.jsonl").read_text().splitlines():
        if line.strip():
            e = json.loads(line)
            if e.get("event") == "asm":
                logged_asm.add(e["name"])
    return [f for f in fs if not f["matched"] and f["tier"] != "asm" and f["name"] not in SKIP and f["name"] not in logged_asm]


def cap_for(size):
    if size < 200:
        return 1.0
    return max(2.0, min(12.0, size / 250.0))


def clip(s):
    return s if len(s) <= MAX_OUT else s[:MAX_OUT // 2] + f"\n... [{len(s) - MAX_OUT} chars cut] ...\n" + s[-MAX_OUT // 2:]


class Worker:
    def __init__(self, f, cap, model, client, log):
        self.f, self.cap, self.model, self.client, self.log = f, cap, model, client, log
        self.name = f["name"]
        self.dir = ROOT / "build/match" / self.name
        self.cost = 0.0

    def own(self, name):
        p = (self.dir / name).resolve()
        if p.parent != self.dir.resolve():
            raise ValueError("can only write directly inside build/match/%s/" % self.name)
        return p

    def tool(self, name, a):
        try:
            if name == "read_file":
                p = (ROOT / a["path"]).resolve()
                if ROOT.resolve() not in p.parents or ".env" in p.name or ".git" in p.parts:
                    return "not allowed"
                lines = p.read_text(errors="replace").split("\n")
                s = max(1, a.get("start", 1))
                n = a.get("count", 600)
                return clip("\n".join(f"{i}\t{l}" for i, l in enumerate(lines[s - 1:s - 1 + n], s)))
            if name == "grep":
                paths = shlex.split(a.get("path") or "src include")
                for q in paths:
                    if ".." in q or q.startswith("/"):
                        return "not allowed"
                r = subprocess.run(["grep", "-rnE", "--exclude=.env", a["pattern"], *paths], cwd=ROOT,
                                   capture_output=True, text=True, timeout=60)
                return clip(r.stdout or r.stderr or "(no matches)")
            if name == "write_file":
                self.own(a["name"]).write_text(a["content"])
                return "written"
            if name == "edit_file":
                p = self.own(a["name"])
                t = p.read_text()
                if t.count(a["old"]) != 1:
                    return f"old snippet found {t.count(a['old'])} times; must be exactly once"
                p.write_text(t.replace(a["old"], a["new"]))
                return "edited"
            if name == "run":
                cmd = a["cmd"].strip()
                if not cmd.startswith(ALLOWED_CMDS) or re.search(r"[;&|<>`$]", cmd):
                    return "not allowed; use one of: " + ", ".join(ALLOWED_CMDS)
                r = subprocess.run(shlex.split(cmd), cwd=ROOT, capture_output=True, text=True, timeout=900)
                return clip((r.stdout + r.stderr).strip() or f"(exit {r.returncode})")
            return "unknown tool"
        except Exception as e:
            return f"error: {e}"

    def price(self, u):
        pi, po, pw, pr = PRICE.get(self.model, PRICE["claude-opus-5-5"])
        return ((u.input_tokens or 0) * pi + (u.output_tokens or 0) * po
                + (u.cache_creation_input_tokens or 0) * pw + (u.cache_read_input_tokens or 0) * pr) / 1e6

    def run(self, system, prompt):
        msgs = [{"role": "user", "content": prompt}]
        warned = False
        final = ""
        for turn in range(200):
            extra = {"system": system} if system else {}
            with self.client.messages.stream(
                model=self.model, max_tokens=32000, tools=TOOLS, messages=msgs, **extra,
                output_config={"effort": "high"}, cache_control={"type": "ephemeral"},
            ) as st:
                resp = st.get_final_message()
            self.cost += self.price(resp.usage)
            self.log.write(f"=== turn {turn} cost ${self.cost:.3f}\n")
            msgs.append({"role": "assistant", "content": resp.content})
            texts = [b.text for b in resp.content if b.type == "text"]
            if texts:
                final = texts[-1]
            if resp.stop_reason in ("end_turn", "refusal", "max_tokens") and not any(b.type == "tool_use" for b in resp.content):
                break
            results = []
            for b in resp.content:
                if b.type == "tool_use":
                    out = self.tool(b.name, b.input)
                    self.log.write(f"--- {b.name} {json.dumps(b.input)[:300]}\n{out[:2000]}\n")
                    results.append({"type": "tool_result", "tool_use_id": b.id, "content": out})
            self.log.flush()
            if self.cost >= self.cap:
                break
            if not warned and self.cost >= self.cap * 0.8:
                warned = True
                results.append({"type": "text", "text": "Budget nearly used up: save your best draft.c now, write notes.md, then give the RESULT line."})
            msgs.append({"role": "user", "content": results})
        return final


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("--total", type=float, default=100.0)
    ap.add_argument("--jobs", type=int, default=3)
    ap.add_argument("--model", default="claude-opus-5-5")
    ap.add_argument("--funcs", default="")
    ap.add_argument("--cap", type=float, default=0, help="override per-function cap")
    ap.add_argument("--stalled", action="store_true")
    ap.add_argument("--dry-run", action="store_true")
    a = ap.parse_args()
    OUT.mkdir(parents=True, exist_ok=True)
    ledger = OUT / "ledger.jsonl"
    rows = [json.loads(l) for l in ledger.read_text().splitlines()] if ledger.exists() else []
    spent = sum(r.get("cost", 0) for r in rows)
    done = {r["func"] for r in rows}

    funcs = inventory()
    if a.funcs:
        want = a.funcs.split(",")
        queue = [f for f in funcs if f["name"] in want]
    else:
        new = sorted([f for f in funcs if not (ROOT / "nonmatching" / f["name"]).is_dir()], key=lambda f: f["size"])
        queue = [f for f in new if f["size"] >= 200]
        tail = [f for f in new if f["size"] < 200]
        if a.stalled:
            def pct(f):
                p = ROOT / "nonmatching" / f["name"] / "status.json"
                return json.loads(p.read_text()).get("percent", 0) if p.exists() else 0
            queue += sorted([f for f in funcs if (ROOT / "nonmatching" / f["name"]).is_dir()], key=lambda f: -pct(f))
        queue = [f for f in queue + tail if f["name"] not in done]
    capf = (lambda s: a.cap) if a.cap else cap_for
    print(f"spent so far ${spent:.2f}; queue {len(queue)}", flush=True)
    if a.dry_run:
        for f in queue:
            print(f["name"], f["size"], f"cap ${capf(f['size']):.2f}")
        return

    import anthropic
    env = load_env()
    headers = {}
    if env.get("ANTHROPIC_CUSTOM_HEADERS"):
        k, v = env["ANTHROPIC_CUSTOM_HEADERS"].split(":", 1)
        headers[k.strip()] = v.strip()
    client = anthropic.Anthropic(api_key=env["ANTHROPIC_API_KEY"], default_headers=headers or None)
    def rules():
        f = ROOT / "AGENTS.md"
        return [{"type": "text", "text": f.read_text()}] if f.is_file() else []
    lock = threading.Lock()
    state = {"spent": spent, "reserved": 0.0, "stop": False}

    def work(f):
        sys_prompt = rules()
        name, cap = f["name"], capf(f["size"])
        skipf = OUT / "skip.txt"
        if skipf.exists() and name in skipf.read_text().split():
            return
        with lock:
            if state["stop"] or state["spent"] + state["reserved"] + cap > a.total:
                return
            state["reserved"] += cap
        d = ROOT / "build/match" / name
        d.mkdir(parents=True, exist_ok=True)
        stash = ROOT / "nonmatching" / name
        if stash.is_dir() and not (d / "draft.c").exists():
            for p in stash.iterdir():
                if p.is_file():
                    (d / p.name).write_bytes(p.read_bytes())
        start = ("A previous attempt is in build/match/%s/draft.c with notes.md: read the notes first and improve on it." % name
                 if (d / "draft.c").exists() else
                 "No draft yet: `uv run tools/match.py 0x%08X --m2c` extracts the target asm to build/match/%s/%s.target.s and prints an m2c starter draft; clean it up into draft.c." % (f["address"], name, name))
        t0 = time.time()
        err = ""
        w = Worker(f, cap, a.model, client, (OUT / f"{name}.log").open("a"))
        try:
            final = w.run(sys_prompt, TASK.format(func=name, addr=f["address"], size=f["size"], start=start, cap=cap))
        except anthropic.APIStatusError as e:
            final, err = "", f"{e.status_code} {e.message}"
        except Exception as e:
            final, err = "", repr(e)
        m = subprocess.run(["uv", "run", "tools/match.py", f"0x{f['address']:08X}", "--c", str(d / "draft.c")],
                           cwd=ROOT, capture_output=True, text=True) if (d / "draft.c").exists() else None
        line = next((l for l in (m.stdout + m.stderr).splitlines() if "MATCH" in l), "no result") if m else "no draft"
        rec = {"func": name, "cost": round(w.cost, 4), "cap": cap, "secs": int(time.time() - t0), "match": line,
               "error": err, "final": final[-400:]}
        with lock:
            state["reserved"] -= cap
            state["spent"] += w.cost
            with ledger.open("a") as fh:
                fh.write(json.dumps(rec) + "\n")
            print(f"[${state['spent']:.2f}] {name}: {line} (${w.cost:.2f}, {rec['secs']}s){' ERROR ' + err if err else ''}", flush=True)
            if err and ("credit" in err.lower() or " 401 " in f" {err} " or err.startswith(("401", "403"))):
                state["stop"] = True
                print("STOP: " + err, flush=True)

    with ThreadPoolExecutor(max_workers=a.jobs) as ex:
        list(ex.map(work, queue))
    print(f"done; total spent ${state['spent']:.2f}", flush=True)


if __name__ == "__main__":
    main()
