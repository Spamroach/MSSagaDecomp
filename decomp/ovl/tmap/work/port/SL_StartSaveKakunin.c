#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern void func_0057D970(Task *task);
extern Task *D_006539C4;
extern u8 D_00654688;
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
/* code */
/* Registers the save confirmation task, forbids soft reset and stops the play-time counter. */
void SL_StartSaveKakunin(void)
{
    SlKakuninWork *work;

    D_006539C4 = SYS_RgstTask(func_0057D970, sizeof(SlKakuninWork), 0xFF);
    work = (SlKakuninWork *)D_006539C4->state;
    work->unkC = 1;
    work->stat = 0;
    work->padOn = 0;
    work->state = 0;
    D_00654688 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}
