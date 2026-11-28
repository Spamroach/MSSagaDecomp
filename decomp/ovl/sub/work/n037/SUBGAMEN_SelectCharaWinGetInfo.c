#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SelectCharaWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; u8 unk4; s8 zeneiNum; s8 koeiNum; s8 cursor; u8 mode; u8 charaNo; u8 target; s8 disabled[6]; u8 pad11[7]; s32 unk18; s32 unk1C; u16 itemNo; u8 pad22[2]; s32 result; s32 camera; } SelectCharaWinWork;
extern Task *D_006C5120;
/* code */
/* Returns the window's result followed by the selected party slots (the cursor slot, or every enabled slot for all-target items), ended by -1. */
void SUBGAMEN_SelectCharaWinGetInfo(s32 *info)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;
    s32 i;
    s32 count;

    info[0] = work->result;
    if ((u32)(work->target - 2) < 2) {
        info[1] = work->cursor;
        info[2] = -1;
        return;
    }
    count = 0;
    for (i = 0; i < work->zeneiNum + work->koeiNum; i++) {
        if (work->disabled[i] == 0) {
            info[1 + count] = i;
            count++;
        }
    }
    info[1 + count] = -1;
}
