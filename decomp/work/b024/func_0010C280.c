#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndCrossFadeWork { s32 fromChan; s32 toChan; s32 fromVol; s32 toVol; } SndCrossFadeWork;
extern s32 D_00437D44;
extern Task *cross_task;
extern void ADXT_Stop(s32 adxt);
extern void ADXT_SetOutVol(s32 adxt, s32 vol);
/* code */
/* Cross-fade task: fades the old stream out and the new one in, then stops the old one and ends. */
void func_0010C280(Task *task)
{
    SndCrossFadeWork *work;
    s32 fromVol;
    s32 toVol;

    work = (SndCrossFadeWork *)task->state;
    fromVol = work->fromVol - 2;
    if (fromVol >= -960) {
        work->fromVol = fromVol;
    } else {
        if (D_003D7958[work->fromChan].unkC != 0) {
            D_003D7958[work->fromChan].unk4 = 7;
            ADXT_Stop(D_003D7958[work->fromChan].unkC);
        }
        work->fromVol = -960;
    }
    toVol = work->toVol + 10;
    if (toVol <= D_00437D44) {
        work->toVol = toVol;
    } else {
        work->toVol = D_00437D44;
    }
    if (D_003D7958[work->fromChan].unkC != 0) {
        ADXT_SetOutVol(D_003D7958[work->fromChan].unkC, work->fromVol);
    }
    ADXT_SetOutVol(D_003D7958[work->toChan].unkC, work->toVol);
    if (work->toVol == D_00437D44) {
        if (D_003D7958[work->fromChan].unkC != 0) {
            D_003D7958[work->fromChan].unk4 = 7;
            ADXT_Stop(D_003D7958[work->fromChan].unkC);
        }
        SYS_DelTask(cross_task);
        cross_task = NULL;
    }
}
