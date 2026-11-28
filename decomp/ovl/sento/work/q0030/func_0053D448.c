#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 unk9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[3]; s32 motion[3]; u8 pad118[0x10]; } SesModelEntry;
typedef struct SesFadeFlag { u8 unk0; u8 unk1; u16 unk2; } SesFadeFlag;
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesModelAnim { u8 pad0[0xE]; u16 flags; u8 pad10[0x18]; s16 anim; s16 nextAnim; s32 unk2C; f32 duration; f32 time; f32 speed; } SesModelAnim;
extern SesUnitEffect D_005DE7D8[];
extern SesModelEntry D_005DF058[11];
extern SesFadeFlag D_00595750[][3];
extern SesFadeFlag D_00595BB0[][3];
extern SesLink D_005954F0[];
extern u8 D_005960F0[];
extern SesLink D_005962F8[][34];
extern s32 func_0053D8D8(u8 id);
/* code */
/* Starts animation step `step` of a battle model's current motion and sets the unit's play speed and frame count. */
void func_0053D448(u8 unit, u8 step, u8 flags, u8 arg3, u8 arg4)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;
    GlbRec1BAE8 *ms;
    u8 kind;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    entry->unk108 = step;
    model->anim = entry->motion[step];
    model->unk2C = 0;
    model->duration = B3D_GetAnimationDuration(entry->motion[step]);
    model->speed = 1.0f;
    model->time = 0;
    effect->unk0 |= 1;
    if (unit < 6 || func_0053D8D8(unit) != 2) {
        effect->unk18 = D_005954F0[D_00595750[effect->unkC][step].unk2].unk0;
    } else {
        ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
        kind = D_005960F0[ms->unk3A[0] - 0x10C];
        effect->unk18 = D_005962F8[kind][D_00595BB0[effect->unkC][step].unk2].unk0;
    }
    effect->unk10 = model->duration / effect->unk18;
    effect->unk24 = arg3;
    effect->unk14 = 0;
    if (arg4 != 0xFF) {
        effect->unk1C = arg4;
    } else if (unit < 6 || func_0053D8D8(unit) != 2) {
        effect->unk1C = D_00595750[effect->unkC][step].unk1;
    } else {
        effect->unk1C = D_00595BB0[effect->unkC][step].unk1;
    }
    if (flags & 2) {
        effect->unk20 = effect->unk1C;
        effect->unk0 |= flags;
    } else {
        effect->unk0 &= ~2;
    }
}
