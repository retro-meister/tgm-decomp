"""Check the port's lockstep API on one 20G placement."""

import argparse
import json
import os
import socket
import subprocess
import tempfile
import time
from contextlib import contextmanager
from functools import partial
from pathlib import Path


@contextmanager
def launch(binary, rom, workdir, **settings):
    with socket.socket() as reservation:
        reservation.bind(("127.0.0.1", 0))
        port = reservation.getsockname()[1]
    env = {key: value for key, value in os.environ.items() if not key.startswith("TGM_")}
    env.update(TGM_CONTROL_PORT=str(port), TGM_FAST="1", TGM_AUDIO="none", TGM_EEPROM="none", **settings)

    with tempfile.TemporaryFile(mode="w+") as log:
        process = subprocess.Popen([binary, rom], cwd=workdir, env=env, stdout=log, stderr=log)
        try:
            deadline = time.monotonic() + 10
            while process.poll() is None and time.monotonic() < deadline:
                try:
                    connection = socket.create_connection(("127.0.0.1", port), timeout=10)
                except ConnectionRefusedError:
                    time.sleep(0.02)
                    continue
                with connection, connection.makefile("rwb") as stream:
                    yield stream
                return
            raise RuntimeError("The port did not start its control listener")
        except BaseException:
            log.seek(0)
            print(log.read(), end="")
            raise
        finally:
            if process.poll() is None:
                process.terminate()
                try:
                    process.wait(timeout=2)
                except subprocess.TimeoutExpired:
                    process.kill()
                    process.wait(timeout=5)


def request(stream, command):
    stream.write(json.dumps(command).encode("ascii") + b"\n")
    stream.flush()
    return json.loads(stream.readline())


def observe(stream):
    state = request(stream, {"cmd": "observe"})
    assert state["ok"] and state["version"] == 1, state
    return state


def step(stream, previous, buttons=()):
    state = request(stream, {"cmd": "step", "tick": previous["tick"], "buttons": buttons})
    assert state["ok"] and state["tick"] == previous["tick"] + 1, state
    return state


def first_spawn(stream, state):
    for _ in range(400):
        if state["phase"] == "active":
            assert state["mode"] == "20g" and state["active"]["number"] == 1, state
            assert not any(state["board_rows"]), state
            return state
        state = step(stream, state)
    raise AssertionError("The first 20G piece did not spawn")


def prepare(stream):
    state = observe(stream)
    for frames, buttons in [(600, ()), (2, ("coin",)), (60, ())]:
        for _ in range(frames):
            state = step(stream, state, buttons)
    for button in ["down"] * 8 + ["c", "b", "a"]:
        for buttons in [(button,), (button,), (), ()]:
            state = step(stream, state, buttons)
    for _ in range(20):
        state = step(stream, state)
    for _ in range(4):
        state = step(stream, state, ("start",))
    first_spawn(stream, state)


def placement_trace(stream):
    spawned = first_spawn(stream, observe(stream))
    stale = request(stream, {"cmd": "step", "tick": spawned["tick"] + 1, "buttons": ["down"]})
    assert stale == {"ok": False, "error": "stale_tick", "tick": spawned["tick"], "version": 1}, stale
    malformed = request(stream, {"cmd": "step", "tick": spawned["tick"], "buttons": ["unknown"]})
    assert not malformed["ok"] and malformed["error"] == "bad_request", malformed
    assert observe(stream) == spawned

    state = step(stream, spawned, ("down",))
    assert state["phase"] == "locking" and state["board_rows"] == spawned["board_rows"], state
    trace = [{"buttons": ["down"], "observation": state}]
    for _ in range(60):
        state = step(stream, state)
        trace.append({"buttons": [], "observation": state})
        if state["phase"] == "active":
            break

    committed = next(frame["observation"] for frame in trace if frame["observation"]["phase"] == "entry")
    expected_rows = [0] * 20
    for x, y in spawned["active"]["cells"]:
        assert 0 <= x < 10 and 0 <= y < 20, spawned
        expected_rows[y] |= 1 << x
    assert committed["board_rows"] == state["board_rows"] == expected_rows
    assert committed["tick"] - spawned["tick"] == 5 and committed["active"] is None
    assert state["active"]["number"] == 2 and state["active"]["kind"] == spawned["next"]
    assert state["tick"] - committed["tick"] == 27
    assert state["clock_frames"] - spawned["clock_frames"] == state["tick"] - spawned["tick"]
    return {"initial": spawned, "steps": trace}


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("binary", type=Path)
    parser.add_argument("rom", type=Path)
    parser.add_argument("--trace", type=Path, help="Write the verified observations as JSON")
    args = parser.parse_args()
    with tempfile.TemporaryDirectory(prefix="tgm-control-") as workdir:
        state_path = Path(workdir) / "ready.tgmstate"
        launch_port = partial(launch, args.binary.resolve(), args.rom.resolve(), workdir)
        # Blank 900 in the fixed boot replay is just before the first piece.
        with launch_port(TGM_STATE_OUT=f"900:{state_path}") as stream:
            prepare(stream)
        assert state_path.is_file()
        with launch_port(TGM_STATE_IN=f"1:{state_path}") as stream:
            trace = placement_trace(stream)
        with launch_port(TGM_STATE_IN=f"1:{state_path}") as stream:
            assert placement_trace(stream) == trace

    if args.trace is not None:
        args.trace.write_text(json.dumps(trace, indent=2) + "\n", encoding="utf-8")
    print("20G lockstep passed: Down starts lock flash on step 1, cells lock on step 5, and the next piece spawns on step 32.")


if __name__ == "__main__":
    main()
