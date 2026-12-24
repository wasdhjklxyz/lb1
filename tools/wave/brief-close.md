# This wave: stubs much like a function we can read
This section wins over the steps above where they differ. Every row has at least one of these in its `lb.py row`; take the first that applies.

1. **`## matched functions of ours with nearly the same code`**: that source is exact in this very game. Write our function as a copy of it, with this one's callees, globals and constants. At 1.00 alike nothing else differs; if it still doesn't match, what surrounds it does: `static` or not, the callee's convention, the type of a parameter.
2. **`## twin`, "exact in their game"**: the statements, locals and their order are known to be right. Start over from their body word for word (our names for globals and callees, our struct fields), not from our old one, even at 97%. Then one edit per spot of `## where the twin's own code differs from the original` (left the original, right theirs): another constant or field; a statement only theirs has, drop it; code only the original has, read it there and add it in the style around it.
3. **`## twin`, "NOT exact in their game either"**: their source has the right statements but one spelling is wrong, and their spot list shows which. Compare it with ours first:
   - ours differs in more places than theirs: take their body, then only their remaining spots are left;
   - the same spots: that is the known puzzle. Look at what that spot is (`tools/lb.py why`), try the two or three spellings that `brain/vc8/` or `ref/saga-pc/docs/compiler/` name for it, and go to the free tools below. No fourth idea? Leave it, note the spot, next row.

**Free tools, before any round of guessing** on a register, order or x87 spot (they try every variant and print what matched; you write it into the file. Never `--apply`: that is the driver's):
- `python3 tools/params.py 0xADDR -o /dev/null`: every order of its parameters, `static` or not. Only for functions that just our file calls.
- `python3 tools/statics.py src/<your file>`: the globals it names as defined or `static`.

The row's old note says what was tried on another body: skip its register and scheduling theories. If a row stays open, its note names the spot you could not express and what you tried there.
