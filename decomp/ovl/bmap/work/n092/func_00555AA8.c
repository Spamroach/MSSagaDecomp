#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "MS models": starts loading the model of the current unit slot, skipping slots not requested. */
s32 func_00555AA8(CmmvLoadWork *work)
{
    CmmvEffectReq *req = work->req;
    s32 alt;

    if (!(req->unk4 & (0x2000 >> work->unk8)) || GLB_DATA->unkB89[work->unk8] == 0xFF
        || ((alt = req->unk2 != 0, req->unk2 != 0) && (req->unk4 & (0x20000000 >> work->unk8)))) {
        work->unk8++;
        return 0;
    }
    LDMS_SetModel(work->unk8 + 1, work->unk8, alt, 0xF);
    work->unkE = alt;
    return 1;
}
