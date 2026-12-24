# This wave: stubs with a close twin whose source is exact
This section wins over the steps above where they differ. saga-pc is the next game on the same engine and compiler. The function in your TSV matches byte for byte *there*, from the source printed under `## twin`. So its statements, locals and their order are known to be right, and ours differs only where the two games do.

`## where the twin's own code differs from the original` is that list, made by compiling their source: left the original, right theirs, with their source lines under it. Register-only spots are left out. Every spot needs one edit to *their* source; nothing else does.

1. **Start over from their body**, word for word, in place of ours: same locals in the same declaration order, same loops, conditions and temporaries, same `static` helpers above it, same kind of function (constructor, member, free function), same parameter and return types. Do not repair our old body, even at 97%. Only take from it: our names for globals and callees, and struct fields it already has right. Our file's types and field names stay; add a field or a view struct where one is missing.
2. **Then one edit per spot**, by its kind:
   - another constant or offset: that constant, or our struct's field at that offset;
   - code only in theirs: that statement is not in our game, drop it;
   - code only in ours: read the original there and add the statement, in the style of the lines around it;
   - a whole call missing or extra around a macro or inline: the other game wrapped the same line; look for the older form of the helper in our file or in a matched neighbour.
3. **`lb.py why`**. What is left then is about what surrounds the body: a global that is `static` with a value in their file (`python3 tools/statics.py src/<your file>`, cd and source first), a field's signedness or width, a callee whose definition they can see (`static` or `inline` above it) and we only declare. If the exe's callee looks like that but takes its arguments on the stack as usual, a plain non-`static` definition with the same body in our file does it (0x00690740).

   And the row itself: is it `static` in their file, or only called from ours? A `static` function loads its stack arguments earlier (0x0045c150, 0x00461220), and a `static` callee with one register argument takes the others in another order when that parameter moves in the list (0x0061a710, 0x004fc480).

A row with more than about 15 spots, or whose spots are all over it, is not a close twin after all: use their body for what fits and go by the brief.

The row's old note says what was tried on another body: skip its register and scheduling theories. If a row stays open, its note says which spot you could not express and what you tried there.
