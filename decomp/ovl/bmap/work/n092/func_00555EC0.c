#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; s16 unkA; s16 unkC; s16 unkE; } CmmvLoadWork;
/* code */
/* Load step "file 4": registers the read of file 4 if requested and not yet in the FIFO; -1 on failure. */
s32 func_00555EC0(CmmvLoadWork *work)
{
    if (!(work->req->unk4 & 0x80) || FIFO_CheckID(4, 0) == 1) {
        return 0;
    }
    work->unkA = _DISC_RegistReadFile(4, 2, 0);
    if (work->unkA < 0) {
        return -1;
    }
    work->unkC = 1;
    return 1;
}
