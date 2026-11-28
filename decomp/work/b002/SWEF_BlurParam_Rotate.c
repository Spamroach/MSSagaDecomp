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
/* code */
/* Sets the rotation centre and rotation amounts of the active blur effect. */
s32 SWEF_BlurParam_Rotate(s32 centerX, s32 centerY, f32 rotate0, f32 rotate1)
{
    SwefBlurParam *param;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk4C = rotate0;
    param->unk50 = rotate1;
    param->unk54 = centerX;
    param->unk56 = centerY;
    return 1;
}
