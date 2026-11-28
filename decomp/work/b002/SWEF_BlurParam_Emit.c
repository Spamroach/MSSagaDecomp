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
/* NONMATCHING: only difference is the original's nop after each "mtc1 rX, $fN" whose next instruction
 * uses $fN (three places, before cvt.s.w). The SN ee-as 2.9-ee-991111b used by tools/check.py treats the
 * R5900 as interlocked and inserts no nop; all 338 such sites in the original game asm have one. */
/* Sets the emit scale and the emit position of the active blur effect; the position is turned into
 * left/right and top/bottom weights (0..2) relative to the screen size stored in the parameters. */
s32 SWEF_BlurParam_Emit(s32 x, s32 y, f32 scaleX, f32 scaleY)
{
    SwefBlurParam *param;
    s32 height;

    if (D_0028589C == NULL) {
        return 0;
    }
    param = (SwefBlurParam *)D_0028589C->state;
    param->unk2C = scaleX;
    param->unk30 = scaleY;
    if (x < 0) {
        param->unk3C = 0.0f;
        param->unk40 = 2.0f;
    } else if (x >= param->unk10) {
        param->unk40 = 0.0f;
        param->unk3C = 2.0f;
    } else {
        param->unk3C = (f32)x * 2.0f / (f32)param->unk10;
        param->unk40 = 2.0f - param->unk3C;
    }
    if (y < 0) {
        param->unk44 = 0.0f;
        param->unk48 = 2.0f;
    } else if (y >= (height = param->unk12)) {
        param->unk48 = 0.0f;
        param->unk44 = 2.0f;
    } else {
        param->unk44 = (f32)y * 2.0 / (f32)height;
        param->unk48 = 2.0 - param->unk44;
    }
    return 1;
}
