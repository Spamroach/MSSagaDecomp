#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Computes the slide-in position of the battle command menu for an open step (0..8, ease-out curve). */
void func_00583670(s32 step, s16 *x, s16 *y)
{
    s32 left = 8 - step;
    f32 range = 64.0f;

    *x = (1.0f - (f32)(left * left) / range) * 94.0f + -87.0f;
    *y = 0xB2;
}
