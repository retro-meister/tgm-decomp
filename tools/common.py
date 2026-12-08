import hashlib
import json
from pathlib import Path
import platform
import shutil
import subprocess
import sys
import urllib.request

ROOT = Path(__file__).resolve().parent.parent
CONFIG = ROOT / "config"
BASEROM = ROOT / "baserom"
BUILD = ROOT / "build"
TOOLS = ROOT / ".tools"
LOCAL = ROOT / "local.json"


def read_json(path):
    return json.loads(Path(path).read_text(encoding="utf-8"))


TARGETS = read_json(CONFIG / "targets.json")
TOOLCHAINS = read_json(CONFIG / "toolchains.json")


def host_machine():
    machine = platform.machine().lower()
    return {"amd64": "x86_64", "x64": "x86_64", "aarch64": "arm64"}.get(machine, machine)


def host_key():
    return f"{sys.platform}-{host_machine()}"


def sha256_bytes(data):
    return hashlib.sha256(data).hexdigest()


def verify(data, expected, label):
    actual = sha256_bytes(data)
    if expected and actual != expected:
        raise ValueError(f"{label}: SHA-256 mismatch (expected {expected}, got {actual})")
    return actual


def download(url, expected_sha256=None):
    req = urllib.request.Request(url, headers={"User-Agent": "tgmj-decomp-setup"})
    with urllib.request.urlopen(req) as resp:
        data = resp.read()
    if expected_sha256:
        verify(data, expected_sha256, url.rsplit("/", 1)[-1])
    return data


def run(*args, cwd=ROOT, **kwargs):
    cmd = [str(a) for a in args]
    return subprocess.run(cmd, cwd=cwd, check=True, **kwargs)


def resolve_tool(name):
    found = shutil.which(str(name))
    if found:
        return found
    p = Path(name)
    if p.is_file():
        return str(p.resolve())
    raise ValueError(f"Tool not found: {name}")


def require_local():
    if not LOCAL.is_file():
        raise ValueError("local.json missing. Run: uv run tools/setup.py --rom /path/to/tgmj.7z")
    return read_json(LOCAL)


def compiler_dir(version):
    return TOOLS / "compilers" / version


def maspsx_script():
    commit = TOOLCHAINS["maspsx"]["commit"]
    return TOOLS / "maspsx" / commit / "maspsx.py"


def permuter_script():
    commit = TOOLCHAINS["decomp_permuter"]["commit"]
    return TOOLS / "decomp-permuter" / commit / "permuter.py"


def objdiff_path():
    version = TOOLCHAINS["objdiff"]["version"]
    host = host_key()
    suffix, _ = TOOLCHAINS["objdiff"]["hosts"][host]
    return TOOLS / "objdiff" / version / f"objdiff-cli-{suffix}"


def target_compiler(name="MAIN.BIN", local=None):
    if local and local.get("compiler"):
        return local["compiler"]
    return TARGETS[name]["compiler"]
