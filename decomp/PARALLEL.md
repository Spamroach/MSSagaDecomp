# Working on this decompilation in parallel with the scheduled Claude runs

This repository is decompiled by scheduled Claude runs (every 2 hours, `SCHEDULE.md`) and may at the same
time be worked on by another agent (for example Codex). Each module is one C file plus one shared header,
so two workers must never write the same module. This file is the contract.

## Claim a module first
- Add a line `MODULE WHO` (for example `bmap codex`) to `config/claims.txt`, commit and push it before you
  start. The Claude runs then do not merge into, port into, or hand out work in that module; they still
  verify it and may port finished functions from it into other modules.
- Check that no other worker claims it. Remove your line (commit + push) when you hand the module back.
- Good modules to claim: `bmap` (also unlocks most of `fmap` and `tmap`, which repeat its code),
  `tmap`, `fmap`. `sento` is the Claude runs' current focus.

## Porting is yours too in a claimed module
The Claude runs do not port into a claimed module, so do it yourself whenever functions get finished in
another module (most of `fmap` and `tmap` repeats `bmap`): `py -3 tools/port.py --module MODULE` writes
candidate copies to `ovl/MODULE/work/port/`, then `py -3 tools/merge.py --module MODULE ovl/MODULE/work/port/*.c`
merges the ones that verify. Do this first when you take over a module, before decompiling anything by hand.

## What you may change
- Only `ovl/MODULE/src/*.c`, `ovl/MODULE/include/MODULE_decls.h` and `ovl/MODULE/work/**` of your claimed
  module, plus your claim line.
- Findings about your module from another worker are in `HANDOFF.md`; please act on them.
- Not: `tools/`, `include/` (the main executable's `game_decls.h` is shared by every module),
  `src/game.c`, other modules, `README.md`, `NOTES.md`, `SCHEDULE.md`, `PROGRESS.md`. If a tool or a
  shared declaration needs a change, write it up in `ovl/MODULE/NOTES-<who>.md` instead.

## Rules for the code
- Read `README.md` first: toolchain, staging-file format, `--module`, the merge model and matching tips.
- Acceptance is byte equality: `py -3 tools/check.py --module MODULE` must print `OK` after every change,
  and must still print `OK` when you commit. Never change the tools to make something pass.
- Plain readable C: real names and types, a one-line comment per function. No inline asm, no
  `register ... __asm__("$n")`, no `__asm__("")` barriers, no `.word` data. (Some existing `bmap` functions
  use such tricks; replacing them with plain C is welcome work.)
- No game data, compilers or build output in commits; the `.gitignore` already excludes them.

## Git
- Commit only files of your module (and your claim line). Before pushing: `git pull --rebase origin main`.
  Never force-push. Commit messages: what changed and the module's new `check.py` line.
- The Claude runs push to the same branch after verifying everything; their commits touch only other
  modules, `tools/`, notes and `PROGRESS.md`, so rebases should not conflict.
