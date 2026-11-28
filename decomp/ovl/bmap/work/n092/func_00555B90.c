#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "MS models": marks the slot's alternate model as loaded and moves on to the next slot. */
s32 func_00555B90(CmmvLoadWork *work)
{
    if (work->unkE == 1) {
        work->req->unk4 |= 0x20000000 >> work->unk8;
    }
    work->unk8++;
    return 0;
}
