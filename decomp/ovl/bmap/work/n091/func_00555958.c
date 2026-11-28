#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; u8 padA[4]; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "background": returns 1 once the BG load has finished. */
s32 func_00555958(CmmvLoadWork *work)
{
    return SLC_LoadIsEndBg() == 1;
}
