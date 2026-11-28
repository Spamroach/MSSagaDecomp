#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00520F18(u16 itemNo);
/* code */
/* Counts the usable techniques a unit has learned; with a list, also copies them (0xFFFF-terminated). Returns -1 for no unit. */
s32 SentoNaibu_GetShutokuTech(u8 id, u16 *list)
{
    u16 *tech;
    s32 count;
    s32 i;
    s32 side;

    side = TekiMikataHantei(id);
    if (side == 1) {
        tech = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk20;
    } else if (side != 2) {
        return -1;
    } else {
        id -= 6;
        tech = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id].unk0].unk4].unk1C;
    }
    if (list == NULL) {
        count = 0;
        for (i = 0; i < 28; i++) {
            if (tech[i] != 0xFFFF) {
                if (func_00520F18(tech[i]) != 0) {
                    count++;
                }
            }
        }
    } else {
        count = 0;
        for (i = 0; i < 28; i++) {
            if (tech[i] != 0xFFFF) {
                if (func_00520F18(tech[i]) != 0) {
                    list[count++] = tech[i];
                }
            }
        }
        if (count < 0xE) {
            list[count] = 0xFFFF;
        }
    }
    return count;
}
