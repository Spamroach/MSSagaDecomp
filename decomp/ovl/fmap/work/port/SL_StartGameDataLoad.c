#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern s32 D_006202DC;
extern u8 D_00620F88;
extern Task *D_006202C8;
extern s32 D_006202D8;
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern void func_00546B10(Task *task);
/* code */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_006202C8 = SYS_RgstTask(func_00546B10, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_006202C8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_006202D8 = 0;
    D_006202DC = 0;
    D_00620F88 = 0;
    SYS_SetValResetKyokaFlag(0);
}
