#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct TownPartsHenkoParam { u16 msNo; u16 newItemNo; s8 kind; s8 slot; s32 unk8; } TownPartsHenkoParam;
#define GLB_EQUIP_TBL ((GlbRecBFA8 *)0x01FE8FA8)
typedef struct BmapRemovedPart { u16 type; u16 part; } BmapRemovedPart;
extern void TownNaibu_MsPartsHenko(TownPartsHenkoParam *param);
extern s32 func_0056D8F8(s32 unitNo, s32 slot);
extern u16 func_0056D930(s32 unitNo, s32 slot);
extern void func_0056D968(s32 unitNo, s32 *parts, u8 *counts);
extern s32 func_0056DB90(s32 unitNo);
extern void func_69B298(u8 unitNo, s8 slot);
extern s32 func_69EAB8(s32 equipBits, u16 itemNo, u16 oldItemNo, u16 itemNo2, s32 hand);
/* code */
/* Puts item `itemNo` into equipment slot `slot` of a unit (0xFFFF takes the part off). Returns -1, or a message number for a conflict (out[] lists the items involved); with force the change is made anyway (conflicting parts are taken off), checkOnly only checks. */
s32 func_0056E1C8(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *out, s32 redraw, s32 force, s32 checkOnly)
{
    s32 parts[9];
    u8 counts[13];
    s16 henkoResult[1];
    s32 msNo;
    s32 result;
    s32 i;

    msNo = chara;
    if (msNo < 0) {
        msNo = -msNo - 1;
    }
    result = -1;
    if (out != NULL) {
        for (i = 0; i < 9; i++) {
            out[i] = 0xFFFF;
        }
    }
    func_0056D968(chara, parts, counts);
    if (itemNo == 0xFFFF) {
        if (parts[slot] == itemNo) {
            return -1;
        }
        for (i = 0; i < 6; i++) {
            switch (func_0056D8F8(chara, i)) {
            case 0:
            case 1:
            case 3:
                if (slot == 6) {
                    result = 0x20;
                }
                break;
            case 4:
                if (slot == 7) {
                    result = 0x21;
                }
                break;
            }
            if (result != -1) {
                break;
            }
        }
        if (result != -1) {
            if (out != NULL) {
                out[0] = parts[slot];
            }
        }
    } else if (slot != 8) {
        BmapRemovedPart removed[6];
        GlbRecBFA8 *equip;
        s32 count;
        u16 part;
        s32 hand;
        u8 equipKind;
        s32 equipBits;
        s32 j;

        count = 1;
        if (out != NULL) {
            out[0] = itemNo;
        }
        for (i = 0; i < 6; i++) {
            removed[i].type = 0xFFFF;
            hand = -1;
            removed[i].part = 0xFFFF;
            part = func_0056D930(chara, i);
            if (part != 0xFFFF) {
                equip = &GLB_EQUIP_TBL[GLB_DATA->unk22FC[part].unk20];
                equipBits = equip->unk10;
                equipKind = equip->unkE;
                switch (func_0056D8F8(chara, i)) {
                case 3:
                    hand = 0;
                    break;
                case 4:
                    hand = 1;
                    break;
                }
                if (hand < 0) {
                    if (equipKind < 2) {
                        hand = 0;
                    } else if (equipKind == 4) {
                        hand = 1;
                    }
                }
                if (func_69EAB8(equipBits, itemNo, 0xFFFF, itemNo, hand) >= 0) {
                    if (out != NULL && count < 8) {
                        out[count] = part;
                        count++;
                    }
                    if ((work->flags & 1) && force != 0 && out == NULL) {
                        removed[i].type = func_0056D8F8(chara, i);
                        removed[i].part = part;
                    }
                    result = 0x1F;
                }
            }
        }
        for (i = 0; i < 6; i++) {
            if (removed[i].part != 0xFFFF) {
                for (j = 0; j < 6; j++) {
                    part = func_0056D930(chara, j);
                    if (part != 0xFFFF && part == removed[i].part && func_0056D8F8(chara, j) == removed[i].type) {
                        func_69B298(func_0056DB90(msNo), j);
                    }
                }
            }
        }
    }
    if (force != 0 || result == -1) {
        henkoResult[0] = -1;
        if (checkOnly == 0) {
            TownPartsHenkoParam param;

            param.msNo = msNo;
            param.kind = (u32)chara >> 31;
            param.slot = slot;
            param.unk8 = (s32)henkoResult;
            param.newItemNo = itemNo;
            TownNaibu_MsPartsHenko(&param);
            if (work->unk4 == 2) {
                work->msFreed = 1;
            }
            if (redraw != 0 && itemNo != 0xFFFF) {
                work->unk56 = 6;
                work->unk58 = 0x100;
            }
        }
        return -1;
    }
    return result;
}
