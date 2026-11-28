#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectBusoWinWork { u8 state; s8 fade; s8 closing; s8 cursorAnim; s16 x; s16 y; s32 loading; WinPadWork pad; s32 result; s32 camera; } SelectBusoWinWork;
extern Task *D_006C50D0;
/* code */
/* Unlinks the weapon select window's 2D prims: the list panel (with or without scroll bar) and the frame. */
void func_006949D0(void)
{
    SelectBusoWinWork *work;
    s32 i;
    s32 end;

    work = (SelectBusoWinWork *)D_006C50D0->state;
    end = 0x594;
    if (work->pad.unk0 < work->pad.unk2) {
        end = 0x597;
    }
    for (i = 0x58F; i < end; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
    for (i = 0x597; i < 0x5A4; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
