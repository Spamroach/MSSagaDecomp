#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct WincmnF4Data { B3dRGBA color; u8 pad4[8]; u8 prio; u8 padD[5]; } WincmnF4Data;
typedef struct WincmnF4Param { WincmnF4Data *data; s32 primId; s32 x; s32 y; s32 prio; s32 bright; s32 alpha; f32 unk1C; } WincmnF4Param;
/* code */
/* Sets up a flat-coloured window sprite prim: tinted colour, position and priority. */
void WINCMN_DrawFT4(WincmnF4Param *param)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(param->primId);

    prim->unk8 |= 1;
    prim->unk38 = param->unk1C;
    prim->color.r = param->data->color.r * param->bright / 255;
    prim->color.g = param->data->color.g * param->bright / 255;
    prim->color.b = param->data->color.b * param->bright / 255;
    prim->color.a = param->data->color.a * param->alpha / 255;
    prim->x = param->x;
    prim->y = param->y;
    prim->unk48 = 65535.0f;
    prim->unkE = (u8)param->prio - param->data->prio;
}
