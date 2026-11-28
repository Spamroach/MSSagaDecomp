#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "MS models": returns 1 once the current slot's model is loaded (state 2 or 3). */
s32 func_00555B60(CmmvLoadWork *work)
{
    return (u8)(LDMS_GetMSStat(work->unk8 + 1) - 2) < 2;
}
