#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Counts how many party units and MS currently have the part itemNo equipped. */
s32 func_0056EB58(s32 itemNo)
{
    GlbRec1DA8 *unit;
    GlbRecBD8 *ms;
    s32 count;
    s32 i;
    s32 j;
    u8 unitNo;

    count = 0;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            unitNo = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;
            if (unitNo != 0xFF) {
                unit = &GLB_DATA->unk1DA8[unitNo];
                if (unit->unk52[0] == itemNo) count++;
                if (unit->unk52[1] == itemNo) count++;
                if (unit->unk52[2] == itemNo) count++;
                if (unit->unk52[3] == itemNo) count++;
                if (unit->unk52[4] == itemNo) count++;
                if (unit->unk52[5] == itemNo) count++;
                for (j = 6; j < 10; j++) {
                    if (unit->unk52[j] == itemNo) count++;
                }
            }
        }
    }
    for (i = 0; i < 45; i++) {
        ms = &GLB_DATA->unkBD8[i];
        if (ms->unk20[0] != 0xFFFF) {
                if (ms->unk20[0] == itemNo) count++;
                if (ms->unk20[1] == itemNo) count++;
                if (ms->unk20[2] == itemNo) count++;
                if (ms->unk20[3] == itemNo) count++;
                if (ms->unk20[4] == itemNo) count++;
                if (ms->unk20[5] == itemNo) count++;
                for (j = 6; j < 10; j++) {
                    if (ms->unk20[j] == itemNo) count++;
                }
        }
    }
    return count;
}
