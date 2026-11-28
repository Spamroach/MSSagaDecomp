#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; u8 padA[4]; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "background": flags the request as having its built BG ready. */
s32 func_00555980(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x80000000;
    }
    return 0;
}
