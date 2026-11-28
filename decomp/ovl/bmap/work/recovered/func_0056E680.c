#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapPartsShopWork { s16 unk0; s16 state; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s16 unkC; s16 chara; u8 pad10[6]; u16 itemNo; s16 slot; s16 unk1A; u8 pad1C[4]; s32 result; s32 cursor; s32 cancel; u8 pad2C[0x14]; u16 flags; u16 flags2; s32 msgId; s32 msgBase; u8 pad4C[2]; s16 msFreed; s16 errMsg; u8 pad52[4]; s16 unk56; s16 unk58; } BmapPartsShopWork;
typedef struct BmapAutoEquipBest { s32 score; s32 itemNo; s32 slot; s32 serial; } BmapAutoEquipBest;
extern void MSDispWindow_Refresh(void);
extern s32 func_0056DB90(s16 chara);
extern s32 func_0056DEE8(s32 chara, s32 slot, s32 itemNo, u16 *buf);
extern s32 func_0056E1C8(BmapPartsShopWork *work, s32 chara, s32 slot, s32 itemNo, u16 *buf, s32 arg5, s32 arg6, s32 arg7);
extern s32 func_0056EB58(s32 itemNo);
extern void func_69B298(u8 unitNo, s8 slot);
/* code */
/* Auto-equip: take off everything, then equip the best owned part for every slot of the unit. */
void func_0056E680(BmapPartsShopWork *work)
{
    BmapAutoEquipBest best[6];
    GlbRec1DA8 *unit;
    GlbRecF6A8 *info;
    GlbRecBFA8 *equip;
    s32 i;
    s32 slot;
    s32 kind;
    s32 score;
    s32 newSlot;
    s32 result;
    u16 itemNo;
    register s16 unitNo;
    u8 flag;
    register s32 chara;

    chara = work->chara;
    __asm__ volatile ("" : : : "memory");
    unitNo = chara;
    if (chara < 0) {
        unitNo = ~chara;
        __asm__ volatile ("" : : : "memory");
        chara = work->chara;
    }
    __asm__ ("" : "+r"(chara));
    if (chara < 0) {
        unit = NULL;
    } else {
        unit = &GLB_DATA->unk1DA8[unitNo];
    }
    if (chara >= 0) {
        for (i = 5; i >= 0; i--) {
            itemNo = unit->unk22[i].part;
            if (itemNo != 0xFFFF) {
                equip = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
                flag = equip->unkF;
                if (equip->unkE != 5 && flag != 0 && itemNo != 0x264) {
                    func_69B298(func_0056DB90(unitNo), i);
                }
            }
        }
    }
    for (i = 8; i >= 0; i--) {
        func_0056E1C8(work, work->chara, i, 0xFFFF, NULL, 0, 1, 0);
    }
    for (i = 0; i < 6; i++) {
        best[i].score = 0x80000000;
        best[i].itemNo = 0xFFFF;
        best[i].serial = 0;
    }
    for (i = 0; i < 983; i++) {
        itemNo = GLB_DATA->unk4[i];
        if (itemNo == 0xFFFF) {
            continue;
        }
        if (GLB_DATA->unk22FC[itemNo].unk1F != 2) {
            continue;
        }
        info = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20];
        kind = info->unk0;
        if (kind < 1 || kind > 5) {
            continue;
        }
        score = (s16)info->unk2 + (s16)info->unk6 + (s16)info->unk8 + (s16)info->unkA + (s16)info->unkC;
        if (score < best[kind].score) {
            continue;
        }
        if (best[kind].score == score && best[kind].serial >= GLB_DATA->unk22FC[itemNo].unk24) {
            continue;
        }
        if ((s8)GLB_DATA->unk7B2[itemNo] <= func_0056EB58(itemNo)) {
            continue;
        }
        switch (kind) {
        case 1:
            newSlot = 8;
            break;
        case 2:
            newSlot = 6;
            break;
        case 3:
            newSlot = 7;
            break;
        case 4:
            newSlot = 4;
            break;
        case 5:
            newSlot = 5;
            break;
        }
        best[kind].score = score;
        best[kind].itemNo = itemNo;
        best[kind].slot = newSlot;
        best[kind].serial = GLB_DATA->unk22FC[itemNo].unk24;
    }
    for (i = 1; i < 6; i++) {
        if (best[i].itemNo != 0xFFFF) {
            func_0056E1C8(work, work->chara, best[i].slot, best[i].itemNo, NULL, 0, 0, 0);
        }
    }
    for (slot = 0; slot < 4; slot++) {
        best[0].itemNo = 0xFFFF;
        best[0].score = 0x80000000;
        for (i = 0; i < 983; i++) {
            itemNo = GLB_DATA->unk4[i];
            if (itemNo == 0xFFFF) {
                continue;
            }
            if (GLB_DATA->unk22FC[itemNo].unk1F != 2) {
                continue;
            }
            info = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20];
            if (info->unk0 < 6) {
                continue;
            }
            if ((s8)GLB_DATA->unk7B2[itemNo] <= func_0056EB58(itemNo)) {
                continue;
            }
            score = (s16)info->unk2 + (s16)info->unk6 + (s16)info->unk8 + (s16)info->unkA + (s16)info->unkC + (s8)info->unk4 * 50;
            if (best[0].score >= score) {
                continue;
            }
            result = func_0056DEE8(work->chara, slot, itemNo, NULL);
            if (result == -1 && func_0056E1C8(work, work->chara, slot, itemNo, NULL, 0, 0, 0) == -1) {
                best[0].score = score;
                best[0].itemNo = itemNo;
            }
        }
    }
    MSDispWindow_Refresh();
}
