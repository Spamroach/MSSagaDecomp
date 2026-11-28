#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns 1 when the unit has an active, removable part equipped in a slot of the given type. */
s32 func_0056F030(s32 unitNo, s32 type)
{
    GlbPartEntry *sobi;
    GlbRecBFA8 *equip;
    s32 i;
    u16 itemNo;
    u8 flag;

    sobi = GLB_DATA->unk1DA8[unitNo].unk22;
    for (i = 0; i < 6; i++, sobi++) {
        itemNo = sobi->part;
        if (itemNo != 0xFFFF) {
            equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
            flag = equip->unkF;
            if (equip->unkE != 5 && flag != 0 && itemNo != 0x264 && sobi->type == type) {
                return 1;
            }
        }
    }
    return 0;
}
