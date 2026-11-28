#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
#define GLB_PARTS_TBL ((GlbRecF6A8 *)0x01FEC6A8)
extern void func_0056D968(s32 unitNo, s32 *parts, u8 *counts);
extern s32 func_0056DAF0(s32 *parts, s32 skip, s32 itemNo);
/* code */
/* Checks whether item `itemNo` can be put into equipment slot `slot` of a unit: returns -1 if fine, else a message number (0x18 no room, 0x19-0x1C pair conflict, 0x1D/0x1E pair complete); out gets the item and its paired item. */
s32 func_0056DEE8(s32 unitNo, s32 slot, s32 itemNo, u16 *out)
{
    s32 items[9];
    s8 kindCount[13];
    s32 result;
    s32 pairKind;
    s32 sameKind;
    s32 i;

    if (itemNo == 0xFFFF) {
        return -1;
    }
    result = -1;
    if (out != NULL) {
        for (i = 0; i < 3; i++) {
            out[i] = 0xFFFF;
        }
    }
    if (slot < 4) {
        func_0056D968(unitNo, items, (u8 *)kindCount);
        if (func_0056DAF0(items, slot, itemNo) == 0) {
            result = 0x18;
        } else {
            pairKind = -1;
            sameKind = 0;
            if (out != NULL) {
                out[0] = itemNo;
            }
            if (items[slot] != 0xFFFF) {
                sameKind = GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk0 == GLB_PARTS_TBL[GLB_DATA->unk22FC[items[slot]].unk20].unk0;
            }
            switch (GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk0) {
            case 7:
                if (!sameKind && kindCount[7] != 0) {
                    result = 0x19;
                } else {
                    pairKind = 9;
                }
                break;
            case 8:
                if (!sameKind && kindCount[8] != 0) {
                    result = 0x1A;
                } else {
                    pairKind = 10;
                }
                break;
            case 9:
                if (!sameKind && kindCount[9] != 0) {
                    result = 0x1B;
                } else {
                    pairKind = 7;
                }
                break;
            case 10:
                if (!sameKind && kindCount[10] != 0) {
                    result = 0x1C;
                } else {
                    pairKind = 8;
                }
                break;
            }
            if (pairKind < 0) {
                return result;
            }
            for (i = 0; i < 4; i++) {
                if (items[i] != 0xFFFF && i != slot && GLB_PARTS_TBL[GLB_DATA->unk22FC[items[i]].unk20].unk0 == pairKind) {
                    if (out != NULL) {
                        out[1] = items[i];
                    }
                    kindCount[GLB_PARTS_TBL[GLB_DATA->unk22FC[itemNo].unk20].unk0]++;
                    if (kindCount[7] && kindCount[9]) {
                        result = 0x1D;
                    } else if (kindCount[8] && kindCount[10]) {
                        result = 0x1E;
                    }
                }
            }
        }
    }
    return result;
}
