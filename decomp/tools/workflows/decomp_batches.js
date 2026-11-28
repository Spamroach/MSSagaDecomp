export const meta = {
  name: 'mssaga-decomp-scheduled',
  description: 'Decompile the next batches of MS Saga overlay functions to byte-matching C (one agent per batch, one fresh-eyes retry)',
  phases: [
    { title: 'Decompile', detail: 'one agent per batch from tools/next_batches.py' },
    { title: 'Retry', detail: 'a fresh agent per batch for the functions that did not match or merge' },
    { title: 'Escalate', detail: 'three agents with different methods per function that still does not match' },
  ],
}
const FN = { type: 'object', properties: {
  name: { type: 'string' }, status: { type: 'string', enum: ['merges', 'matches_but_conflicts', 'nonmatching', 'skipped'] },
  file: { type: 'string' }, notes: { type: 'string' } },
  required: ['name', 'status', 'file', 'notes'] }
const RESULT = { type: 'object', properties: {
  functions: { type: 'array', items: FN }, problems: { type: 'string' } },
  required: ['functions', 'problems'] }

const common = (m, id) => `You are working on a byte-matching decompilation of the PS2 game MS Saga: A New Dawn: C that the original compiler and assembler turn back into the original bytes.
Working directory: C:\\Users\\chase\\Desktop\\MSSagaRecomp\\decomp (run every command from there; use \`py -3\` for Python; the Bash tool is Git Bash).
First read README.md in that directory completely (toolchain, tools, staging-file format, rules, matching tips, "How a staging file is checked and merged", "Overlay modules"). You work on the overlay module "${m}": every tool call needs \`--module ${m}\`.
Already decompiled code is your reference for style, types and real prototypes: src/game.c + include/game_decls.h (engine), ovl/title, ovl/sub, ovl/emov, ovl/staff (complete), and the merged part of ovl/${m}/src/${m}.c + ovl/${m}/include/${m}_decls.h. Before declaring a struct, global or prototype, look it up there and in the other staging files (grep -r in ovl/${m}/work/) and use the same text; refine a shared struct only by turning pad/unk fields into real ones.

Rules:
- Write only inside ovl/${m}/work/${id}/ (staging files, nonmatching/, scratch/). Do not edit src/, include/, tools/, config/, asm/, any ovl/*/src or ovl/*/include, or other batches' files. Do not run tools/merge.py or git; tools/trymerge.py is safe. Do not run tools/check.py without --stage. Do not delete anything under build/. Never touch a running game process.
- Plain readable C: meaningful names, real types, a one-line comment per function. No inline asm, no \`register ... __asm__("$n")\` pinning, no \`__asm__("")\` barriers, no .word data: a function that only matches with such tricks counts as nonmatching (say so in the notes).
- Write source files with your file-writing tool, never through a shell heredoc (backslashes get mangled).
- No fake results: "merges" means \`py -3 tools/check.py --module ${m} --stage <file>\` prints MATCH and \`py -3 tools/trymerge.py --module ${m} <file>\` reports it merged.`

const prompt = ({ mod: m, id }) => `${common(m, id)}

Your batch is ${id}: ovl/${m}/sched/${id}.txt lists its functions, one per line: NAME 0xADDR SIZE KIND [existing file].
- KIND new: nothing exists yet. Read ovl/${m}/asm/nonmatchings/${m}/NAME.s, get a draft with \`py -3 tools/m2c.py --module ${m} NAME\`, write ovl/${m}/work/${id}/NAME.c and iterate with \`py -3 tools/check.py --module ${m} --stage ovl/${m}/work/${id}/NAME.c --diff\` until it prints MATCH.
- KIND retry: the listed file is an earlier draft that does not match (its top comment says what differed). Copy it to ovl/${m}/work/${id}/NAME.c and take a fresh approach to the differences.
- KIND fix: the listed file matches the original on its own, or is a copy ported from another module, but it could not be merged: usually it declares a shared struct, global or prototype differently from ovl/${m}/include/${m}_decls.h, or (ported copies) a constant or a callee differs in this module. Copy it to ovl/${m}/work/${id}/NAME.c, run trymerge on it to see the reason, and adapt it to the merged declarations.
For every function the goal is the same: ovl/${m}/work/${id}/NAME.c that matches and that trymerge merges. Spend real effort on matching (types and signedness, statement order, chained assignments, temporaries, if/else vs early return, loop forms, struct vs separate globals, callee return types; small permutation scripts in scratch/). Up to about 25 attempts per function. If one still does not match, leave the closest version in ovl/${m}/work/${id}/nonmatching/NAME.c with a top comment saying exactly what differs.
At the end run \`py -3 tools/trymerge.py --module ${m} ovl/${m}/work/${id}/*.c\` and fix what it reports for your files.

Report every function of the batch: status (merges / matches_but_conflicts / nonmatching / skipped), the file path, and a short note (what the function does; what still differs or conflicts). In problems, list wrong shared declarations or tool problems you met.`

