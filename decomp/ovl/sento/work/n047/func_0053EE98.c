#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x104]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern B3dV3d D_005950C0[11];
extern B3dV3d D_00595098;
extern void SES_ClearModelCallback(u8 slot, u8 index);
/* code */
/* Turns the model back to face its home position and removes its pending model callback. */
void func_0053EE98(s32 modelID)
{
    B3dV3d target;
    B3dModel *model;
    SesUnitEffect *unit;
    s32 slot;

    for (slot = 0; slot < 11; slot++) {
        if (D_005DF058[slot].modelID == modelID) {
            break;
        }
    }
    model = B3D_GetModel(modelID);
    unit = &D_005DE7D8[slot];
    target.x = D_005950C0[unit->unk9].x;
    target.y = D_005950C0[unit->unk9].y;
    target.z = 0.0f;
    B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &target, &D_00595098);
    SES_ClearModelCallback(slot, unit->unkA);
    unit->unkA = 0xFF;
}
