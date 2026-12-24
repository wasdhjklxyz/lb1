# This wave: rows whose saga-pc source is already exact
This section wins over the steps above where they differ. Compiled in its own file, the saga-pc function named in your TSV gives our original's exact bytes (checked by script, relocations masked). So the statements are known to be right, and what differs is what we changed around them. Do not hunt for a new shape of the body: make ours the same as theirs, in this order.

1. **Body word for word** from `ref/saga-pc/<file>`: same locals in the same declaration order, same loops, conditions and temporaries. Only names change. Not our earlier rewrite of it, even if that scores 97%.
2. **Same kind of function.** A constructor is a constructor, not an `Init()` that returns `this`; a free function is not a call to an inline member; same parameter types, same `static`/`extern "C"`, same return type.
3. **Same helpers.** Everything small the body calls, copied with it, `static`/`inline` as they have it, defined above the row in the same order.
4. **Globals as they define them.** Look up each global of the body in their file. Theirs is `static T x = 0;` and ours says `extern`: make ours `static T x = 0;` with its `// GLOBAL:` line, and delete the file's other `extern`s of it. VC8 orders loads and stores around a `static` differently; this alone closed 0x005233f0 (96.7%, eight earlier tries) and, with 1 and 2, 0x00522720 and 0x0051e8b0.
5. **Same types** of the fields the body touches: signedness, width, bitfield or mask, array or separate members, pointer or offset arithmetic.

`python3 tools/statics.py src/<your file>` (cd and source first) does step 4 by itself for every stub of the file: it prints the globals to make `static` and any function that would break. Run it once the body and the kind of function are theirs.

The row's old note says what was tried on another body: skip its register and scheduling theories. If all five are the same as theirs and it still differs, say in the note which one you could not copy and why; that is worth more than another round.
