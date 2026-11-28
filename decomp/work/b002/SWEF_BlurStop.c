#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefBlurParam {
    u8 pad0[0x10];
    s16 unk10;
    s16 unk12;
    u8 pad14[4];
    f32 unk18;
    f32 unk1C;
    f32 unk20;
    f32 unk24;
    f32 unk28;
    f32 unk2C;
    f32 unk30;
    s32 unk34;
    s32 unk38;
    f32 unk3C;
    f32 unk40;
    f32 unk44;
    f32 unk48;
    f32 unk4C;
    f32 unk50;
    s16 unk54;
    s16 unk56;
    f32 unk58;
    f32 unk5C;
    f32 unk60;
    u8 unk64;
    u8 unk65;
    u8 unk66;
    u8 unk67;
    s32 unk68;
} SwefBlurParam;
extern Task *D_0028589C;
extern f32 D_002859D8[];
extern s32 SWEF_BlurParam_Blend(f32 blend0, f32 blend1, f32 blend2);
/* code */
/* Stops the active blur effect: type 0-2 picks a fade rate, 0 clears the blend at once. */
s32 SWEF_BlurStop(u32 type)
{
    f32 fade;

    if (D_0028589C == NULL) {
        return 0;
    }
    if (type >= 3) {
        return 0;
    }
    fade = D_002859D8[type];
    if (fade == 0.0f) {
        SWEF_BlurParam_Blend(0.0f, 0.0f, 0.0f);
    } else {
        ((SwefBlurParam *)D_0028589C->state)->unk20 = fade;
    }
    return 1;
}
