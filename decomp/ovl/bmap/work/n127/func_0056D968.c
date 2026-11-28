#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
#define GLB_PARTS_TBL ((GlbRecF6A8 *)0x01FEC6A8)
/* code */
/* Copies the 9 part numbers of a unit (negative: stock unit ~no) into `parts` and counts them per kind in `counts`. */
void func_0056D968(s32 unitNo, s32 *parts, u8 *counts)
{
    s32 i;

    if (unitNo < 0) {
        unitNo = ~unitNo;
        for (i = 0; i < 4; i++) {
            parts[i] = GLB_DATA->unkBD8[unitNo].unk20[6 + i];
        }
        parts[4] = GLB_DATA->unkBD8[unitNo].unk20[1];
        parts[5] = GLB_DATA->unkBD8[unitNo].unk20[2];
        parts[6] = GLB_DATA->unkBD8[unitNo].unk20[3];
        parts[7] = GLB_DATA->unkBD8[unitNo].unk20[4];
        parts[8] = GLB_DATA->unkBD8[unitNo].unk20[5];
    } else {
        for (i = 0; i < 4; i++) {
            parts[i] = GLB_DATA->unk1DA8[unitNo].unk52[6 + i];
        }
        parts[4] = GLB_DATA->unk1DA8[unitNo].unk52[1];
        parts[5] = GLB_DATA->unk1DA8[unitNo].unk52[2];
        parts[6] = GLB_DATA->unk1DA8[unitNo].unk52[3];
        parts[7] = GLB_DATA->unk1DA8[unitNo].unk52[4];
        parts[8] = GLB_DATA->unk1DA8[unitNo].unk52[5];
    }
    if (counts != NULL) {
        memset(counts, 0, 13);
        for (i = 0; i < 9; i++) {
            if (parts[i] != 0xFFFF) {
                counts[GLB_PARTS_TBL[GLB_DATA->unk22FC[parts[i]].unk20].unk0]++;
            }
        }
    }
}
