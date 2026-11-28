#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
s32 func_0067DB78(u16 charNo)
{
    s32 base;
    s32 value;
    s32 idx;
    s32 status;

    base = (s16)GLB_DATA->unk1880[charNo].unk14[2];
    idx = GetPartyMemberIdx(charNo);
    if (idx >= 0) {
        status = GLB_DATA->unkB90[idx].unk6;
    } else {
        status = 0;
    }
    value = base;
    if (status & 0x20) {
        value -= value / 2;
    } else if (status & 0x10) {
        value -= value * 30 / 100;
    }
    return value;
}
