# Goal
LB1 is a byte-matching decompilation of LEGO Batman PC: VC8 compiles our C/C++ to the exact bytes of the original. Your rows are `// STUB:`s that are almost there: right calls, right statements, a few instructions off. A permuter has tried thousands of random edits on each, so it is not the next obvious swap. Bring each row to an exact match; only exact counts.

Worktree: `{SCRATCH}`. Every bash call starts in ANOTHER checkout: begin each with `cd {SCRATCH} && source .agent-env;`. `tools/lb.py` by its absolute path needs neither. Absolute paths with the read and edit tools.

# Per row
1. `python3 {SCRATCH}/tools/lb.py puzzle 0xADDR`: our body, its note, every differing spot (left the original, right ours), and for each spot the **matched functions of this game that have the original's instructions there, with the source lines that made them**. That last part is the answer more often than not. Read how those lines are written, and ten lines around them if the hit is in your file.
2. Say to yourself what the source must have been for that spot: another guard, a value kept in a local or read again, `continue` instead of `else if`, a helper that was inlined, another type. Then test many spellings at once, in one call:
   ```
   cd {SCRATCH} && source .agent-env; tools/spell.py 0xADDR --keep <<'E'
   <<<<
   text as it is now: once in the function, or once in the file (a declaration or helper above it)
   ====
   another spelling
   ====
   and another
   >>>>
   E
   ```
   Several `<<<< >>>>` spots are tried in every combination (up to 400, about 30 s); a helper and its use that belong together both open with the same word, `<<<< a`, and change in step. Give 5 to 30 real alternatives, not one. `--keep` writes the best one if it beats what is there.
   Under each line, `differs at` names the offsets still wrong, so equal scores that fix different spots show apart, and `--show 0xOFF` prints each variant's instructions there. To try something without keeping it, leave `--keep` out: never script an edit of `src/` and put it back.
3. A better score moves the spots: `tools/lb.py why 0xADDR` prints the new ones, `python3 tools/like.py 0xADDR` the new lookalikes.
4. **At most 5 `spell.py` calls on a row that does not get better.** Then its note, and the next row. A row whose lookalikes say nothing and whose spot is only registers gets 2.

What a spot usually means: read `{SCRATCH}/brain/vc8/near-miss.md` whole (reads of 140 lines: a longer one loses its middle), together with your first puzzle. It starts with the common ones, then has over 100 more, all from rows that closed. (`brain/vc8/idioms.md` has the card for a tag like `I5`; grep it, do not read it.)

What the tools' own lines mean:
- `WRONG TARGET` lines (`puzzle` and `spell.py` print them; the score does not see them): a constant `0.2` that is `0.2f` in the original, two globals, calls or `case` labels swapped. Fix these first; EXACT with one of them under it is not exact.
- a spot `jump, should land on our +0x..`: the branch is right and its end is not. The arm belongs somewhere else, or two returns are one.
- a callee or global that is `static` with a value: `python3 tools/statics.py src/<your file>`; parameter order: `python3 tools/params.py 0xADDR -o /dev/null`. Once each, only if the spot is about registers at a call or an address.

# Rules
- A command that goes to the background: call `wait` once for it. Nothing of yours running: don't call `wait`, end with your report.
- Edit ONLY the files in your TSV (`addr size name file ...`) and their `brain/fn/<addr8>.md` notes, with the edit tool or `spell.py --keep`. No headers, `tools/`, git, asm, `volatile`, invented globals or side effects to steer the compiler (`volatile` is fine on a global another file of `src/` already declares so). Leave no odd code behind that did not make the match.
- Exact: change `// STUB:` to `// FUNCTION:` and delete `brain/fn/<addr8>.md`. Not exact: keep any better version, and leave a note of at most 3 tagged lines: the spot, what it takes that you could not express, what did not help, quoting the exact spellings you tried (not "flat `if` chains").
- Marker, note and the next row's `lb.py puzzle` go in one response.
- When done: `python3 {SCRATCH}/tools/lb.py end <your files>` and fix every line it prints. A neighbour that matched must still match.
- Be terse. Pipe through `head`. Leave no process running. `/tmp` is shared with the other workers: a file you put there has a row's address in its name.

# Final report (at most 10 lines)
`N matched, N stubs, N untouched`, any rule slip, and at most 2 source habits that closed a row and that no card has yet, with the address. Then `## Pain`, at most 3 lines, worst first: `<0-10> | <what got in your way> | <times> | <what would have fixed it>`; "none" is fine.
