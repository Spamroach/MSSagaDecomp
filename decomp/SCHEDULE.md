# Scheduled decompilation run - runbook

A scheduled task starts a fresh session every 2 hours and follows this file. One run = verify, merge what is
staged, port between modules, decompile the next batches with a workflow, merge again, record progress.
Background: `../NOTES.md` item 45 (history, tool behaviour, pitfalls) and `README.md` (rules and tools).
Run every command from `decomp/` with `py -3`.

## Hard rules
- Verification is the only truth: `py -3 tools/check.py [--module M]` must print `OK: ...` for the main
  executable and all 8 overlays (`staff title emov sub sento bmap fmap tmap`). Never weaken `tools/check.py`,
  `tools/merge.py` or `tools/shortloop.py` to make something pass. If a module that was OK no longer verifies
  and the cause is not obvious and local, stop and report; do not "repair" by reverting other people's work.
- Git: the user asked (2026-11-28) for each run to commit and push its verified progress to
  `origin` (`github.com/Spamroach/MSSagaDecomp`, branch `main`). Do it only in step 6b, only after
  `tools/cycle.py` exited 0 with every row `OK`, and only this way. Never force-push, amend or
  reset (the one rebase allowed is the pull in step 6b); never `git add -f` an ignored file; never put
  the user's real name or email in a commit.
- New code: plain C. No inline asm, no `register ... __asm__("$n")` pinning, no `__asm__("")` barriers.
  (Some functions in `ovl/bmap/src/bmap.c` written by another tool use them; leave those, do not add more.)
- Never run two merges of the same module at the same time, and never run `tools/merge.py` while workflow
  agents are working (they use `tools/trymerge.py`, which is safe). Never delete `build/stage_tmp` or
  `build/try` while agents run.
- Do not touch the game, the recomp build (`../recomp`), or any running game process. No screen capture.
- If a usage limit stops the agents, finish the bookkeeping steps (merge, cycle, notes, lock) and end the run.

## Steps
1. **Lock.** If `build/schedule.lock` exists and is younger than 4 hours, another run is still working:
   say so and end the run without doing anything. Otherwise write the current time into it.
2. **Verify and collect.** `py -3 tools/cycle.py` merges every staging file that matches and merges, ports
   decompiled functions into the modules that share the code (repeats while it helps), verifies everything
   and writes `PROGRESS.md`. It must end with every row `OK`. (It can take 30+ minutes: bmap, sento, fmap and
   tmap are large. Run it in the background and wait for it.)
3. **Pick work.** `py -3 tools/next_batches.py --limit 40` prints what is left per module and, on its last
   line, the JSON list of the next batches (`[{"mod": "sento", "id": "q0012"}, ...]`). It creates
   `ovl/MOD/sched/<id>.txt` and `ovl/MOD/work/<id>/` for each. If the list is empty, the overlays are done:
   go to step 6 and say so.
4. **Decompile.** Run the Workflow tool with `scriptPath` = the absolute path of
   `tools/workflows/decomp_batches.js` and `args` = `{"items": <that JSON list>}`. The user asked for this
   multi-agent workflow on a schedule; it is the standing instruction for these runs. Wait for it to finish.
