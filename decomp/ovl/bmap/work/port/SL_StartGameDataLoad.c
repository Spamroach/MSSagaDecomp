#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632448;
extern s32 D_0063245C;
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern s32 D_00632458;
extern u8 D_00633108;
extern void func_0054BF50(Task *task);
/* code */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_00632448 = SYS_RgstTask(func_0054BF50, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_00632448->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00632458 = 0;
    D_0063245C = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
}
