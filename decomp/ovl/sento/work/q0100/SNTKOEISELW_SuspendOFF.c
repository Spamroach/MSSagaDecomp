#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiSelWinWork { u8 state; u8 unk1; s8 unk2; s8 slide; s8 fade; s8 blink; u8 members[6]; s32 suspend; s32 unk10; s32 camera; u32 lastVsync; } KoeiSelWinWork;
/* code */
/* Resumes the escort (koei) select window and clears its result. */
void SNTKOEISELW_SuspendOFF(void)
{
    KoeiSelWinWork *work = (KoeiSelWinWork *)D_00601B64->state;

    work->unk10 = -1;
    work->suspend = 0;
}
