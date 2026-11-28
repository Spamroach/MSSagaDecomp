#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesUnitEffect { u16 unk0; u8 unk2; u8 effect[3]; u8 flags; u8 unk7; u8 unk8; u8 pad9; u8 unkA; u8 padB; u16 unkC; u8 padE[2]; f32 unk10; f32 unk14; f32 unk18; f32 unk1C; f32 unk20; u16 unk24; u8 pad26[2]; f32 unk28; f32 unk2C; f32 unk30; u8 pad34[0x18]; f32 unk4C; f32 unk50; u8 pad54[0x10]; } SesUnitEffect;
typedef struct SesModelEntry { s32 modelID; u8 pad4[0x104]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
typedef struct SesModelTime { u8 pad0[0x30]; f32 length; f32 time; } SesModelTime;
typedef struct SesFadeFlag { u8 unk0; u8 pad1[3]; } SesFadeFlag;
extern SesUnitEffect D_005DE7D8[];
extern SesUnitEffect D_005DEC28;
extern SesModelEntry D_005DF058[11];
extern SesFadeFlag D_00595750[][3];
extern SesFadeFlag D_00595BB0[][3];
extern f32 sesPlaySpeed;
extern s32 func_0053D8D8(u8 id);
extern void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3);
/* code */
/* Advances the per-unit model animation timers (and their shadow models) of the battle effect slots. */
void func_00535D00(void)
{
    SesModelEntry *entry = D_005DF058;
    SesUnitEffect *effect = D_005DE7D8;
    SesModelTime *model;
    SesModelTime *shadow;
    s32 i;

    for (i = 0; i < 11; i++, entry++, effect++) {
        if (effect->unk2 == 0xFF || !(effect->unk0 & 1)) {
            continue;
        }
        model = (SesModelTime *)B3D_GetModel(entry->modelID);
        shadow = (SesModelTime *)B3D_GetModel(i + 0x22);
        if (effect->unk1C > 0.0f) {
            effect->unk1C -= sesPlaySpeed;
            continue;
        }
        effect->unk14 += sesPlaySpeed;
        if (effect->unk14 < effect->unk18) {
            model->time = effect->unk10 * effect->unk14;
            if (effect->unk0 & 0x40) {
                shadow->time = model->time;
            }
        } else if (i < 6 || func_0053D8D8(i) != 2) {
            if ((D_00595750[effect->unkC][entry->unk108].unk0 & 1) || effect->unk24 == 0xFF) {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
                goto copy_shadow;
            }
            if (effect->unk24 == 0 || --effect->unk24 == 0) {
                if (effect->unkC == 6) {
                    func_0053C930(i, 7, 1, 0xFF);
                } else {
                    model->time = model->length;
                    if (effect->unk0 & 0x40) {
                        shadow->time = model->time;
                    }
                }
            } else {
                model->time = 0.0f;
                if (effect->unk0 & 0x40) {
                    shadow->time = 0.0f;
                }
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
            }
        } else {
            if ((D_00595BB0[effect->unkC][entry->unk108].unk0 & 1) || effect->unk24 == 0xFF) {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                goto copy_shadow;
            }
            if (effect->unk24 == 0 || --effect->unk24 == 0) {
                model->time = model->length;
                if (effect->unk0 & 0x40) {
                    shadow->time = model->time;
                }
            } else {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
            copy_shadow:
                if (effect->unk0 & 0x40) {
                    shadow->time = model->time;
                }
            }
        }
    }

    effect = &D_005DEC28;
    if (effect->unk0 & 1) {
        model = (SesModelTime *)B3D_GetModel(0x16);
        if (((B3dModel *)model)->unkE & 1) {
            if (effect->unk1C > 0.0f) {
                effect->unk1C -= sesPlaySpeed;
                return;
            }
            effect->unk14 += sesPlaySpeed;
            if (effect->unk14 < effect->unk18) {
                model->time = effect->unk10 * effect->unk14;
            } else if (effect->unk24 != 0xFF) {
                if (effect->unk24 == 0 || --effect->unk24 == 0) {
                    model->time = model->length;
                } else {
                    model->time = 0.0f;
                    effect->unk14 = 0.0f;
                    if (effect->unk0 & 2) {
                        effect->unk1C = effect->unk20;
                    }
                }
            } else {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
            }
        }
    }
}
