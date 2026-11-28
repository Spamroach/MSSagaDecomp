#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlLoadWork { s32 state; u8 pad4[8]; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
extern Task *D_005450C8;
extern s32 D_005450D8;
extern s32 D_005450DC;
extern u8 D_00545D88;
extern void func_00523300(Task *task);
/* code */
/* Registers the game-data load task and clears its work and the load globals. */
void SL_StartGameDataLoad(void)
{
    SlLoadWork *work;

    D_005450C8 = SYS_RgstTask(func_00523300, sizeof(SlLoadWork), 0xFF);
    work = (SlLoadWork *)D_005450C8->state;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_005450D8 = 0;
    D_005450DC = 0;
    D_00545D88 = 0;
    SYS_SetValResetKyokaFlag(0);
}
