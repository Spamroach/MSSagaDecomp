#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 unk18; s32 top; s32 unk20; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
extern u16 D_006023A8[4][131];
/* code */
/* Gets selection list `id`'s result and the entry value under the cursor. */
void func_00581938(u8 id, s32 *info)
{
    SellistWork *work = (SellistWork *)D_00601B68[id]->state;

    info[0] = work->result;
    info[1] = D_006023A8[id][work->top + work->cursor];
}
