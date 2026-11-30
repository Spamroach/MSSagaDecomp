#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiSelWinWork { u8 state; u8 unk1; s8 unk2; s8 slide; s8 fade; s8 blink; u8 members[6]; s32 suspend; s32 unk10; s32 camera; u32 lastVsync; } KoeiSelWinWork;
/* code */
/* Reports the escort select window's result and the selected unit number (cursor + 3). */
void SNTKOEISELW_GetInfo(s32 *info)
{
    KoeiSelWinWork *work = (KoeiSelWinWork *)D_00601B64->state;

    info[0] = work->unk10;
    info[1] = work->unk2 + 3;
}
