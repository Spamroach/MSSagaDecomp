#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvEffectReq { s16 unk0; s16 unk2; u32 unk4; s32 unk8; } CmmvEffectReq;
typedef struct CmmvLoadWork { CmmvEffectReq *req; s16 phase; s16 step; s16 unk8; u8 padA[4]; s16 unkE; } CmmvLoadWork;
typedef struct CmmvLoadStep { s32 (*start)(CmmvLoadWork *work); s32 (*poll)(CmmvLoadWork *work); s32 (*finish)(CmmvLoadWork *work); s32 (*cancel)(CmmvLoadWork *work); } CmmvLoadStep;
extern CmmvLoadStep D_005962C8[];
/* code */
/* Load task: runs the load step table (start, poll, finish per step) and deletes itself after the last step. */
void func_00555790(Task *task)
{
    CmmvLoadWork *work = (CmmvLoadWork *)D_00594DB4->state;
    s32 ret;
    s32 again;

    switch (work->phase) {
    case 0:
    start:
        if (work->req->unk8 != 0) {
            return;
        }
        ret = D_005962C8[work->step].start(work);
        if (ret < 0) {
            return;
        }
        if (ret == 0) {
            again = 1;
            break;
        }
        work->phase = 1;
        return;
    case 1:
        if (D_005962C8[work->step].poll(work) == 0) {
            return;
        }
        work->phase = 2;
    case 2:
        again = D_005962C8[work->step].finish(work) == 0;
        break;
    default:
        return;
    }
    work->phase = 0;
    work->step++;
    if (D_005962C8[work->step].start == NULL) {
        SYS_DelTask(D_00594DB4);
        D_00594DB4 = NULL;
        return;
    }
    if (again) {
        goto start;
    }
}
