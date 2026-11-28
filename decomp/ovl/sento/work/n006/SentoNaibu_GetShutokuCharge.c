#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Gets the charge skills a unit has learned: copies them (0xFFFF-terminated) to list when given, returns their number (-1 for a bad id). */
s32 SentoNaibu_GetShutokuCharge(u8 id, u16 *list)
{
    s32 side = TekiMikataHantei(id);
    u16 *charge;
    s32 count;
    s32 i;

    if (side == 1) {
        charge = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk58;
    } else if (side == 2) {
        id -= 6;
        charge = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id].unk0].unk4].unk54;
    } else {
        return -1;
    }
    if (list == NULL) {
        count = 0;
        for (i = 0; i < 14; i++) {
            if (charge[i] != 0xFFFF) {
                count++;
            }
        }
        return count;
    }
    count = 0;
    for (i = 0; i < 14; i++) {
        if (charge[i] != 0xFFFF) {
            list[count] = charge[i];
            count++;
        }
    }
    if (count < 14) {
        list[count] = 0xFFFF;
    }
    return count;
}
