#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 oldTop; s32 top; s32 oldCursor; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
/* code */
/* Shows selection list `id`; restarts its input unless it is suspended. */
void func_005816D0(u8 id)
{
    SellistWork *work = (SellistWork *)D_00601B68[id]->state;

    work->unk8 = 1;
    if (work->unk4 == 0) {
        work->state = 1;
        work->result = -1;
    }
}
