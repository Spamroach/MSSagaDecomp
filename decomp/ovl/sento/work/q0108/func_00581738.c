#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 unk18; s32 top; s32 unk20; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
/* code */
/* Starts closing selection list `id` and, when remembering is on, saves its scroll top and cursor for the unit's slot. */
void func_00581738(u8 id)
{
    SellistWork *work = (SellistWork *)D_00601B68[id]->state;

    work->state = 3;
    if (work->unk8 == 0) {
        work->unkD = 0;
    }
    if (*(u8 *)0x01FFF577 == 0) {
        return;
    }
    switch (id) {
    case 0: {
        u8 *party = (u8 *)0x01FDDB89;

        ((u16 *)0x01FFFC8C)[party[work->unit] * 2] = work->top;
        ((u16 *)0x01FFFC8E)[party[work->unit] * 2] = work->cursor;
        break;
    }
    case 1: {
        u8 *party = (u8 *)0x01FDDB89;

        ((u16 *)0x01FFFCD4)[party[work->unit] * 2] = work->top;
        ((u16 *)0x01FFFCD6)[party[work->unit] * 2] = work->cursor;
        break;
    }
    case 2: {
        u8 *party = (u8 *)0x01FDDB89;

        ((u16 *)0x01FFFCA4)[party[work->unit] * 2] = work->top;
        ((u16 *)0x01FFFCA6)[party[work->unit] * 2] = work->cursor;
        break;
    }
    case 3: {
        u8 *party = (u8 *)0x01FDDB89;

        ((u16 *)0x01FFFCBC)[party[work->unit] * 2] = work->top;
        ((u16 *)0x01FFFCBE)[party[work->unit] * 2] = work->cursor;
        break;
    }
    }
}
