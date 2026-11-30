#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefRec5F01F0 { u8 unk0; u8 unk1; u8 unk2; u8 pad3; u16 unk4; u16 unk6; s32 unk8; s32 unkC; u8 unk10; u8 pad11[3]; } SefRec5F01F0;
typedef struct SefWeaponFileRec { u16 modelFile; u16 texFile; } SefWeaponFileRec;
extern SefWeaponFileRec D_005A3680[];
extern u8 D_005A4778[];
extern u32 D_005A49B8[];
/* code */
/* Loads (custom) or reuses (kakuto) a unit's weapon model and joints it to the unit's model. */
void SEF_WeaponDispCustomMS(u8 unit, u16 weapon, u8 disp, u8 type, u8 mode)
{
    SefRec5F01F0 *rec;
    B3dModel *model;
    s32 index;
    s32 offset;
    u16 texFile;
    u16 modelFile;
    u32 color;
    s32 node;
    s32 alphaNode;

    rec = &D_005F01F0[unit];
    if (weapon == 0xFFFF) {
        return;
    }
    if (type) {
        if ((rec->unk0 & 0x10) && rec->unk4 == weapon) {
            return;
        }
        offset = 0x1B8;
        if (disp) {
            offset = 0;
        }
        index = weapon + offset;
        alphaNode = 0x64;
        texFile = D_005A3680[index].texFile;
        rec->unkC = B3D_SetTextureDictionary(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(texFile))), unit + 0x109);
        modelFile = D_005A3680[index].modelFile;
        rec->unk8 = B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(modelFile))), rec->unkC, unit + 0x68);
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(texFile)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(texFile)));
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(modelFile)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(modelFile)));
        node = D_005A4778[index];
        rec->unk0 = (rec->unk0 & 0xE7) | 0x10;
    } else {
        if (rec->unk0 & 8) {
            return;
        }
        if (SES_KakutoFileLoadCheck(weapon + 0x19C) != 1) {
            rec->unk8 = 0xFFFF;
            rec->unk4 = 0xFFFF;
            return;
        }
        rec->unk8 = unit + 0x22;
        node = D_005A4778[weapon];
        color = GLB_DATA->unkBFA8[weapon].unk14 >> 5;
        if (color != 7) {
            B3D_ModelSetMaterialColorInFrame((s32)&D_005A49B8[color], 7, unit + 0x22, 0x98);
        }
        alphaNode = 0x65;
        rec->unk0 = (rec->unk0 & 0xE7) | 8;
    }
    model = B3D_GetModel(rec->unk8);
    model->unkE = 1;
    model->unk8 = 0;
    B3D_JointModel(SES_GetModelID(unit), rec->unk8, node, node);
    if (!mode) {
        rec->unk10 = 4;
        rec->unk0 |= 2;
        B3D_ModelSetNodeAlpha(rec->unk8, alphaNode, 1);
        B3D_ModelSetMaterialAlpha(0, rec->unk8, -1);
    }
    rec->unk1 = node;
    rec->unk4 = weapon;
    rec->unk0 |= 1;
}
