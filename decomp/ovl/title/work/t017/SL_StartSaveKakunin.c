#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
extern Task *D_005450C4;
extern u8 D_00545D88;
extern void func_00523C60(Task *task);
/* code */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_005450C4 = SYS_RgstTask(func_00523C60, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_005450C4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00545D88 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}
