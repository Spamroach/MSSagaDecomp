#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; s32 prevCamera; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u16 timer; u16 flags; } EsefScreenWork;
typedef struct EsefBlurParam { f32 blend[3]; f32 emitScale[2]; f32 wind[3]; } EsefBlurParam;
extern EsefBlurParam D_0059AE48[3];
/* code */
/* Blur screen effects 21-23: creates the blur on the first step and sets it up from the effect's parameter set. */
s32 func_00580758(EsefScreenWork *work)
{
    EsefBlurParam *param;

    if (work->step == 0) {
        /* the original passes a second argument (1) that SWEF_BlurMake does not take */
        ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 1);
        param = &D_0059AE48[work->id - 21];
        SWEF_BlurParam_Blend(param->blend[0], param->blend[1], param->blend[2]);
        SWEF_BlurParam_Shake(0.0f, 0.0f);
        SWEF_BlurParam_Emit(param->emitScale[0], param->emitScale[1], 0x100, 0xE0);
        SWEF_BlurParam_BlendMode(5, 6);
        SWEF_BlurParam_Wind(param->wind[0], param->wind[1], param->wind[2]);
        /* the call only matches with the float arguments first in the prototype (EABI passes them in
         * $f12/$f13 either way, only the order gcc evaluates them in changes) */
        ((s32 (*)(f32, f32, s32, s32))SWEF_BlurParam_Rotate)(0.0f, 0.0f, 0, 0);
        SWEF_BlurParam_Color(0xFF, 0xFF, 0xFF, 0xFF);
        work->step++;
    }
    return 1;
}