const retryPrompt = ({ mod: m, id }, misses) => `${common(m, id)}

Another agent already worked on batch ${id} and these functions are not done. Take a fresh approach:
${misses.map(f => `- ${f.name} (${f.status}, ${f.file}): ${f.notes}`).join('\n')}

For "nonmatching": start from the draft, iterate with \`py -3 tools/check.py --module ${m} --stage <file> --diff\`, and try what the notes say was not tried (other control-flow shapes, struct vs separate globals, widths/signedness, temporaries, statement-order permutations scripted in scratch/; \`-dl -dg\` compiler dumps for register-allocation puzzles). For a draft that is within a few dozen instructions, also start \`py -3 tools/permute.py --module ${m} <draft> --time 900 -j 4\` in the background and look at what its improved variants changed (README.md describes it). Up to about 40 attempts each. When it matches, save it as ovl/${m}/work/${id}/NAME.c and delete the nonmatching copy.
For "matches_but_conflicts": run \`py -3 tools/trymerge.py --module ${m} <file>\`, read the reason, and adapt the file to the merged declarations (or refine a shared struct compatibly) until trymerge merges it.

Report every function above with its final status, file and notes; problems as before.`

// Escalation: a function that two agents could not match gets three more, each with a different method,
// working independently at the highest effort. Each writes into its own directory; any success counts.
const STRATEGIES = [
  { key: 'alloc', text: `Method: register allocation and scheduling analysis. Run \`py -3 tools/check.py --module MOD --stage <file> --dump\`: it keeps gcc's RTL dumps (build/dump/<pid>/). Read .lreg (reference counts, live lengths, "Register N used M times across K insns") and .greg (allocation order, which hard register each pseudo got) for the pseudos behind the differing instructions, work out which pseudo must rank higher or live shorter to get the original registers, and change the source to produce exactly that (one more or one fewer use, a temporary, moving a declaration's first use, splitting a variable in two, merging two, changing a type's width). For ordering differences read .sched/.sched2 and .loop. Reason from the dumps; do not guess blindly.` },
  { key: 'rewrite', text: `Method: rewrite from the assembly. Ignore how the earlier drafts are structured. Read the original asm top to bottom and derive the source again: the stack frame (locals, their sizes and order), which values live in saved registers and in what order they were assigned (s0 first = usually the first-declared or most-used variable), the exact shape of every branch (which arm falls through, branch-likely = code hoisted from the target), loop forms (do/while vs for vs while, counting up or down), switch vs if-chain, where structs are copied whole. Then write C that has that shape, choosing different decompositions than the drafts did (different struct layouts, pointer vs index, macros vs inline expressions, signedness).` },
  { key: 'search', text: `Method: large scripted search. Write a script in your scratch directory that generates many variants of the closest draft and scores each with \`py -3 tools/check.py --module MOD --stage <variant>\` (the DIFF line now prints "N of M instruction words differ in place" and the sizes): permutations of independent statements and of declaration order, chained vs separate assignments, temporaries introduced or removed, operand order of commutative expressions, signed/unsigned and width variants of locals and parameters, if/else arm swaps with negated conditions, early return vs fall-through, loop forms. Run it in parallel workers (each with its own variant file name), keep the best scorers, and combine the changes that help. Hundreds of variants is the expected scale; then hand-finish from the best one. Also run the automated permuter on the closest draft, in the background while you work: \`py -3 tools/permute.py --module MOD <your copy of the draft> --time 1500 -j 6\` (see README.md; its improved variants appear in build/permuter/MOD_<NAME>/output-<score>-<n>/ with a diff.txt). Take the ideas of its best variants into your own search, and rerun it from your improved draft.` },
]
const ESC = { type: 'object', properties: { matched: { type: 'boolean' }, file: { type: 'string' }, notes: { type: 'string' } }, required: ['matched', 'file', 'notes'] }
const escalatePrompt = ({ mod: m, id }, f, s) => `${common(m, id)}

One function has resisted two agents: ${f.name} (batch ${id}). Their closest draft: ${f.file}. Their notes: ${f.notes}

${s.text.replaceAll('MOD', m)}

Work only in ovl/${m}/work/${id}/esc_${s.key}/ (create it; put scratch files in ovl/${m}/work/${id}/esc_${s.key}/scratch/). Two other agents are attacking the same function with other methods in sibling directories: do not read or touch their directories. Your result file is ovl/${m}/work/${id}/esc_${s.key}/${f.name}.c. This is the hardest tier: take the time it needs (dozens of careful iterations, not a handful), and keep a short log of what you tried and learned in ovl/${m}/work/${id}/esc_${s.key}/LOG.md so the knowledge survives if it still does not match.
Success means: \`py -3 tools/check.py --module ${m} --stage ovl/${m}/work/${id}/esc_${s.key}/${f.name}.c\` prints MATCH and \`py -3 tools/trymerge.py --module ${m}\` on that file reports it merged, in plain C under the rules above. If it does not match in the end, rename your best version to ovl/${m}/work/${id}/esc_${s.key}/${f.name}.c.txt (so it is not picked up as a staging file) and describe precisely what still differs.

Return matched (true only on success as defined), the file path, and notes: the insight that solved it, or what still differs and what you ruled out.`

