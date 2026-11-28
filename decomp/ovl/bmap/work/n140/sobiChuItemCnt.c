#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Counts how many copies of an item are currently equipped by the sortie units (and stocked units). */
s32 sobiChuItemCnt(s32 itemNo)
{
    GlbItemRow *row = GLB_ITEM_ROW(itemNo);
    s32 infoNo = GLB_ITEM_INFONO(row);
    u8 kind = GLB_ITEM_KIND(row);
    s32 count;
    u32 i;
    u32 j;
    GlbRec1DA8 *rec;

    count = 0;
    if (kind == 1) {
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
                rec = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[i].unk0];
                for (j = 0; j < 6; j++) {
                    if (rec->unk22[j].part == itemNo) {
                        count++;
                    }
                }
            }
        }
    } else if (kind == 2) {
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
                rec = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[i].unk0];
                if (rec->unk52[0] == infoNo) count++;
                if (rec->unk52[1] == infoNo) count++;
                if (rec->unk52[2] == infoNo) count++;
                if (rec->unk52[3] == infoNo) count++;
                if (rec->unk52[4] == infoNo) count++;
                if (rec->unk52[5] == infoNo) count++;
                for (j = 0; j < 4; j++) {
                    if (rec->unk52[6 + j] == infoNo) {
                        count++;
                    }
                }
            }
        }
        for (i = 0; i < 45; i++) {
            GlbRecBD8 *stock = &GLB_DATA->unkBD8[i];
            if (stock->unk20[0] != 0xFFFF) {
                if (stock->unk20[0] == infoNo) count++;
                if (stock->unk20[1] == infoNo) count++;
                if (stock->unk20[2] == infoNo) count++;
                if (stock->unk20[3] == infoNo) count++;
                if (stock->unk20[4] == infoNo) count++;
                if (stock->unk20[5] == infoNo) count++;
                for (j = 0; j < 4; j++) {
                    if (stock->unk20[6 + j] == infoNo) {
                        count++;
                    }
                }
            }
        }
    }
    return count;
}
