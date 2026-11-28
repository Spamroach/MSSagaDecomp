#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
extern void SMENU_LoadStart(s32 mode);
/* code */
/* Load step "status menu": starts the status menu data load if requested and not already built. */
s32 func_00555DE8(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    u32 flags = req->unk4;
    s32 alt;

    if (!(flags & 0x100)) {
        return 0;
    }
    alt = req->unk2 != 0;
    if (req->unk2 != 0 && (flags & 0x1000000)) {
        return 0;
    }
    SMENU_LoadStart(alt);
    work->unkE = alt;
    return 1;
}