const items = args.items
const results = await pipeline(
  items,
  (it) => agent(prompt(it), { label: `decomp:${it.mod}:${it.id}`, phase: 'Decompile', schema: RESULT }),
  (first, it) => {
    if (!first) return null
    const misses = first.functions.filter(f => f.status === 'nonmatching' || f.status === 'matches_but_conflicts')
    if (misses.length === 0) return { it, first, retry: null }
    return agent(retryPrompt(it, misses), { label: `retry:${it.mod}:${it.id}`, phase: 'Retry', schema: RESULT })
      .then(retry => ({ it, first, retry }))
  },
  async (r, it) => {
    if (!r) return null
    const last = {}
    for (const f of r.first.functions) last[f.name] = f
    if (r.retry) for (const f of r.retry.functions) last[f.name] = f
    const hard = Object.values(last).filter(f => f.status === 'nonmatching')
    if (hard.length === 0) return { ...r, esc: [] }
    const esc = await parallel(hard.flatMap(f => STRATEGIES.map(s => () =>
      agent(escalatePrompt(it, f, s), { label: `esc:${s.key}:${it.mod}:${f.name}`, phase: 'Escalate', schema: ESC, effort: 'xhigh' })
        .then(res => res ? { name: f.name, strategy: s.key, ...res } : null))))
    return { ...r, esc: esc.filter(Boolean) }
  },
)
const done = results.filter(Boolean)
const final = {}
for (const r of done) {
  for (const f of r.first.functions) final[r.it.mod + ':' + f.name] = { mod: r.it.mod, batch: r.it.id, ...f }
  if (r.retry) for (const f of r.retry.functions) final[r.it.mod + ':' + f.name] = { mod: r.it.mod, batch: r.it.id, ...f, retried: true }
  for (const e of r.esc || []) {
    const k = r.it.mod + ':' + e.name
    if (e.matched) final[k] = { ...final[k], status: 'merges', file: e.file, notes: `[escalation ${e.strategy}] ${e.notes}`, escalated: true }
    else if (final[k] && final[k].status !== 'merges') final[k].notes += ` | [${e.strategy}] ${e.notes.slice(0, 200)}`
  }
}
const fns = Object.values(final)
const count = s => fns.filter(f => f.status === s).length
log(`${count('merges')} merge, ${count('matches_but_conflicts')} conflict, ${count('nonmatching')} nonmatching, ${count('skipped')} skipped; ${items.length - done.length} of ${items.length} batches did not finish`)
return {
  counts: { merges: count('merges'), conflicts: count('matches_but_conflicts'), nonmatching: count('nonmatching'), skipped: count('skipped') },
  unfinished_batches: items.filter(it => !done.find(r => r.it.id === it.id)),
  not_done: fns.filter(f => f.status !== 'merges').map(f => ({ mod: f.mod, batch: f.batch, name: f.name, status: f.status, notes: f.notes.slice(0, 300) })),
  problems: done.flatMap(r => [r.first.problems, r.retry?.problems].filter(Boolean).map(t => `${r.it.mod}:${r.it.id}: ${t.slice(0, 600)}`)),
}
