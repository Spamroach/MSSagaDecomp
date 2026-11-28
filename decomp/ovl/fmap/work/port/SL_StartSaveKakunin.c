#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern u8 D_00620F88;
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
extern Task *D_006202C4;
extern void func_00547470(Task *task);
/* code */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_006202C4 = SYS_RgstTask(func_00547470, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_006202C4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00620F88 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}
