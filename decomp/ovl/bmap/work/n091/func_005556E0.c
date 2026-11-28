#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; u8 padA[4]; s16 unkE; } CmmvLoadWork;
typedef struct CmmvLoadStep { s32 (*start)(CmmvLoadWork *work); s32 (*poll)(CmmvLoadWork *work); s32 (*finish)(CmmvLoadWork *work); s32 (*cancel)(CmmvLoadWork *work); } CmmvLoadStep;
extern CmmvLoadStep D_005962C8[];
/* code */
/* Aborts the load task: marks the request done, cancels every load step and deletes the task. */
void func_005556E0(void)
{
    CmmvLoadWork *work;
    CmmvLoadStep *step;

    if (D_00594DB4 != NULL) {
        work = (CmmvLoadWork *)D_00594DB4->state;
        work->unk8 = 0;
        work->req->unk4 |= 6;
        for (step = D_005962C8; step->start != NULL; step++) {
            step->cancel((CmmvLoadWork *)D_00594DB4->state);
        }
        SYS_DelTask(D_00594DB4);
        D_00594DB4 = NULL;
    }
}
