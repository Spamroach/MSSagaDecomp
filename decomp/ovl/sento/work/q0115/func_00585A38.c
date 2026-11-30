#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
/* code */
/* Applies the window's fade brightness and alpha to every visible status icon. */
void func_00585A38(SntstwWork *work)
{
    s32 i;
    s32 j;
    s32 primId;
    u8 bright;
    u8 alpha;
    B3d2DDrawPrim *prim;
    f32 one = 1.0f;

    alpha = work->alpha * 255 / 8;
    bright = work->fade * 127 / 4 - 128;
    for (i = 0; i < work->msNum; i++) {
        primId = i * 6 + 0x3FB;
        for (j = 5; j >= 0; j--) {
            prim = B3D_Get2DDrawPrim(primId);
            if (prim->unk8 & 1) {
                prim->unk38 = one;
                prim->color.b = bright;
                prim->color.g = bright;
                prim->color.r = bright;
                prim->color.a = alpha;
            }
            primId++;
        }
    }
}
