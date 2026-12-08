import argparse
from pathlib import Path

from common import TARGETS, sha256_bytes


def main():
    parser = argparse.ArgumentParser(description="Verify built MAIN.BIN SHA-256 against retail target.")
    parser.add_argument("binary", type=Path)
    parser.add_argument("--target", default="MAIN.BIN")
    args = parser.parse_args()

    spec = TARGETS[args.target]
    data = args.binary.read_bytes()
    actual = sha256_bytes(data)
    expected = spec["sha256"]
    if len(data) != spec["size"] or actual != expected:
        raise SystemExit(
            f"MISMATCH for {args.target}: size={len(data)} (expected {spec['size']}), "
            f"sha256={actual} (expected {expected})"
        )
    print(f"OK {args.target} ({len(data):,} B) sha256={actual}")


if __name__ == "__main__":
    main()
