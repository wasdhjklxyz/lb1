// The demo on how.html. Every listing is what VC8 (Visual C++ 2005 SP1) made of
// the source above it with the project's flags (/O2 /Oy /GS /EHsc /MT /Gd /Gy).
// The functions were written for this page: none is from the game. ?? is an
// address the linker fills in.
(function () {
  "use strict";
  const $ = (s, el = document) => el.querySelector(s);
  const esc = s => s.replace(/[&<>]/g, c => ({ "&": "&amp;", "<": "&lt;", ">": "&gt;" }[c]));

  const RET = ["c3", "ret"];
  const ARG = ["8b 44 24 04", "mov eax, dword ptr [esp+4]"];
  const FLD = ["d9 44 24 04", "fld dword ptr [esp+4]"];
  const FSTP = ["d9 5c 24 04", "fstp dword ptr [esp+4]"];

  // on a phone the nav is a strip that scrolls sideways: bring this page's link into it
  const nav = $(".top nav");
  nav.scrollLeft = $(".on", nav).offsetLeft - nav.offsetLeft - 24;

  const LEVELS = [
    {
      tab: "The type",
      knobs: [["x is", "type", ["unsigned int", "int"]], ["divide by", "expr", ["x >> 3", "x / 8"]]],
      start: { type: "int", expr: "x >> 3" },
      target: { type: "int", expr: "x / 8" },
      src: p => `int Eighth(${p.type} x)\n{\n    return ${p.expr};\n}`,
      asm: p => p.type !== "int" ? [ARG, ["c1 e8 03", "shr eax, 3"], RET]
        : p.expr === "x >> 3" ? [ARG, ["c1 f8 03", "sar eax, 3"], RET]
        : [ARG, ["99", "cdq"], ["83 e2 07", "and edx, 7"], ["03 c2", "add eax, edx"], ["c1 f8 03", "sar eax, 3"], RET],
      hint: "The target does something to eax before it shifts.",
      lesson: "Signed division has to round towards zero, so the compiler fixes negative numbers up (cdq, and, add) before it shifts. The target has that fix-up: x is signed, and the source divides. Make x unsigned and both spellings give the same three instructions, so there either one would be a match.",
    },
    {
      tab: "One letter",
      knobs: [["the source says", "expr", ["v / 10.0f", "v * 0.1", "v * 0.1f"]]],
      start: { expr: "v / 10.0f" },
      target: { expr: "v * 0.1f" },
      src: p => `float Shrink(float v)\n{\n    return ${p.expr};\n}`,
      asm: p => [FLD,
        p.expr === "v / 10.0f" ? ["dc 35 ?? ?? ?? ??", "fdiv qword ptr [10.0]"]
          : ["dc 0d ?? ?? ?? ??", "fmul qword ptr [" + (p.expr === "v * 0.1" ? "0.1" : "0.100000001490116") + "]"],
        FSTP, FLD, RET],
      hint: "Two of these differ only in the number they load.",
      lesson: "0.1 and 0.1f are different numbers: the nearest float to a tenth is not the nearest double. The instructions and their bytes are identical, only the constant they point at differs, which is why the checker compares constants too.",
    },
    {
      tab: "The order",
      knobs: [["stunned is", "type", ["int", "unsigned char"]], ["test first", "first", ["stunned", "hp"]]],
      start: { type: "int", first: "stunned" },
      target: { type: "unsigned char", first: "hp" },
      src: p => `struct Hero\n{\n    int hp;\n    ${p.type} stunned;\n};\n\nint CanSwing(Hero *h)\n{\n    return ${p.first === "hp" ? "h->hp > 0 && !h->stunned" : "!h->stunned && h->hp > 0"};\n}`,
      asm: p => {
        const hp = ["83 38 00", "cmp dword ptr [eax], 0"];
        const stunned = p.type === "int" ? ["83 78 04 00", "cmp dword ptr [eax+4], 0"] : ["80 78 04 00", "cmp byte ptr [eax+4], 0"];
        const tests = p.first === "hp" ? [hp, ["7e 0c", "jle 0x15"], stunned, ["75 06", "jne 0x15"]]
          : [stunned, ["75 0b", "jne 0x15"], hp, ["7e 06", "jle 0x15"]];
        return [ARG, ...tests, ["b8 01 00 00 00", "mov eax, 1"], RET, ["33 c0", "xor eax, eax"], RET];
      },
      hint: "Which field is compared first, and how wide is the other one?",
      lesson: "A player could never tell the two orders apart, but the compiler tests them in the order they were written. And cmp byte ptr says the second field is one byte wide: matching a function also recovers what its data looks like.",
    },
  ];

  const same = (a, b) => a[0] === b[0] && a[1] === b[1];
  // which rows of each listing are part of their longest common subsequence
  function common(a, b) {
    const len = Array.from({ length: a.length + 1 }, () => new Array(b.length + 1).fill(0));
    for (let i = a.length - 1; i >= 0; i--) for (let j = b.length - 1; j >= 0; j--)
      len[i][j] = same(a[i], b[j]) ? len[i + 1][j + 1] + 1 : Math.max(len[i + 1][j], len[i][j + 1]);
    const inA = new Set(), inB = new Set();
    for (let i = 0, j = 0; i < a.length && j < b.length;) {
      if (same(a[i], b[j])) { inA.add(i++); inB.add(j++); }
      else if (len[i + 1][j] >= len[i][j + 1]) i++;
      else j++;
    }
    return [inA, inB];
  }
  const listing = (rows, keep) => rows.map(([bytes, text], i) =>
    `<li${keep.has(i) ? "" : ' class="diff"'}><code class="bytes">${bytes}</code><code>${esc(text)}</code></li>`).join("");

  const picks = LEVELS.map(l => ({ ...l.start }));
  const solved = new Set();
  let level = 0;

  function draw() {
    const L = LEVELS[level], p = picks[level], target = L.asm(L.target), yours = L.asm(p);
    const [inT, inY] = common(target, yours);
    const match = target.length === yours.length && inT.size === target.length;
    if (match) solved.add(level);
    $("#levels").querySelectorAll("button").forEach((b, i) => {
      b.setAttribute("aria-selected", i === level);
      b.classList.toggle("done", solved.has(i));
    });
    $("#knobs").querySelectorAll("button").forEach(b => b.setAttribute("aria-pressed", p[b.dataset.k] === b.dataset.v));
    $("#src").textContent = L.src(p);
    $("#target").innerHTML = listing(target, inT);
    $("#yours").innerHTML = listing(yours, inY);
    const pct = Math.floor(100 * inT.size / Math.max(target.length, yours.length));
    $("#verdict").className = match ? "verdict ok" : "verdict";
    $("#verdict").innerHTML = match ? "<b>Matched.</b> " + esc(L.lesson) +
      (level < LEVELS.length - 1 ? ' <button type="button" id="next-level">Next puzzle →</button>' : "")
      : `<b>${pct}% of the instructions match.</b> ${esc(L.hint)}`;
  }

  function open(i) {
    level = i;
    $("#knobs").innerHTML = LEVELS[i].knobs.map(([label, key, options]) =>
      `<div class="knob" role="group" aria-label="${label}"><span>${label}</span>` +
      options.map(v => `<button type="button" data-k="${key}" data-v="${esc(v)}">${esc(v)}</button>`).join("") + "</div>").join("");
    draw();
  }

  $("#levels").innerHTML = LEVELS.map((l, i) => `<button type="button" role="tab" data-i="${i}">${i + 1}. ${l.tab}</button>`).join("");
  $("#demo").addEventListener("click", e => {
    const b = e.target.closest("button");
    if (!b) return;
    if (b.dataset.i) open(+b.dataset.i);
    else if (b.id === "next-level") open(level + 1);
    else if (b.dataset.k) { picks[level][b.dataset.k] = b.dataset.v; draw(); }
  });
  open(0);
})();
