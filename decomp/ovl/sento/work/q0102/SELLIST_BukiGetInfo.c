#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; s8 unkD; s8 unkE; u8 padF; s32 count; u8 pad14[8]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; u8 pad38[4]; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[];
extern s16 D_006027C0[];
extern void func_00581938(u8 id, s32 *info);
/* code */
/* Gets the weapon list's result and charge; flags 0x8000 when the selected entry is of kind 4. */
void SELLIST_BukiGetInfo(s32 *info)
{
    SellistWork *work = (SellistWork *)D_00601B68[0]->state;

    func_00581938(0, info);
    if (D_006027C0[work->top + work->cursor] == 4) {
        info[1] |= 0x8000;
    }
}
