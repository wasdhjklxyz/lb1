# Wave driver for the lb1 CEO loop (.omp/skills/lb1-ceo/SKILL.md). Needs omp: the
# operator `%load`s this file into its Python eval kernel, in the lb1 checkout, omp
# started inside `nix develop`. It prepares the workers' prompts and ships what they
# return; the coordinator spawns them. It uses the kernel's `read` (of agent://) and
# `commit`, which plain Python does not have.
import asyncio
import hashlib
import json
import os
import re
import shlex
import shutil
import subprocess
import sys
import time
from pathlib import Path

# %load gives no __file__: the tools of the checkout the kernel is in
HERE = Path(subprocess.run(["git", "rev-parse", "--show-toplevel"], capture_output=True, text=True, check=True).stdout.strip()) / "tools/wave"
sys.path[:0] = [str(HERE), str(HERE.parent)]
import lb  # noqa: E402
from waveconf import LOG, MAIN, REPO, ROOT, SCRATCH, SHIP  # noqa: E402

# the toolchain and exe of the main checkout, for the commit hooks and every tool this runs
os.environ.update({k: v for k, v in lb.env().items() if k in ("NO_COLOR", "EXE", "LB1_TOOLCHAIN", "VC8", "WINSDK6", "DXSDK")})
LOGIN = subprocess.run(["env", "-u", "GH_TOKEN", "gh", "api", "user", "-q", ".login"], capture_output=True, text=True).stdout.strip()
TRAILER = f"Co-Authored-By: Claude <noreply@anthropic.com>\nWritten by Claude (AI) on behalf of @{LOGIN}"
# owner/name of what `origin` pushes to: REPO itself, or a contributor's fork of it
ORIGIN = "/".join(re.split(r"[:/]", subprocess.run(["git", "remote", "get-url", "--push", "origin"], cwd=ROOT, capture_output=True,
                                                   text=True, check=True).stdout.strip().removesuffix(".git"))[-2:])
OWNER = ORIGIN.split("/")[0]
# a signed commit needs the key unlocked: nobody is there to type the passphrase
GPG = ('[ "$(git config --type=bool commit.gpgsign)" != true ] || [ "$(git config gpg.format)" = ssh ] || '
       "echo x | timeout 10 gpg --clearsign >/dev/null")
# a note on a matched function may stay if it says so (tools/manifest.py, SAYS_MATCHED)
SAYS_MATCHED = re.compile(r"\[confirmed\][^\n]*\bmatch(?:ed|es)\b", re.I)
STEER = re.compile(r"\bvolatile\b|__asm|#pragma|optnone|\bsink\b", re.I)
# Git here moves submodules with a checkout but can't fetch them, so it fails on
# a new saga-pc pin: move the files without (GIT), then the submodule (PIN). A
# pin left behind makes the tree dirty, and nothing ships.
GIT = "git -c submodule.recurse=false"
PIN = ("P=$(git rev-parse HEAD:ref/saga-pc) && { git -C ref/saga-pc cat-file -e $P 2>/dev/null || "
       "git -C ref/saga-pc fetch -q --depth 1 https://github.com/opensagadev/saga-pc $P; } && git -C ref/saga-pc checkout -q --detach $P")


async def cmd(line, cwd=SHIP, timeout=900):
    """Shell line in a worktree; (exit code, output)."""
    p = await asyncio.create_subprocess_exec("bash", "-c", f"unset GH_TOKEN; {line}", cwd=cwd,
                                             stdout=subprocess.PIPE, stderr=subprocess.STDOUT)
    try:
        out, _ = await asyncio.wait_for(p.communicate(), timeout)
    except asyncio.TimeoutError:
        p.kill()
        return 124, f"timed out after {timeout}s: {line[:80]}"
    return p.returncode, out.decode(errors="replace").strip()


async def must(line, cwd=SHIP, timeout=900):
    rc, out = await cmd(line, cwd, timeout)
    if rc:
        raise RuntimeError(f"{line[:80]}: {out[-600:]}")
    return out


