#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "file 4" wait: once the read is done, clears the reading flag and expands file 4; 1 when finished. */
s32 func_00555F40(CmmvLoadWork *work)
{
    if (DISC_ReadEndChk(work->unkA) != 1) {
        return 0;
    }
    work->unkC = 0;
    DISC_RegistTenkai(4, 1, 0);
    return 1;
}
