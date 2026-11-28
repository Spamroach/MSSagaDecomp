#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct GlbUnitSobi { u16 ichi; u16 itemNo; } GlbUnitSobi;
typedef struct GlbCharaUnit { u8 pad0[0x12]; u8 unk12; u8 unk13; u8 unk14; s8 unk15; s16 unk16; s16 unk18; s16 unk1A; s16 unk1C; s16 unk1E; u8 pad20[2]; GlbUnitSobi sobi[6]; u8 pad3A[0x18]; u16 parts[6]; u16 weapons[4]; u8 pad66[0x16]; } GlbCharaUnit;
typedef struct GlbEnemyUnit { u8 pad0[0x22]; GlbUnitSobi sobi[6]; u16 parts[6]; u8 pad46[0x1E]; } GlbEnemyUnit;
typedef struct GlbItemInfo { u16 infoNo; u8 pad2[0x26]; } GlbItemInfo;
typedef struct GlbEquipInfo { u8 pad0[8]; u16 unk8; u16 unkA; u16 unkC; u8 unkE; u8 unkF; u8 pad10[0x10]; } GlbEquipInfo;
typedef struct GlbPartsInfo { u8 pad0[2]; s16 unk2; s8 unk4; u8 pad5; s16 unk6; s16 unk8; s16 unkA; s16 unkC; u16 unkE; s32 unk10; } GlbPartsInfo;
typedef struct GlbFixedData { u8 pad0[0x231C]; GlbItemInfo item[1001]; u8 padBF84[0x24]; GlbEquipInfo equip[440]; GlbPartsInfo parts[1]; } GlbFixedData;
#define GLB_FIXED ((GlbFixedData *)0x01FDD000)
static inline GlbFixedData *GLB_GetFixedData(void) { return GLB_FIXED; }
/* code */
/* Decides the mount position (sobi ichi) of the equipment in one slot of an enemy unit. */
void func_0051BAA8(GlbEnemyUnit *unit, s32 slot)
{
    u16 ichi;
    u16 equipNo;
    u16 partNo;
    s32 i;

    if (unit->sobi[slot].itemNo == 0xFFFF) {
        unit->sobi[slot].ichi = 0xFFFF;
        return;
    }
    equipNo = (&GLB_GetFixedData()->item[0])[unit->sobi[slot].itemNo].infoNo;
    switch (GLB_GetFixedData()->equip[equipNo].unkE) {
    case 0:
        ichi = 0;
        break;
    case 1:
        ichi = 1;
        break;
    case 2:
        ichi = 2;
        break;
    case 3:
        ichi = 4;
        for (i = 0; i < 6; i++) {
            if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                ichi = 3;
                break;
            }
        }
        break;
    case 4:
        ichi = 4;
        break;
    case 5:
        ichi = 5;
        if (GLB_GetFixedData()->equip[equipNo].unkF < 5 || GLB_GetFixedData()->equip[equipNo].unkF == 0x23) {
            ichi = 0;
        }
        if ((u8)(GLB_GetFixedData()->equip[equipNo].unkF - 0x1F) < 4) {
            if (unit->parts[4] != 0xFFFF) {
                if (GLB_GetFixedData()->parts[unit->parts[4]].unkE == unit->sobi[slot].itemNo) {
                    ichi = 4;
                    if (GLB_GetFixedData()->parts[unit->parts[3]].unkE == unit->sobi[slot].itemNo) {
                        for (i = 0; i < 6; i++) {
                            if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                                ichi = 3;
                                break;
                            }
                        }
                    }
                } else if (GLB_GetFixedData()->parts[unit->parts[3]].unkE == unit->sobi[slot].itemNo) {
                    ichi = 3;
                }
            } else {
                ichi = 4;
                for (i = 0; i < 6; i++) {
                    if (unit->sobi[i].itemNo != 0xFFFF && unit->sobi[i].ichi == 4) {
                        ichi = 3;
                        break;
                    }
                }
            }
        }
        break;
    }
    unit->sobi[slot].ichi = ichi;
}
