#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; u8 padA[4]; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "background": starts loading the requested BG once the request allows it. */
s32 func_005558E8(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 build;

    if (!(flags & 0x8000)) {
        return 0;
    }
    build = req->unk2 != 0;
    if (req->unk2 != 0 && (s32)flags < 0) {
        return 0;
    }
    SLC_StartLoadBg(work->req->unk0, build);
    work->unkE = build;
    return 1;
}