LIMIT = re.compile(r"usage.?limit|limit reached|quota|\b429\b", re.I)


async def trees():
    """Make the two worktrees if they are not there yet."""
    if len({t.resolve() for t in (MAIN, SCRATCH, SHIP)}) < 3:
        raise RuntimeError("LB1_SCRATCH and LB1_SHIP must be two trees besides the main checkout: a wave resets both")
    for tree in (SCRATCH, SHIP):
        if not tree.exists():
            await must(f"{GIT} worktree add -q --detach {tree} origin/main", MAIN)
        await must("test -e ref/saga-pc/.git || git submodule update -q --init ref/saga-pc", tree)
    # git runs no hook at all, and says nothing, when the path is unset or gone
    if await must("git config core.hooksPath || true") != "tools/hooks":
        raise RuntimeError(f"{SHIP} does not commit through the repo's hooks: run `make hooks`, and `git config --worktree "
                           "--unset core.hooksPath` in that tree if it has its own")
    # workers `source .agent-env`: their shells don't have the driver's environment
    (SCRATCH / ".agent-env").write_text("".join(f"export {k}={shlex.quote(os.environ[k])}\n" for k in
                                                ("NO_COLOR", "EXE", "LB1_TOOLCHAIN", "VC8", "WINSDK6", "DXSDK") if k in os.environ))


def kit_id():
    """Names the version of everything a worker is given, for bench.py."""
    parts = [*sorted(HERE.glob("brief*.md")), ROOT / ".omp/agents/lb1-worker.md", *sorted((SCRATCH / "tools").rglob("*.py"))]
    return hashlib.sha1(b"".join(p.read_bytes() for p in parts)).hexdigest()[:6]


def leave_out(d, addrs):
    with open(d / "tried.txt", "a") as t:
        t.write("".join(f"{a:08x}\n" for a in addrs))


async def start(n, kind, max_size=None, limit=400, skip=()):
    """Fresh branches off main, rows picked, batches cut. Returns the Wave."""
    # of 903 stubs, size decided what closed (44% under 200 B, 16% at 400-800, 2% above
    # 800) and the score they started from did not; unwritten ones still close 39% at 800-1500
    max_size = max_size or {"todo": 3000, "stub": 800, "exact": 3000, "near": 3000, "close": 3000, "puzzle": 3000, "small": 1000, "mid": 3000, "giant": 14000, "second": 3000, "shape": 1500}[kind]
    if (SCRATCH / f"build/w{n}").exists():
        raise RuntimeError(f"wave {n} exists: use resume({n})")
    await must(GPG, MAIN)
    if not LOGIN:
        raise RuntimeError("gh is not logged in")
    await must("git fetch -q origin", MAIN)
    if OWNER != REPO.split("/")[0]:  # a fork: the trees start from its main, so that has to be upstream's
        upstream = (await must(f"git ls-remote https://github.com/{REPO} refs/heads/main", MAIN)).split()[0]
        if upstream != await must("git rev-parse origin/main", MAIN):
            raise RuntimeError(f"origin/main is not {REPO}'s main: `gh repo sync {ORIGIN}`, then start again")
    await trees()
    if pr := await must(f"gh pr list -R {REPO} --author {LOGIN} --state open --json number,title,headRefName -q '.[]|select(.headRefName|startswith(\"claude/wave\"))|\"#\\(.number) \\(.title)\"'"):
        raise RuntimeError("a wave's PR is still open, finish it first: " + pr)
    # add -N: diff skips untracked files, so a new note already on main would count as deleted
    if left := await must("git add -N src brain && git diff --stat origin/main -- src brain | tail -5", SCRATCH):
        # main also moves by other people's PRs; scratch equal to a commit of the last wave's branch is all shipped
        shipped = f"for c in $(git rev-list origin/main..claude/wave{n - 1}); do git diff --quiet $c -- src brain && echo $c && break; done; true"
        if not await must(shipped, SCRATCH):
            raise RuntimeError("scratch tree has work main does not; ship it or drop it on purpose first:\n" + left)
    if left := await must("git status --porcelain"):
        raise RuntimeError("ship tree dirty:\n" + left)
    await must(f"{GIT} checkout -q -f -B claude/wave{n}-scratch origin/main && {PIN}", SCRATCH)
    await must(f"{GIT} checkout -q -B claude/wave{n} origin/main && {PIN}")
    print(await must(f"python3 {HERE}/rows.py pick {n} --kind {kind} --max {max_size} --limit {limit}", SCRATCH))
    d = SCRATCH / f"build/w{n}"
    leave_out(d, skip)
    what = f"functions of {max_size} B or less that " + {
        "todo": "had no code yet", "stub": "were still stubs", "exact": "saga-pc has byte for byte",
        "near": "have a close twin in saga-pc", "close": "are much like a function we can read",
        "puzzle": "are a few instructions off",
        "small": "are stubs under 85% and never had a second look",
        "mid": "are long stubs that never had a second look",
        "giant": "had no code yet and are in saga-pc",
        "second": "have the right instructions and locals in the wrong place",
        "shape": "are stubs within three structural facts of the original"}[kind]
    files = len({l.split("\t")[3] for l in (d / "rows.tsv").read_text().splitlines()[1:]})
    meta = dict(n=n, branch=f"claude/wave{n}", title=f"src: {what} (wave {n})", what=what, kind=kind)
    (d / "wave.json").write_text(json.dumps(meta))
    print(await must(f"python3 {HERE}/rows.py batch {n}", SCRATCH))
    return Wave(**meta)


