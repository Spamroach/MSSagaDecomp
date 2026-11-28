#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 pad9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x104]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern s32 D_005DEFB8[11];
extern s32 SES_GetModelID(u8 slot);
extern void func_0053EB28(u8 slot, u8 mode);
/* code */
/* Steps the alpha fade-out / fade-in of the unit models; when a fade ends, hides the model or shows the replacement one. */
void func_00536200(void)
{
    SesUnitEffect *effect = D_005DE7D8;
    B3dModel *model;
    s32 handle;
    f32 alpha;
    s32 i;

    for (i = 0; i < 11; effect++, i++) {
        if (effect->unk2 == 0xFF || !(effect->unk0 & 0x18)) {
            continue;
        }
        effect->unk7--;
        handle = D_005DF058[i].modelID;
        if (effect->unk0 & 8) {
            alpha = 256.0f / effect->unk8 * effect->unk7;
        } else if (effect->unk0 & 0x10) {
            alpha = 256.0f / effect->unk8 * (effect->unk8 - effect->unk7);
        }
        B3D_ModelSetMaterialAlpha(alpha, handle, -1);
        if (effect->unk7 != 0) {
            continue;
        }
        B3D_ModelSetNodeAlpha(handle, -1, 1);
        model = B3D_GetModel(handle);
        if (effect->unk0 & 8) {
            model->unkE &= ~1;
        } else {
            B3D_ModelSetMaterialAlpha(0xFF, SES_GetModelID(i), -1);
            model = B3D_GetModel(D_005DEFB8[i]);
            model->unkE |= 1;
            func_0053EB28(i, 1);
        }
        effect->unk0 &= ~0x18;
    }
}
