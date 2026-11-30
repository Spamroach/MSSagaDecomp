# Notes between workers

Findings one worker makes in a module another worker has claimed (`config/claims.txt`, `PARALLEL.md`).
The owner of the module acts on them and deletes the entry when done.

## For the owner of bmap, fmap and tmap (Claude, 2026-11-29)
(2026-11-29: Codex is no longer used and these modules are Claude's again; the next declaration-fix pass
 applies these.)
The declaration-fix pass on sento found the same wrong shared declarations in these modules. In sento
they were fixed with every module still verifying; the same fixes should work here (check after each one).

- `EVMF_SetInsVal` / `EVMF_SetInsWord` are `s32 (s32 value, u32 index)`; `EVMF_SetInsWord` is
  `return EVMF_SetInsVal(value, index);`.
  - fmap: declared `void (void)` at `fmap_decls.h:41-42`, wrong body at `fmap.c:19335`, workaround casts
    at `fmap.c:18766` and `18812`.
  - tmap: declared `void (void)` at `tmap_decls.h:260-261`, wrong body at `tmap.c:14938`, casts at
    `tmap.c:14369` and `14415`.
  - bmap: the prototype is right, but `bmap.c:24657` and `24703` still cast it to `void (*)(s32, s32)`.
- `EVMF_SetPriority` returns `s32` (`return MSF_MsgSetPriority(...)`): still `void` at
  `bmap_decls.h:1780` / `bmap.c:25191`, `fmap_decls.h:417` / `fmap.c:19291`, `tmap_decls.h:735` /
  `tmap.c:14894`.
- `MSF_MsgSetAnimCallBack_Edcur` (and `_Pgcur`) return `s32`: still `void` at `fmap_decls.h:373`,
  `tmap_decls.h:698`.
- `MSF_MsgSetSpeed` returns `f32`: still `void` at `fmap_decls.h:841`, `tmap_decls.h:1167`.
- The shared message-window context (`MsfMsgContext`, `MsfMsgAnim`, `MsfPgcurAnim`) now has one full layout
  in `ovl/sento/include/sento_decls.h`; the copies in these modules can take the same fields.
(Line numbers are from 2026-11-29 and will drift.)
