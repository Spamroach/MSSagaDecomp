#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* The four weapon slots of an MS / stock unit (unk52[6..9] / unk20[6..9]) seen as one array. */
typedef struct GlbWeaponSlots { u16 item[4]; } GlbWeaponSlots;
/* code */
/* Item number fitted in a parts slot of an MS (kind 0) or of a stock unit (kind 1); -1 if there is no such slot. */
s32 func_0051B980(u16 msNo, s8 slot, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            return ((GlbWeaponSlots *)&ms->unk52[6])->item[slot];
        case 4:
            return ms->unk52[1];
        case 5:
            return ms->unk52[2];
        case 6:
            return ms->unk52[3];
        case 7:
            return ms->unk52[4];
        case 8:
            return ms->unk52[5];
        }
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        switch (slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            return ((GlbWeaponSlots *)&unit->unk20[6])->item[slot];
        case 4:
            return unit->unk20[1];
        case 5:
            return unit->unk20[2];
        case 6:
            return unit->unk20[3];
        case 7:
            return unit->unk20[4];
        case 8:
            return unit->unk20[5];
        }
    }
    return -1;
}
