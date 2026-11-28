#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SelectCharaWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; u8 unk4; s8 zeneiNum; s8 koeiNum; s8 cursor; u8 mode; u8 charaNo; u8 target; s8 disabled[6]; u8 pad11[7]; s32 unk18; s32 unk1C; u16 itemNo; u8 pad22[2]; s32 result; s32 camera; } SelectCharaWinWork;
extern Task *D_006C5120;
/* code */
/* Removes the draw prims of the character select window's rows. */
void func_00695D58(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;
    s32 i;
    s32 j;

    for (i = 0; i < work->zeneiNum + work->koeiNum; i++) {
        for (j = 0; j < 11; j++) {
            B3D_UnLink2DDrawPrim(0x540 + i * 0xB + j);
        }
    }
}
