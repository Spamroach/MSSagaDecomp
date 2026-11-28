#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTownWinWork { u8 state; u8 loadState; s8 fade; s8 closing; s32 cursorAnim; WinPadWork pad; s32 result; s32 readId; s32 texture; s32 camera; } SelectTownWinWork;
extern Task *D_006C5240;
extern u8 D_006C5128[];
extern u8 D_006C5138[];
/* code */
/* Returns the town select window's result and the town number under the cursor. */
void SUBGAMEN_SelectTownWinGetInfo(s32 *info)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    info[0] = work->result;
    info[1] = D_006C5128[work->pad.unk6 + work->pad.cursor];
}
