#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsSlot {
    u8 unk0;
    u8 unk1;
    u16 unk2[3][16];
    u8 unk62[16];
    s8 unk72[16];
    u16 unk82[3][16];
    u8 unkE2[16];
    s16 unkF2[16];
    s8 unk112[16];
} LdmsSlot;
typedef struct LdmsJointInfo { u8 type; u8 sub; } LdmsJointInfo;
typedef struct {
    u8 pad0[6];
    u16 unk6[8];
} UnitEquipInfo;
typedef struct LdmsRemItemInfo { u16 equipNo; u8 pad2[2]; u32 unk4[9]; } LdmsRemItemInfo;
typedef struct LdmsRemEquipInfo { u32 unk0[3]; u8 padC[2]; u8 jointType; u8 padF; u32 unk10[4]; } LdmsRemEquipInfo;
typedef struct LdmsRemFixedData {
    u8 pad0[0x231C];
    LdmsRemItemInfo item[1001];
    u8 padBF84[0x24];
    LdmsRemEquipInfo equip[440];
} LdmsRemFixedData;
#define LDMS_REM_FIXED ((LdmsRemFixedData *)0x01FDD000)
extern s32 B3D_RemoveGeometry(s32 id, s32 node);
extern s32 B3D_RemoveChildModel(s32 id);
extern s32 B3D_DelModel(s32 handle);
extern s32 B3D_ModelSetNodeDisp(s32 handle, s32 nodeID, s32 disp);
extern s32 B3D_DelTextureDictionary(s32 handle);
extern LdmsSlot D_004EF790[3];
extern LdmsJointInfo D_004EFB00[];
extern u8 D_004EFB08[];
extern s8 D_00286FB0[];
extern s8 D_00286FC0[];
extern s8 D_00286FC8[];
extern s8 D_00286FD0[];
extern u8 D_00286FD8[][9];
extern u8 D_00287138[][8];
extern u8 D_00287270[];
extern u8 D_002872A0[];
extern u8 D_002872D0[][5];
extern u8 D_002873C8[][5];
extern u8 D_00287970[];
extern u8 D_00286608[][3];
extern u8 D_00286680[][3];
/* code */
/* Removes the geometry/sub-models that part slot `slot` added to unit `unit`'s model, then frees the slot's texture dictionary. */
void func_0012DD58(UnitEquipInfo *info, u8 unit, u8 slot)
{
    u16 body;
    u16 part;
    u16 word;
    LdmsJointInfo *joint;
    s32 isMs;
    s32 model;
    s32 txd;
    s32 used;
    s32 i;
    u8 j;

    body = D_004EF790[unit].unk2[0][0];
    part = D_004EF790[unit].unk2[0][slot];
    joint = &D_004EFB00[unit];
    switch (slot) {
    case 0:
        for (j = 0; j < 9; j++) {
            if (D_00286FD8[part][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FB0[j]);
            }
        }
        isMs = part < 0x10C;
        txd = unit * 22 + 0x10;
        model = unit * 6 + 4;
        for (i = 0; i < 3; i++) {
            if (isMs) {
                used = D_00286608[part][i];
            } else {
                used = D_00286680[part - 0x10C][i];
            }
            if (used) {
                if (joint->type == 2) {
                    B3D_RemoveChildModel(model);
                } else if (joint->type == 1) {
                    B3D_RemoveChildModel(model + joint->sub);
                }
                B3D_DelModel(model);
                B3D_DelTextureDictionary(txd);
                if (isMs) {
                    B3D_DelModel(model + joint->sub);
                    B3D_DelTextureDictionary(txd + joint->sub);
                }
                txd++;
                model++;
            }
        }
        joint->type = 0;
        joint->sub = 0;
        break;
    case 1:
        for (j = 0; j < 8; j++) {
            if (D_00287138[part - 0x27][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FC0[j]);
            }
        }
        break;
    case 2:
        for (j = 0; j < 5; j++) {
            if (D_002873C8[part - 0x7F][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FD0[j]);
            }
        }
        break;
    case 3:
        for (j = 0; j < 5; j++) {
            if (D_002872D0[part - 0x4E][j] == 1) {
                B3D_RemoveGeometry(unit + 1, D_00286FC8[j]);
            }
        }
        break;
    case 4:
        if (D_002872A0[part - 0xDD] == 1) {
            B3D_RemoveGeometry(unit + 1, 0x14);
        }
        break;
    case 5:
        if (D_00287270[part - 0xAE] == 1) {
            B3D_RemoveGeometry(unit + 1, 0x13);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        word = info->unk6[unit];
        if ((word & 0x3FFF) >= 0x1A) {
            if ((word & 0x3FFF) < 0x47) {
                return;
            }
            if ((word >> 14) == 2) {
                return;
            }
        }
        if (LDMS_REM_FIXED->equip[LDMS_REM_FIXED->item[part].equipNo].jointType < 2) {
            B3D_RemoveChildModel(unit + 0x16);
            B3D_DelModel(unit + 0x16);
        } else if ((word & 0xC000) == 0) {
            part -= 0x19C;
            if (part >= 0x17) {
                part += 0x1A1;
            }
            B3D_RemoveGeometry(unit + 1, D_00287970[part]);
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        B3D_RemoveGeometry(unit + 1, 6);
        if (part >= 0x16B && part <= 0x173) {
            if (body != 0xFFFF && D_00286FD8[body][2] == 1) {
                B3D_ModelSetNodeDisp(unit + 1, 4, 0);
            }
            D_004EFB08[unit] = 1;
            if (part == 0x16E) {
                B3D_RemoveGeometry(unit + 1, 0x28);
                B3D_RemoveGeometry(unit + 1, 0x29);
                B3D_RemoveGeometry(unit + 1, 0x2A);
                B3D_RemoveGeometry(unit + 1, 0x2B);
            }
        }
        break;
    }
    txd = unit * 22 + slot;
    B3D_DelTextureDictionary(txd);
}
