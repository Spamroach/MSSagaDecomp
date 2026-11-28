#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "MS models": cancels the current slot's model load if it was requested, then moves on. */
s32 func_00555BD8(CmmvLoadWork *work)
{
    if (work->req->unk4 & (8 >> work->unk8)) {
        LDMS_LoadCancel(work->unk8 + 1);
    }
    work->unk8++;
    return 1;
}
