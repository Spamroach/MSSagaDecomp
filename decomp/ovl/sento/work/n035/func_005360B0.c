#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 pad9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x104]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern B3dV3d D_005950A8;
extern f32 sesPlaySpeed;
/* code */
/* Spins the unit models whose effect slot has a pending rotation, until its timer runs out. */
void func_005360B0(void)
{
    B3dV3d up = { 0.0f, 1.0f, 0.0f };
    B3dV3d down = { 0.0f, -1.0f, 0.0f };
    SesUnitEffect *effect = D_005DE7D8;
    SesModelEntry *entry = D_005DF058;
    B3dModel *model;
    f32 turn;

    do {
        if (effect->unk2 != 0xFF && (effect->unk0 & 4)) {
            model = B3D_GetModel(entry->modelID);
            turn = effect->unk4C;
            if (turn > 0.0f) {
                B3D_RotateObject(model->matrix, &D_005950A8, &up, turn, 0);
            } else {
                B3D_RotateObject(model->matrix, &D_005950A8, &down, 0.0f - turn, 0);
            }
            effect->unk50 -= sesPlaySpeed;
            if (effect->unk50 <= 0.0f) {
                effect->unk0 &= ~4;
            }
        }
        entry++;
        effect++;
    } while ((s32)entry < (s32)&D_005DF058[11]);
}