5. **Merge and verify again.** `py -3 tools/cycle.py` once more. Every row must be `OK`.
5b. **Fix wrong shared declarations.** Agents may not edit merged code, so a function whose real prototype
   or struct contradicts a caller's guess that was merged earlier stays blocked ("matches_but_conflicts",
   and the `problems` entries that name a wrong declaration). After the cycle, start ONE agent (Agent tool,
   general-purpose; never two at once, and not while a workflow or a merge runs) that is allowed to edit
   `ovl/*/src/*.c`, `ovl/*/include/*_decls.h`, `src/game.c` and `include/game_decls.h`. Give it the
   `not_done` and `problems` lists from the workflow result and this brief: for each reported wrong
   declaration, correct the merged definition/prototype/struct and every merged use of it (the same wrong
   guess is often in several modules' headers: fix all of them), remove casts that only existed to work
   around it, and run `py -3 tools/check.py [--module M]` after every edit - it must stay OK, otherwise
   undo that edit; then merge the blocked staging files with `py -3 tools/merge.py --module M <file>`.
   Plain C only, no asm tricks, no git. When it is done, run `py -3 tools/cycle.py` once more.
   Also give it the entries in `HANDOFF.md` addressed to the owner of a module that is not claimed by
   someone else (they are Claude's to fix), and have it delete each entry it has dealt with.
   Reports from earlier runs that nobody acted on yet are in `build/pending_problems.json`: include them in
   the brief and delete the file once the agent has dealt with them. If you cannot run this step (usage
   limit), write this run's `not_done` and `problems` into that file instead (append, keep it valid JSON).
5c. **Accept hold-outs.** The user decided (2026-12-05) that byte-matching must not block the port: a
   function that still differs after one hard attempt (it went through the workflow's Escalate stage and
   came back in `not_done`) is kept as readable C that does not match. For each such function run
   `py -3 tools/accept.py --module M NAME [best draft]` (pick the draft with the fewest differing words;
   plain C only, it must build). It is copied to `ovl/M/nonmatching/`, listed in `config/nonmatching.txt`,
   left as `INCLUDE_ASM` in the unit (so `check.py` still proves every merged byte), no longer handed out
   by `next_batches.py`, and counted in its own column of `PROGRESS.md`. Matching stays the default for
   everything else: never accept a function that has not had the Escalate attempt, and never count an
   accepted function as verified. Priority order for new work is the game logic the port needs
   (sento, bmap, tmap, fmap); libgcc/SDK objects come last.
6. **Record.** Append one dated line to `../NOTES.md` item 45 (inside that item, before `## Status`): the
   totals from `PROGRESS.md`, what the workflow returned (counts), and anything the agents reported under
   `problems` that needs a tool or declaration fix. Fix small tool problems yourself if the fix is safe and
   the checks stay OK; otherwise note them.
6a. **README.** Update the progress table in the repository's top-level `README.md` (section
   "Decompilation progress") from `PROGRESS.md`: per-module verified functions, left, code-bytes percent,
   the totals, and the commit/date line. Keep the rest of the README as it is.
6b. **Commit and push.** From the repository root (`..`): stage only what the run produced, by path (`git add NOTES.md README.md decomp`), never `git add -A` or `git add .` (on 2026-12-05 `-A` published an unrelated untracked folder by mistake); then check `git status --short` for staged files you did not expect. Formerly: `git add -A` (the `.gitignore` keeps game data,
   compilers, build output and regenerated files out; check `git status --short` shows only source,
   scripts and documentation, and that nothing new is larger than about 1 MB), then
   `git -c user.name="Spamroach" -c user.email="Spamroach@users.noreply.github.com" commit -m "<message>"`
   with a message like `Decomp: 4808 -> 4950/6154 functions (sento 469 -> 590)` plus a short body (what the
   run added, tool changes), then `git push origin main`. If there is nothing to commit, skip. If the push
   is rejected because the remote has new commits (another worker, see `PARALLEL.md`), run
   `git pull --rebase origin main`, rerun `py -3 tools/cycle.py --no-merge` (it must still be all OK) and push
   again. If the rebase conflicts, `git rebase --abort`, leave the local commit, and report it. Never force.
   Modules listed in `config/claims.txt` belong to another worker: do not edit their `src/`, `include/` or
   `work/` files by hand either (cycle.py and next_batches.py already skip them).
7. **Unlock.** Delete `build/schedule.lock`. End with a short report: the progress table, what this run
   added, what is blocked.

## What is left after the overlays
- `func_00103B30` in the main executable (draft in `work/b007/nonmatching/`), crt and six handwritten-asm
  functions stay assembly.
- Clean-up passes: the `bmap` functions that only match with register pinning or inline asm, prettifying
  the one-declaration-per-line headers, and splitting the big units into per-subsystem files.
- Then: data-section migration, a real link, and the native PC port (see `../NOTES.md`).
