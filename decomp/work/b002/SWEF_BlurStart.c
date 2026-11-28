#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefBlurPreset {
    f32 blend[3];
    f32 unkC;
    f32 unk10;
    f32 wind[3];
    f32 unk20;
    f32 unk24;
    u8 r;
    u8 g;
    u8 b;
    u8 a;
    f32 unk2C;
} SwefBlurPreset;
typedef struct SwefBlurPresetSmall {
    f32 blend[3];
    f32 unkC;
    f32 unk10;
    f32 wind[3];
} SwefBlurPresetSmall;
extern SwefBlurPresetSmall D_002858B8[];
extern SwefBlurPreset D_002859E8[];
extern s32 SWEF_BlurParam_Shake(f32 shakeX, f32 shakeY);
extern s32 SWEF_BlurParam_Emit(s32 x, s32 y, f32 scaleX, f32 scaleY);
extern s32 SWEF_BlurParam_BlendMode(s32 mode, s32 subMode);
extern s32 SWEF_BlurParam_Wind(f32 windX, f32 windY, f32 windZ);
extern s32 SWEF_BlurParam_Rotate(s32 centerX, s32 centerY, f32 rotate0, f32 rotate1);
extern s32 SWEF_BlurParam_Color(u8 r, u8 g, u8 b, u8 a);
/* SWEF_BlurParam_Emit as this caller sees it: the scales come before the position. */
typedef s32 (*SwefBlurEmitFunc)(f32 scaleX, f32 scaleY, s32 x, s32 y);
/* code */
/* Starts a blur effect from preset type 0-16 (0-8 simple presets, 9-16 full presets). */
s32 SWEF_BlurStart(u32 type)
{
    SwefBlurPreset *preset;
    s32 simple;
    s32 mode;
    s32 subMode;

    if (D_0028589C == NULL || type > 16) {
        return 0;
    }
    simple = type < 9;
    if (simple) {
        preset = (SwefBlurPreset *)&D_002858B8[type];
        mode = 5;
        subMode = 6;
    } else {
        preset = &D_002859E8[type - 9];
        mode = 2;
        subMode = 2;
        if (preset->unk2C == 0.0f) {
            mode = 5;
            subMode = 6;
        }
    }
    SWEF_BlurParam_Blend(preset->blend[0], preset->blend[1], preset->blend[2]);
    if (!simple && preset->unk2C == 0.0f) {
        SWEF_BlurParam_Shake(preset->unkC, preset->unk10);
        ((SwefBlurEmitFunc)SWEF_BlurParam_Emit)(0.0f, 0.0f, 0, 0);
    } else {
        SWEF_BlurParam_Shake(0.0f, 0.0f);
        ((SwefBlurEmitFunc)SWEF_BlurParam_Emit)(preset->unkC, preset->unk10, 0x100, 0xE0);
    }
    SWEF_BlurParam_BlendMode(mode, subMode);
    SWEF_BlurParam_Wind(preset->wind[0], preset->wind[1], preset->wind[2]);
    if (!simple) {
        SWEF_BlurParam_Rotate(0x100, 0xE0, preset->unk20, preset->unk24);
        SWEF_BlurParam_Color(preset->r, preset->g, preset->b, preset->a);
    } else {
        SWEF_BlurParam_Rotate(0, 0, 0.0f, 0.0f);
        SWEF_BlurParam_Color(0xFF, 0xFF, 0xFF, 0xFF);
    }
    return 1;
}
