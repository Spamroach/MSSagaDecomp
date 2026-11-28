#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_006539D8;
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern void func_0057D010(Task *task);
extern Task *D_006539C8;
extern s32 D_006539DC;
extern u8 D_00654688;
/* code */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_006539C8 = SYS_RgstTask(func_0057D010, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_006539C8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_006539D8 = 0;
    D_006539DC = 0;
    D_00654688 = 0;
    SYS_SetValResetKyokaFlag(0);
}
