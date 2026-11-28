#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct ZukanListWinWork { u8 state; s8 fade; s8 unk2; s8 unk3; WinPadWork pad; s32 unk10; s32 result; s32 camera; } ZukanListWinWork;
typedef struct ZukanListWinResult { s32 result; s32 index; s32 column; } ZukanListWinResult;
extern Task *D_006C6C30;
/* code */
/* Reports the result of the enemy list window: pad result, selected entry and its column. */
void func_006A4110(ZukanListWinResult *out)
{
    ZukanListWinWork *work = (ZukanListWinWork *)D_006C6C30->state;

    out->result = work->result;
    out->index = work->pad.unk6 + work->pad.cursor;
    out->column = (u16)work->pad.cursor & 1;
}
