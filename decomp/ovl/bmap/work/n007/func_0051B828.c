#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Status values of an MS without the bonuses of the listed equipment items it has fitted. */
void func_0051B828(u16 msNo, s32 *out, s32 arg2)
{
    u16 *itemList = (u16 *)arg2;
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
    s32 sumC = 0;
    s32 sumA = 0;
    s32 sum8 = 0;
    s32 i;
    s32 j;
    s32 found;

    for (i = 0; i < 4 && itemList[i] != 0xFFFF; i++) {
        found = 0;
        for (j = 0; j < 6; j++) {
            if (ms->unk22[j].part == itemList[i]) {
                found = 1;
                break;
            }
        }
        if (found) {
            GlbRecBFA8 *equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemList[i]].unk20];

            sum8 += (s16)equip->unk8;
            sumA += (s16)equip->unkA;
            sumC += (s16)equip->unkC;
        }
    }
    out[0] = (s16)ms->unk16[1] - sum8;
    out[1] = (s16)ms->unk16[2];
    out[2] = (s16)ms->unk16[3] - sumA;
    out[3] = (s16)ms->unk16[4] - sumC;
}
