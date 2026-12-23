#!/usr/bin/env python3
"""Run `make hybrid`'s exe unattended, without a window, and say how it went.

    tools/playtest.py [--secs N] [--replay REC] [--bisect]
                      [--skip ADDR[,ADDR...]] [--no-stubs]

The game runs for --secs in gamescope's headless backend, fed the recording of
--replay (a play/logs/*.rec) and after it, or without one, a pad that taps
through menus and walks around. --secs is 120, or half as long again as the
recorded session if that is more. Verdict, from the session's log:

  crashed        a fault, with the function and its callers
  hung           no frame and no pad read for a minute
  alive          still running at the time limit
  exited early   the process ended by itself (see build/playtest.out)

Exits 0 only if alive. --bisect: if it is not, find the linked STUB behind it by
leaving halves of them to the original, and print the line that keeps it out in
tools/hybrid-skip.txt.
"""
import argparse, os, pathlib, re, signal, subprocess, sys

import hybrid
import match

OUT = match.BUILD / "playtest.out"  # what wine and gamescope printed


def run(build, secs, replay, skip=(), no_stubs=False):
    """(verdict, the log's lines, log path, stubs linked in) of one run."""
    log, linked = hybrid.link_exe(build, skip, no_stubs, replay=replay, limit=secs, quiet=True)
    env = os.environ | {"HEADLESS": "1", "GAME_EXE": "LB1.exe"}
    with open(OUT, "wb") as out:
        game = subprocess.Popen([match.ROOT / "tools/play.sh", "run"], env=env, stdout=out,
                                stderr=subprocess.STDOUT, start_new_session=True)
        try:
            game.wait(secs + 120)  # the runtime ends itself; this is for wine not starting it
        except subprocess.TimeoutExpired:
            pass
        finally:  # also when this script is interrupted or terminated
            if game.poll() is None:
                os.killpg(game.pid, signal.SIGKILL)
                game.wait()
    lines = log.read_text(errors="replace").splitlines() if log.exists() else []
    for start, verdict in (("crash ", "crashed"), ("hang ", "hung"), ("end at ", "alive")):
        if any(line.startswith(start) for line in lines):
            return verdict, lines, log, linked
    return "exited early", lines, log, linked


def seconds_for(replay):
    """Time enough to get through `replay`: loading is slower some runs than others."""
    log = pathlib.Path(replay).with_suffix(".log") if replay else None
    times = re.findall(r" t=([0-9.]+)", log.read_text(errors="replace")) if log and log.exists() else []
    return max(120, int(1.5 * float(times[-1])) + 30 if times else 0)


def report(verdict, lines, log):
    print(f"playtest: {verdict}")
    levels = [line for line in lines if line.startswith("level ")]
    if levels:
        print("  " + levels[-1])
    for i, line in enumerate(lines):
        if line.startswith(("crash ", "hang ", "end at ")):
            print("  " + line)
            for caller in lines[i + 1:]:
                if not caller.startswith("  from "):
                    break
                print("  " + caller)
    if verdict == "exited early":
        if not lines:
            print("  nothing logged: the exe did not start")
        for line in OUT.read_text(errors="replace").splitlines()[-10:]:
            print("  | " + line)
    print(f"  {os.path.relpath(log)} and .rec")


def bisect(build, secs, replay, skip, linked):
    """Exit status: 0 if one linked stub was found to be behind the failure."""
    def fails(on):
        verdict = run(build, secs, replay, skip | (linked - on))[0]
        print(f"playtest: {len(on)} of {len(linked)} stubs linked: {verdict}", flush=True)
        return verdict != "alive"

    if fails(set()):
        print("playtest: fails without any stub: it is not one of them (moved code or the harness)")
        return 1
    suspects = sorted(linked)
    while len(suspects) > 1:
        half = suspects[:len(suspects) // 2]
        suspects = half if fails(set(half)) else suspects[len(half):]
    addr = suspects[0]
    name = build.names.get(addr, f"FUN_{addr:08x}")
    if fails(linked - {addr}):
        print(f"playtest: still fails without {addr:08x} {name}: more than one stub, or it does not "
              "repeat. Skip it and bisect again.")
        return 1
    print(f"playtest: add to {os.path.relpath(hybrid.SKIP)}:")
    print(f"{addr:08x} {name}: <what it breaks>")
    return 0


def main(argv):
    ap = argparse.ArgumentParser(description="Play make hybrid unattended (see the top of this file).")
    ap.add_argument("--secs", type=int, help="how long the game runs")
    ap.add_argument("--replay", help="a play/logs/*.rec to feed it first")
    ap.add_argument("--bisect", action="store_true", help="find the stub behind a failure")
    ap.add_argument("--skip", default="", help="STUB addresses to leave to the original, comma separated")
    ap.add_argument("--no-stubs", action="store_true", help="run the original instead of every STUB")
    opts = ap.parse_args(argv)
    # the game has its own process group: unwind so that run() kills it
    signal.signal(signal.SIGTERM, lambda *_: sys.exit(1))
    signal.signal(signal.SIGHUP, lambda *_: sys.exit(1))
    if opts.secs is None:
        opts.secs = seconds_for(opts.replay)
    if opts.secs <= 0:
        ap.error("--secs must be positive")
    skip = {int(a, 16) for a in opts.skip.split(",") if a}

    build = hybrid.load()
    verdict, lines, log, linked = run(build, opts.secs, opts.replay, skip, opts.no_stubs)
    report(verdict, lines, log)
    if verdict == "alive":
        return 0
    if opts.bisect:
        return bisect(build, opts.secs, opts.replay, skip, linked)
    return 1


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
