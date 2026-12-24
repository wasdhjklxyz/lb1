"""Where a wave's trees and records are, for rows.py, wave.py and bench.py. Each can be set in the
environment; the default trees are worktrees next to the main checkout."""
import os
import subprocess
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]  # the checkout these tools are in
MAIN = Path(subprocess.run(["git", "rev-parse", "--path-format=absolute", "--git-common-dir"], cwd=ROOT,
                           capture_output=True, text=True, check=True).stdout.strip()).parent
# workers edit here
SCRATCH = Path(os.environ.get("LB1_SCRATCH") or MAIN.with_name(f"{MAIN.name}-wt-scratch"))
# only the wave driver writes and commits here
SHIP = Path(os.environ.get("LB1_SHIP") or MAIN.with_name(f"{MAIN.name}-wt-ship"))
# bench.py's measurements and the log of changes between waves; this machine's, never committed
LOG = Path(os.environ.get("LB1_WAVE_LOG") or MAIN / "build/wave-log")
REPO = os.environ.get("LB1_REPO", "wasdhjklxyz/lb1")  # where the wave PRs go
