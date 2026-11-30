#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiSelWinWork { u8 state; u8 unk1; s8 unk2; s8 slide; s8 fade; s8 blink; u8 members[6]; s32 suspend; s32 unk10; s32 camera; u32 lastVsync; } KoeiSelWinWork;
/* code */
/* Suspends the escort (koei) select window: it stops taking input and dims. */
void SNTKOEISELW_SuspendON(void)
{
    ((KoeiSelWinWork *)D_00601B64->state)->suspend = 1;
}
