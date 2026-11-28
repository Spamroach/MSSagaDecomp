#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 pad8[2]; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x104]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
typedef struct SesSeSlot { s32 id; s32 owner; } SesSeSlot;
typedef void (*SesActionFunc)(u8 no);
typedef struct SesActionNode { u8 unk0; u8 unk1; u8 unit; u8 target; u16 kind; s16 unk6; s16 unk8; u16 entryNo; s16 actionNo; u8 padE[2]; f32 startFrame; u8 next; u8 pad15[3]; SesActionFunc func; } SesActionNode;
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[2]; u8 unk12; u8 pad13[0x15]; u8 unk28; u8 pad29[9]; u8 unk32; u8 pad33[0x35]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActResult;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern u8 D_005E1C78[];
extern u8 D_005E0CE0[11];
extern SesSeSlot D_005E0EB8[4];
extern u8 D_005E1118;
extern u8 D_005E1119;
extern u8 D_005E111A;
extern u8 D_005E1120[100];
extern SesActionNode D_005E1188[100];
extern SentoActResult actionResult[];
extern void SEB_ResetBgLightColor(void);
extern void SEF_WeaponDispChange(u8 unit, u16 weapon, s32 arg2, s32 arg3, s32 arg4);
extern s32 SES_GetModelID(u8 slot);
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
extern s32 func_0053D8D8(u8 id);
/* code */
/* End of a fighting action node: waits for the node's frames and its ADX voice, resets the units'
 * motions and weapons, restores the background light, then frees the node. */
void func_005528B0(u8 no)
{
    u16 items[8];
    s16 kinds[8];
    SesActionNode *node;
    SentoActResult *result = actionResult;
    SesUnitEffect *effect;
    SesModelEntry *entry;
    u8 unit;
    s32 i;
    u8 slot;
    s32 num;
    u8 mode;
    SesActionNode *prev;

    node = &D_005E1188[no];
    unit = node->unit;
    if (node->startFrame > 0.0f) {
        node->startFrame -= 1.0f;
        if (node->startFrame > 0.0f) {
            return;
        }
    }

    if (D_005E0EB8[0].id >= 0xE3 && D_005E0EB8[0].id < 0xE8 && D_005E0EB8[0].owner == unit) {
        if (SNDDRV_GetStat(D_005E0EB8[0].id) != 4 && SNDDRV_GetStat(D_005E0EB8[0].id) != 0) {
            return;
        }
        if (D_005E0EB8[0].id != D_005E0EB8[1].id) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
        }
        D_005E0EB8[0].id = -1;
    } else if (D_005E0EB8[1].id >= 0xE3 && D_005E0EB8[1].id < 0xE8 && D_005E0EB8[1].owner == unit) {
        if (SNDDRV_GetStat(D_005E0EB8[1].id) != 4 && SNDDRV_GetStat(D_005E0EB8[1].id) != 0) {
            return;
        }
        if (D_005E0EB8[1].id != D_005E0EB8[0].id) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
        }
        D_005E0EB8[1].id = -1;
    }

    for (i = 0; i < 8; i++, result++) {
        if (result->chara[0] == unit) {
            break;
        }
    }

    if (unit < 6) {
        for (slot = 0; slot < 6; slot++) {
            entry = &D_005DF058[slot];
            effect = &D_005DE7D8[slot];
            if (entry->modelID == 0xFFFFFFFF) {
                continue;
            }
            if (slot == unit) {
                i = 0;
                num = SentoNaibu_GetSobiBuki(slot, items, (u16 *)kinds);
                for (; i < num; i++) {
                    if (kinds[i] == 0 && SES_KakutoFileLoadCheck(items[i]) == 1) {
                        SEF_WeaponDispChange(unit, GLB_DATA->unk22FC[(s16)items[i]].unk20, 1, 0, 0);
                        break;
                    }
                }
                if (i == num) {
                    SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                }
                func_0053C930(unit, 0, 1, 0xFF);
            } else {
                if (effect->flags & 1) {
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    effect->flags |= 0x80;
                }
                if (!(effect->flags & 2) && (effect->flags & 4)) {
                    effect->flags |= 0x80;
                }
            }
        }
        for (slot = 6; slot < 11; slot++) {
            if (D_005E1C78[slot] & 0x81) {
                continue;
            }
            if (B3D_GetModel(SES_GetModelID(slot))->unkE & 1) {
                mode = D_005E0CE0[slot];
                if (mode == 1) {
                    if (func_0053D8D8(slot) != 2) {
                        func_0053C930(slot, 9, 1, 0xFF);
                    } else {
                        func_0053C930(slot, 2, 1, 0xFF);
                    }
                } else if (mode == 2) {
                    if (func_0053D8D8(slot) != 2) {
                        func_0053C930(slot, 0xC, 1, 0xFF);
                    } else {
                        func_0053C930(slot, 2, 1, 0xFF);
                    }
                } else {
                    func_0053C930(slot, 0, 1, 0xFF);
                }
            }
        }
    } else {
        for (slot = 6; slot < 11; slot++) {
            effect = &D_005DE7D8[slot];
            if (D_005E1C78[slot] & 0x81) {
                continue;
            }
            if (slot == unit) {
                if (func_0053D8D8(slot) != 2) {
                    i = 0;
                    num = SentoNaibu_GetSobiBuki(slot, items, (u16 *)kinds);
                    for (; i < num; i++) {
                        if (kinds[i] == 0 && SES_KakutoFileLoadCheck(items[i]) == 1) {
                            SEF_WeaponDispChange(unit, GLB_DATA->unk22FC[(s16)items[i]].unk20, 1, 0, 0);
                            break;
                        }
                    }
                    if (i == num) {
                        SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                    }
                }
                func_0053C930(unit, 0, 1, 0xFF);
            } else {
                if (effect->flags & 1) {
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    effect->flags |= 0x80;
                }
                if (!(effect->flags & 2) && (effect->flags & 4)) {
                    effect->flags |= 0x80;
                }
            }
        }
        for (slot = 0; slot < 6; slot++) {
            entry = &D_005DF058[slot];
            if (entry->modelID == 0xFFFFFFFF) {
                continue;
            }
            if ((B3D_GetModel(SES_GetModelID(slot))->unkE & 1) && !(D_005E1C78[slot] & 0x81)) {
                if (D_005E0CE0[slot] == 1) {
                    func_0053C930(slot, 9, 1, 0xFF);
                } else if (D_005E0CE0[slot] == 2) {
                    func_0053C930(slot, 0xC, 1, 0xFF);
                } else {
                    func_0053C930(slot, 0, 1, 0xFF);
                }
            }
        }
    }
    SEB_ResetBgLightColor();

    /* Return the node to the free list and unlink it from the active list. */
    D_005E1120[no] = D_005E111A;
    D_005E111A = no;
    if (D_005E1119 == no) {
        if (node->next != 0xFF) {
            D_005E1119 = node->next;
        } else {
            D_005E1119 = 0xFF;
        }
    } else {
        prev = &D_005E1188[D_005E1119];
        while (1) {
            if (prev->next == no) {
                prev->next = node->next;
                break;
            }
            prev = &D_005E1188[prev->next];
        }
    }
    D_005E1118--;
}
