#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
s32 Naibu_GetCharShageki(u8 id)
{
    s8 list[16];
    s8 side;
    s16 value;
    s32 count;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        value = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk14[2];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else if (side == 2) {
        value = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk4].unk10[2];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else {
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            value -= value / 2;
            break;
        }
        if (list[i] == 4) {
            value -= value * 30 / 100;
            break;
        }
    }
    return value;
}
