#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 if the unit has a fitted part (other than part 0x264) whose equip info allows something, else 0. */
s32 func_0056F1F0(s32 unitNo)
{
    GlbRec1DA8 *unit;
    GlbEquipInfo *equip;
    u16 partNo;
    u8 kind, flag;
    s32 i;

    unit = &GLB_DATA->unk1DA8[unitNo];
    for (i = 0; i < 6; i++) {
        partNo = unit->unk22[i].part;
        if (partNo != 0xFFFF) {
            equip = &GLB_FIXED->equip[GLB_ITEM(partNo)->infoNo];
            kind = equip->unkE;
            flag = equip->unkF;
            if (kind != 5 && flag != 0 && partNo != 0x264) {
                return 1;
            }
        }
    }
    return 0;
}