def load(n):
    """The Wave as it was left, for `settle` or `ship` in a new kernel."""
    return Wave(**json.loads((SCRATCH / f"build/w{n}/wave.json").read_text()))


async def resume(n, groups=None):
    """Go on with a wave after a probe, a tool change or a cut-off: rows closed or tried are left out."""
    await trees()
    w = load(n)
    print(await must(f"python3 {HERE}/rows.py batch {n}" + (f" --groups {groups}" if groups else ""), SCRATCH))
    return w


async def prepare(n, kind=None, probe=None, opus=0, big=1500, max_size=None, skip=(), hold=(), groups=None):
    """`start` (a new wave, `kind` needed) or `resume`, then one prompt file a batch and the list to spawn
    from. It cuts every unreported batch again: no worker of this wave may be running. `skip`: addresses
    someone else is working on, left out of the plan for the rest of the wave. `hold`: files not to touch yet;
    their batches stay out of this list only, so pass it again until the files are free. `groups`: shape waves,
    cut only these groups of an existing wave (rows.py batch --groups), chains with more of the first first."""
    if (d := SCRATCH / f"build/w{n}").exists():
        leave_out(d, skip)
        w = await resume(n, groups)
    else:
        w = await start(n, kind, max_size, skip=skip)
    await w.prepare(probe, opus, big, hold, groups)
    return w


