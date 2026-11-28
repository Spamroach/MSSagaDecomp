#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTownWinWork { u8 state; u8 loadState; s8 fade; s8 closing; s32 cursorAnim; WinPadWork pad; s32 result; s32 readId; s32 texture; s32 camera; } SelectTownWinWork;
extern Task *D_006C5240;
/* code */
/* Cancels the town picture's load, frees its texture and removes the town select window's draw prims. */
void func_00696898(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;
    s32 prim;

    if (work->readId != -1) {
        DISC_ReadCancel(work->readId);
        work->readId = -1;
    }
    if (work->texture != -1) {
        B3D_DelTexture(work->texture);
        work->texture = -1;
    }
    for (prim = 0x582; prim < 0x58F; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
