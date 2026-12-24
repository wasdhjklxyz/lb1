# These rows score low, and that says little
Unlike what is said above, your rows are under 85%, some near 20%. They are short (1000 B or less) and only an old, weak model has worked on them, so its notes are hints, not verdicts: "register allocation differs" was its word for "I did not find the source". On a short function one value in another register costs 40 points, and the source is often one idea away. What changes for you:

1. Start with `python3 {SCRATCH}/tools/lb.py row 0xADDR` (the whole original, callers, twin), then `lb.py puzzle` for ours. Read the original from top to bottom and write down for yourself, before you edit: where each parameter comes from, which value lives in which register and for how long, what is read from memory twice, and where each branch goes and which code it shares.
   If `puzzle` shows what random edits did, that is your best clue: a one-line edit that lifts a row from 46 to 97 says exactly where our source is wrong, even when the edit itself is nonsense.
2. Fix in this order, because each one changes everything after it:
   - **the entry**: the original loads a parameter with `mov eax, [esp+4]` and ours has it in a register: our function is `static` with its callers in the file; the original is not `static`, or its caller sits elsewhere. The other way round: it is `static`, and needs its real caller in the file or an `Unk_InlineUser_<addr8>`. Also 16-bit or 8-bit parameters, and a return type (`i32`, `bool`, `u8`, `void`).
   - **the shape**: the same blocks in the same order; early `return` or one tail; an inlined helper with its own null test; a loop that counts down or steps a pointer.
   - **lifetimes**: a value the original loads twice is written twice in the source; one it keeps is a local. Loads before a branch belong to a local declared before it. A constant kept in a register is used several times, often through a local.
   - then the single spots, as above.
3. If the body is another shape, write it anew from the original. Do not patch it spot by spot.
4. The limit is 8 `spell.py` calls that bring nothing, not 5. A row at 95 or better has the limits from above.