class Wave:
    def __init__(self, n, branch, title, what, kind=None, claim=None):  # claim: waves up to 23
        self.n, self.branch, self.title, self.what, self.kind = n, branch, title, what, kind
        self.dir = SCRATCH / f"build/w{n}"
        self.lock = asyncio.Lock()
        self.ready = {}
        f = self.dir / "spawn.json"  # what `prepare` and `settle` know, so a new kernel can go on
        s = json.loads(f.read_text()) if f.exists() else {}
        self.chains, self.batches = s.get("chains", []), s.get("batches", {})
        self.unshipped, self.failed = s.get("unshipped", {}), s.get("failed", [])
        self.streak, self.stop = s.get("streak", 0), s.get("stop", False)

    def save(self):
        keys = ("chains", "batches", "unshipped", "failed", "streak", "stop")
        (self.dir / "spawn.json").write_text(json.dumps({k: getattr(self, k) for k in keys}))

    def rows(self, name="rows"):
        return [l.split("\t") for l in (self.dir / f"{name}.tsv").read_text().splitlines()[1:]]

    def prompt(self, b):
        kind = "giant" if self.kind == "second" and self.unwritten(b) else self.kind  # wave 22 has both
        brief = (HERE / "brief.md").read_text().replace("{WAVE}", f"w{self.n}")
        if kind in ("puzzle", "small", "mid", "second", "shape"):  # stubs only: another way of working from the first step on
            brief = (HERE / "brief-puzzle.md").read_text()
        if kind != "puzzle" and (own := HERE / f"brief-{kind}.md").exists():  # what is special about this kind of row
            brief += "\n\n" + own.read_text()
        if kind == "shape":
            mine = {r[0][2:] for r in self.rows(b)}
            blocks = re.findall(r"^[0-9a-f]{8} .*(?:\n  .*)*", (self.dir / "shape.txt").read_text(), re.M)
            brief += "\n\n# What differs\n```\n" + "\n".join(x for x in blocks if x[:8] in mine) + "\n```"
        if hints := [str(f) for r in self.rows(b) for f in sorted(self.dir.glob(f"permute/*{r[0][2:].lower()}*.patch"))]:
            brief += ("\n\n# Permuter leads\nA permuter run found spellings that score higher for some of your rows: " +
                      ", ".join(f"`{f}`" for f in hints) + ". Each is a lead, not a fix, and may change behaviour: read it, "
                      "and take only what the original code does too.")
        before = [f for f in sorted(self.dir.glob("handoff.*.md")) if any(r[0][2:].lower() in f.read_text().lower() for r in self.rows(b))]
        # lead.<addr>.md: what a scan found about one row; it goes on top, where it is read first
        if leads := [p.read_text().strip() for r in self.rows(b) if (p := self.dir / f"lead.{r[0][2:]}.md").exists()]:
            brief = "# Start from this lead\n" + "\n".join(leads) + "\n\n" + brief
        brief = brief.replace("{SCRATCH}", str(SCRATCH)).replace("{MAIN}", str(MAIN))
        return (f"{brief}\n\n# Your task\nRows: `{self.dir}/{b}.tsv`. Only the files listed there, and the "
                f"`brain/fn/` notes of their functions, are yours. Do every row, then give the final report and stop." +
                "".join(f"\n\nA worker was stopped in the middle of these rows. Read `{f}` first and go on from its next step: it is newer "
                        f"than the `brain/fn/` note. Its /tmp files are in `{self.dir}/tmp/` too." for f in before))

    def unwritten(self, b):
        """Rows of a batch with no annotation in the scratch tree."""
        rows = self.rows(b)
        done = {int(a, 16) for f in {r[3] for r in rows} if (SCRATCH / f).exists()
                for a in re.findall(r"^\s*// (?:FUNCTION|SYNTHETIC|STUB): LEGOBATMAN (0x[0-9a-fA-F]+)", (SCRATCH / f).read_text(errors="replace"), re.M)}
        return [r[0] for r in rows if int(r[0], 16) not in done]

    def event(self, ev, **kw):
        with open(self.dir / "events.jsonl", "a") as f:
            f.write(json.dumps({"t": time.time(), "ev": ev, **kw}) + "\n")

    def label(self, b):
        """The name the coordinator spawns the batch's worker under: its report and transcript go by it."""
        return f"W{self.n}_{b}" + "_again" * (self.batches[b]["attempt"] - 1)

    def write_prompt(self, b, takeover=""):
        e = self.batches[b]
        (self.dir / f"prompts/{self.label(b)}.md").write_text(self.prompt(b) + takeover)
        self.event("worker", b=b, kit=kit_id() + "-opus" * e["agent"].endswith("-opus"))

    def listed(self, b):
        """One line of the spawn list: name, agent type, what it waits for, rows and files."""
        e, rows = self.batches[b], self.rows(b)
        after = f"W{self.n}_{e['after']}" if e["after"] and self.batches[e["after"]]["state"] == "open" else "-"
        return (f"{self.label(b)} | {e['agent']} | after {after} | rows " + " ".join(f"{r[0]}({r[1]})" for r in rows) +
                " | " + " ".join(sorted({r[3] for r in rows})))

    def assignment(self):
        return f"Task of each, with its name filled in: \"Read {self.dir}/prompts/NAME.md whole and do exactly what it says.\""

    async def prepare(self, probe=None, opus=0, big=1500, hold=(), groups=None):
        """Write the prompts and the spawn list; ship the files that need no worker.
        `opus`: the share of chains whose batches over `big` bytes go to Opus (twice the price a token).
        `probe`: only the first batch of that many chains, spread over the plan; the next `prepare` cuts the rest again."""
        plan = json.loads((self.dir / "batches.json").read_text())
        chains = [c for c in plan["chains"] if not any(r[3] in hold for b in c for r in self.rows(b))]
        if hold:
            print(f"held back: {sum(map(len, plan['chains'])) - sum(map(len, chains))} batches in {', '.join(hold)}")
        if groups:
            group = dict(re.findall(r"^([0-9a-f]{8})  group (\w)", (self.dir / "shape.txt").read_text(), re.M))
            def best(chain):
                mine = [group.get(r[0][2:], "") for b in chain for r in self.rows(b)]
                return mine.count(groups[0]) / len(mine)
            chains.sort(key=best, reverse=True)
        if probe and probe < len(chains):
            chains = [chains[i * len(chains) // probe][:1] for i in range(probe)]
        self.lock = asyncio.Lock()
        self.chains, self.batches, self.failed, self.streak, self.stop = chains, {}, [], 0, False
        shutil.rmtree(self.dir / "prompts", ignore_errors=True)
        (self.dir / "prompts").mkdir()
        for i, ids in enumerate(chains):
            turn = int((i + 1) * opus) > int(i * opus)  # spread evenly over the plan
            for after, b in zip([None, *ids], ids):
                on_opus = turn and sum(int(r[1]) for r in self.rows(b)) > big
                self.batches[b] = dict(chain=i, after=after, attempt=1, state="open", text="",
                                       agent="lb1-worker" + "-opus" * on_opus)
                self.write_prompt(b)
        if plan["done_files"]:
            await self.ship("done", plan["done_files"])
        self.save()
        out = self.dir / "spawn.txt"
        out.write_text("".join(self.listed(b) + "\n" for b in self.batches))
        first = sum(not e["after"] for e in self.batches.values())
        print(f"{out}: {len(self.batches)} batches, {first} ready now, "
              f"{sum(e['agent'].endswith('-opus') for e in self.batches.values())} on Opus\n{self.assignment()}")
        print(out.read_text(), end="")

    async def settle(self, *batches, died=None, agent=None, sweep=False):
        """What follows a worker's return: check its rows, save the report, ship, sweep a finished chain,
        and say what to spawn next. `died`: the error, for a worker that gave no report. `agent`: its id,
        if omp did not give it the listed name. Several finished batches at once share a commit.
        `sweep`: run the permuter on a finished chain, minutes each and one at a time; it runs apart now."""
        self.lock, sweeping = asyncio.Lock(), asyncio.Lock()
        if (died or agent) and len(batches) != 1:
            raise RuntimeError("`died` and `agent` go with one batch")
        reports = {}
        for b in batches:  # read them all first, so nothing is left half settled
            if self.batches[b]["state"] != "open":
                raise RuntimeError(f"{b} is {self.batches[b]['state']}")
            text = "" if died else str(read(f"agent://{agent or self.label(b)}"))
            if "No final output yet" in text:
                raise RuntimeError(f"{self.label(b)} has not reported yet")
            reports[b] = text
        await asyncio.gather(*(self._settle(b, text, died, sweeping if sweep else None) for b, text in reports.items()))
        self.save()
        if not any(e["state"] == "open" for e in self.batches.values()):
            print(f"all batches settled: unshipped {sorted(self.unshipped)}, failed {self.failed}")
            print((await cmd(f"python3 {HERE}/bench.py {self.n}"))[1])

    async def _settle(self, b, text, died, sweeping):
        e, left = self.batches[b], self.unwritten(b)
        if died:
            self.streak += 1
            why = "died: " + died[:600]
            if LIMIT.search(why) or self.streak >= 3:
                self.stop = True
                print("usage limit or 3 failures in a row: spawn nothing more")
        else:
            self.streak, why = 0, "returned with rows unwritten; its report: " + text[-2500:]
            e["text"] += ("\n\n" if e["text"] else "") + text
        if died or left:
            self.event("failed", b=b, attempt=e["attempt"], left=left, why=why[:600])
            print(f"{b} attempt {e['attempt']} CUT OFF, {len(left)} rows unwritten: {why[:160]}")
            if not self.stop and e["attempt"] == 1:  # one successor, told where it stopped and why
                e["attempt"] = 2
                self.write_prompt(b, f"\n\n# Take over\nAn earlier worker on this batch {why}\n\n"
                                  f"Rows without any code yet: {', '.join(left) or 'none'}. Rows it did finish stay as they are; check "
                                  "any it may have been cut off in, and get the file to compile first if it does not. Do not repeat "
                                  "what stopped it. A row that truly cannot be written: say why in one line, and stop.")
                print("spawn now:", self.listed(b))
                return
            if self.stop or not e["text"]:  # the rest of this chain shares the file
                e["state"] = "failed"
                self.failed.append(b)
                ids = self.chains[e["chain"]]
                for later in ids[ids.index(b) + 1:]:
                    self.batches[later]["state"] = "blocked"
                return
        (self.dir / f"report.{b}.md").write_text(e["text"])
        with open(self.dir / "tried.txt", "a") as t:
            t.write("".join(r[0][2:] + "\n" for r in self.rows(b)))
        e["state"] = "done"
        await self.ship(b, sorted({r[3] for r in self.rows(b)}))
        ids = self.chains[e["chain"]]
        if not self.stop:
            for later, x in self.batches.items():
                if x["after"] == b:
                    print("spawn now:", self.listed(later))
        if sweeping and b == ids[-1]:
            await self.sweep(ids, sweeping)

    async def sweep(self, ids, sweeping):
        """The permuter, on what the workers of a finished chain left close."""
        files = sorted({r[3] for b in ids for r in self.rows(b)})
        async with sweeping:
            begun = time.time()
            _, out = await cmd(f"python3 tools/sweep.py {self.n} {' '.join(files)}", SCRATCH, 7200)
        hits = [l for l in out.splitlines() if ": MATCHED" in l]
        self.event("sweep", s=round(time.time() - begun), matched=[l.split()[0] for l in hits])
        with open(self.dir / "sweep.log", "a") as log:
            log.write(out + "\n")
        print("\n".join(f"sweep: {l}" for l in hits + ([] if "swept " in out else ["FAILED " + out[-300:]])), end="\n" if hits or "swept " not in out else "")
        if hits:
            await self.ship(f"{ids[-1]}+sweep", files)

    async def ship(self, b, files):
        """Ship a finished batch, with every other batch that finished while the
        last commit ran: hook, push and PR cost the same whatever the commit holds."""
        self.ready[b] = files
        async with self.lock:
            group, self.ready = self.ready, {}
            if not group or await self._try(group) or len(group) == 1:
                return
            for one, its in group.items():  # one bad batch must not hold up the rest
                await self._try({one: its})

    async def _try(self, group):
        begun = time.time()
        try:
            # checked before anything is written: a failure here must leave the tree as it is
            if (await cmd(GPG))[0]:
                raise RuntimeError("gpg locked")
            if dirt := (await cmd("git status --porcelain"))[1]:
                raise RuntimeError(f"ship tree dirty, not touched (only the driver writes in {SHIP}): {dirt[:300]}")
            try:
                msg = await self._ship(sorted({f for files in group.values() for f in files}))
            except Exception:
                await cmd("git reset -q --hard && git clean -qfd src brain")
                raise
            for b in group:
                self.unshipped.pop(b, None)
        except Exception as e:
            self.unshipped.update(group)
            msg = f"NOT SHIPPED: {str(e)[:900]}"
        self.event("ship", b=list(group), s=round(time.time() - begun), ok=not msg.startswith("NOT SHIPPED"))
        self.save()
        print(f"{' '.join(group)}: {msg}")
        return not msg.startswith("NOT SHIPPED")

    async def _ship(self, files):
        """Copy finished files and their notes to the ship tree, commit through the hooks, push."""
        mine = [r for r in self.rows() if r[3] in files]
        count = {"matched": 0, "stub": 0, "todo": 0}
        nonote = []
        for r in mine:  # notes on rows nobody could start
            note = f"brain/fn/{r[0][2:]}.md"
            if (SCRATCH / note).exists():
                shutil.copyfile(SCRATCH / note, SHIP / note)
        for f in files:
            if not (SCRATCH / f).exists():
                continue
            (SHIP / f).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(SCRATCH / f, SHIP / f)
            for kind, a in re.findall(r"^\s*// (FUNCTION|SYNTHETIC|STUB): LEGOBATMAN 0x([0-9a-fA-F]+)", (SHIP / f).read_text(errors="ignore"), re.M):
                a = a.lower().zfill(8)
                src, dst = SCRATCH / f"brain/fn/{a}.md", SHIP / f"brain/fn/{a}.md"
                if src.exists() and (kind == "STUB" or SAYS_MATCHED.search(src.read_text(errors="replace"))):
                    if not dst.exists() or src.read_bytes() != dst.read_bytes():
                        shutil.copyfile(src, dst)
                elif dst.exists():
                    dst.unlink()
                row = any(int(r[0], 16) == int(a, 16) for r in mine)
                if row:
                    count["stub" if kind == "STUB" else "matched"] += 1
                    if kind == "STUB" and not dst.exists():
                        nonote.append(a)
        count["todo"] = len(mine) - count["matched"] - count["stub"]
        _, diff = await cmd("git diff -U0 -- src")
        steer = [l[1:].strip()[:90] for l in diff.splitlines() if l.startswith("+") and not l.startswith("+++") and STEER.search(l)]
        if not (await cmd("git status --porcelain"))[1]:
            if await must("git log --oneline -1 HEAD --not --remotes=origin"):  # the last push failed
                await self.publish()
            return "nothing new to ship"
        first, more = files[0].removeprefix("src/"), len(files) - 1
        subject = f"src: {count['matched']} matched, {count['stub']} stubs ({first}{f' and {more} more' if more else ''})"
        d = await commit.draft(repo=str(SHIP), silent=True)
        await d.take("**", silent=True)
        got = await d.commit(subject, [f"Wave {self.n}: {self.what}.", "", *TRAILER.split("\n")], silent=True)
        await self.publish()
        note = f"; NO NOTE {nonote}" if nonote else ""
        note += f"; CHECK FOR STEERING {steer[:4]}" if steer else ""
        return f"{count['matched']} matched, {count['stub']} stubs, {count['todo']} not started -> {got['sha'][:8]}{note}"

    async def publish(self):
        """Push the branch; create the draft PR or refresh its table."""
        if (await cmd("gh api user -q .login"))[1] != LOGIN:
            raise RuntimeError("gh is not logged in as " + LOGIN)
        # "Update branch" on GitHub puts a merge on the remote; every later push is then refused
        await cmd(f"git fetch -q origin {self.branch} && {GIT} merge -q --no-edit FETCH_HEAD && {PIN}")
        rc, out = await cmd(f"git push -q -u origin {self.branch}")
        if rc:
            await cmd("git merge --abort")
            raise RuntimeError("push: " + out[-300:])
        _, table = await cmd(f"python3 {HERE}/rows.py table {self.n}")
        body = self.dir / "pr.md"
        body.write_text(f"{self.what[0].upper()}{self.what[1:]}. One commit per batch of files; "
                        f"a draft until the wave is finished.\n\n{table}\n\n<sub>*Written by Claude (AI) on behalf of @{LOGIN}*</sub>\n")
        if pr := await self.pr():
            rc, out = await cmd(f"gh pr edit {pr} -R {REPO} --body-file {body}")
        else:
            rc, out = await cmd(f"gh pr create -R {REPO} --draft --head {OWNER}:{self.branch} --base main --title '{self.title}' --body-file {body}")
        if rc:
            raise RuntimeError("pr: " + out[-300:])

    async def pr(self):
        """The number of the wave's open PR, or ""."""
        # by author too: `--head` takes no owner, and others' forks can have a branch of this name
        return await must(f"gh pr list -R {REPO} --head {self.branch} --author {LOGIN} --state open --json number -q '.[0].number'")

    async def verify(self):
        """The whole-tree checks CI runs, in the ship tree; True when all are clean."""
        clean = True
        for t in ("match.py", "reloccheck.py", "manifest.py verify -s"):
            rc, out = await cmd(f"python3 tools/{t}", timeout=1800)
            clean &= rc == 0
            bad = [l[:220] for l in out.splitlines() if re.match(r"DIFF|BAD|LAYOUT|LINT|Traceback", l)]
            print(t, "|", *(bad[:12] or [l for l in out.splitlines() if re.search(r"differ|bad in", l)][-1:] or ["NO RESULT: " + out[-300:]]), sep="\n  ")
        return clean

    async def land(self):
        """Verify, wait for CI, take the PR out of draft, merge it, sync the main checkout. Review the PR's diff first."""
        if self.unshipped or self.failed:
            raise RuntimeError(f"unshipped {sorted(self.unshipped)}, failed {self.failed}")
        if not await self.verify():
            raise RuntimeError("whole-tree checks are not clean")
        pr = await self.pr()
        rc, out = await cmd(f"gh pr checks {pr} -R {REPO} --watch --interval 15", timeout=3000)
        if rc:
            raise RuntimeError(f"CI on #{pr}:\n{out[-600:]}")
        if await must(f"gh pr view {pr} -R {REPO} --json isDraft,state -q '.isDraft and .state == \"OPEN\"'") == "true":  # Alfred may have merged it
            await must(f"gh pr ready {pr} -R {REPO}")
        for i in range(60):
            if await must(f"gh pr view {pr} -R {REPO} --json state -q .state") == "MERGED":
                break
            if await must(f"gh pr view {pr} -R {REPO} --json mergeStateStatus -q .mergeStateStatus") == "DIRTY":
                raise RuntimeError(f"#{pr} conflicts with main: merge origin/main in the ship tree, push, land again")
            if i == 8:  # Alfred has had two minutes; the user (12-23): merge it yourself once reviewed
                head = await must("git rev-parse HEAD")
                rc, out = await cmd(f"gh pr merge {pr} -R {REPO} --squash --match-head-commit {head}", timeout=120)
                print("merged by us:" if rc == 0 else "merge refused:", out[-200:])
            await asyncio.sleep(15)
        else:
            raise RuntimeError(f"#{pr} did not merge in 15 min; read Alfred's comment on it")
        await asyncio.sleep(20)
        print(f"#{pr} merged")
        rc, out = await cmd(f"{GIT} pull -q --ff-only && {PIN} && {{ ! command -v codegraph >/dev/null || codegraph sync -q; }}", MAIN)
        print("main checkout:", "synced" if rc == 0 else "NOT synced: " + out[-200:])
        print(await must("python3 tools/progress.py | sed -n 1p"))
