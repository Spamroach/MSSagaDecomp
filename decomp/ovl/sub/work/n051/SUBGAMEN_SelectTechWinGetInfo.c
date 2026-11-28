#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTechWinWork { u8 state; s8 fade; u8 unk2; u8 unk3; u8 chara; u8 unk5; u8 unk6; u8 charaNum; WinPadWork pad; s32 result; s32 techNum; s32 camera; } SelectTechWinWork;
extern Task *D_006C65E4;
extern u16 D_006C6590[];
/* code */
/* Returns the window's result, the technique under the cursor and the cursor's column. */
void SUBGAMEN_SelectTechWinGetInfo(s32 *info)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    info[0] = work->result;
    info[1] = D_006C6590[work->pad.unk6 + work->pad.cursor];
    info[2] = work->pad.cursor & 1;
}
