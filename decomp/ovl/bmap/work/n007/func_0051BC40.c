#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* The four weapon slots of an MS / stock unit (unk52[6..9] / unk20[6..9]) seen as one array. */
typedef struct GlbWeaponSlots { u16 item[4]; } GlbWeaponSlots;
/* code */
/* Puts an item into a parts slot of an MS (kind 0) or a stock unit (kind 1); removing one of the four option parts closes the gap. */
void func_0051BC40(s16 msNo, u16 itemNo, s8 slot, s8 kind)
{
    s32 i;

    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (itemNo == 0xFFFF) {
                for (i = slot; i < 3; i++) {
                    ms->unk52[i + 6] = ms->unk52[i + 7];
                }
                ms->unk52[9] = 0xFFFF;
            } else {
                ((GlbWeaponSlots *)&ms->unk52[6])->item[slot] = itemNo;
            }
            break;
        case 4:
            ms->unk52[1] = itemNo;
            break;
        case 5:
            ms->unk52[2] = itemNo;
            break;
        case 6:
            ms->unk52[3] = itemNo;
            break;
        case 7:
            ms->unk52[4] = itemNo;
            break;
        case 8:
            ms->unk52[5] = itemNo;
            break;
        }
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            if (itemNo == 0xFFFF) {
                for (i = slot; i < 3; i++) {
                    unit->unk20[i + 6] = unit->unk20[i + 7];
                }
                unit->unk20[9] = 0xFFFF;
            } else {
                ((GlbWeaponSlots *)&unit->unk20[6])->item[slot] = itemNo;
            }
            break;
        case 4:
            unit->unk20[1] = itemNo;
            break;
        case 5:
            unit->unk20[2] = itemNo;
            break;
        case 6:
            unit->unk20[3] = itemNo;
            break;
        case 7:
            unit->unk20[4] = itemNo;
            break;
        case 8:
            unit->unk20[5] = itemNo;
            break;
        }
    }
}
