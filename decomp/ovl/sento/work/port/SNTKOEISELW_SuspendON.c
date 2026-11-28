#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ItemSortWinWork { u8 state; s8 fade; s8 cursorAnim; u8 pad3; WinPadWork pad; s32 closing; s32 result; s32 camera; } ItemSortWinWork;
extern Task *D_00601B64;
/* code */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SNTKOEISELW_SuspendON(void)
{
    ((ItemSortWinWork *)D_00601B64->state)->closing = 1;
}
