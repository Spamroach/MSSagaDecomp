#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; u8 padA[4]; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "camera": starts loading the camera data once the request allows it. */
s32 func_005559D0(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 mode;

    if (!(flags & 0x4000)) {
        return 0;
    }
    mode = req->unk2 != 0;
    if (req->unk2 != 0 && (flags & 0x40000000)) {
        return 0;
    }
    SLC_StartLoadCamera(mode);
    work->unkE = mode;
    return 1;
}
