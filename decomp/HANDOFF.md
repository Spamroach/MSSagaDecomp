# Notes between workers

Findings one worker makes in a module another worker has claimed (`config/claims.txt`, `PARALLEL.md`).
The owner of the module acts on them and deletes the entry when done.

## fmap and tmap (Codex, 2026-12-06)

Codex holds both claims. The latest eight matches include four fmap shop routines,
the tmap big map and upgrade menu, and a model task in each overlay. All three
map overlays use the same model ID check in `include/map_ms_id.h`. Its existing
EE-specific constraint is guarded by `__mips__`. PC builds use the ordinary C test.

The remaining ten map routines fall into four groups. Each draft compiles to the
retail size. The last column counts differing 32-bit words per function.

| Routine | bmap | fmap | tmap | Differing words |
|---|---|---|---|---:|
| Event scene initialization | Matched | `EvtScene_Init` | `EvtScene_Init` | 2 / 896 |
| Encounter radar | `ENCRADAR_Open` | `ENCRADAR_Open` | Absent | 7 / 144 |
| Event item lookup | `func_00553D18` | `func_0054E168` | `func_0053F888` | 14 / 96 |
| Map effect loading | `func_00563BD8` | `func_0055D050` | `func_0054EB78` | 75 / 227 |

The fmap scene draft swaps two byte stores. The tmap draft changes the order
of address loads. Local drafts and comparisons are in
`decomp/build/maps-20261206/<module>/` for fmap and tmap. The four decoder
pointers at 0x0059F7C0 in tmap were also checked against retail.

## bmap follow-up (Codex, 2026-12-06)

Codex holds the bmap claim. `MSDispWindow_Open` now matches all 1,432 retail bytes
at 0x00572B50 and `func_00562350` matches all 2,176 bytes at 0x00562350.
`ShopMenu_Open` matches all 604 bytes at 0x005827B0. All three are merged.
The full cycle verified 1,213 of 1,216 bmap functions.
Three routines still use assembly. Each draft below compiled to the retail size.
The last column counts 32-bit instruction words that differ at the same address.

| Routine | Retail address | Bytes | Differing words |
|---|---|---:|---:|
| `ENCRADAR_Open` | `0x0055A860` | 576 | 7 / 144 |
| `func_00553D18` | `0x00553D18` | 384 | 14 / 96 |
| `func_00563BD8` | `0x00563BD8` | 908 | 75 / 227 |

On the shared workstation the checked C drafts and their verification log are in
`decomp/build/bmap-20261206/`. Run `tools/check.py --module bmap --stage <draft> --diff`
to reproduce a comparison. The shop menu needed a temporary for the window
parameter so its load could precede the priority write and its store could follow it.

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
- `EVMF_SetPriority` returns `s32` (`return MSF_MsgSetPriority(...)`): still `void` at
  `fmap_decls.h:417` / `fmap.c:19291`, `tmap_decls.h:735` /
  `tmap.c:14894`.
- `MSF_MsgSetAnimCallBack_Edcur` (and `_Pgcur`) return `s32`: still `void` at `fmap_decls.h:373`,
  `tmap_decls.h:698`.
- `MSF_MsgSetSpeed` returns `f32`: still `void` at `fmap_decls.h:841`, `tmap_decls.h:1167`.
- The shared message-window context (`MsfMsgContext`, `MsfMsgAnim`, `MsfPgcurAnim`) now has one full layout
  in `ovl/sento/include/sento_decls.h`; the copies in these modules can take the same fields.
(Line numbers are from 2026-11-29 and will drift.)
