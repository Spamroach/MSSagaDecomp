#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 D_0058DD00[2];
extern f32 D_0058DD08[2];
extern f32 D_0058DD10[2];
extern f32 D_0058DD18[2];
/* code */
/* Advances the sway of map object `id` (0x2E4/0x2E5): eases the amplitude toward its target and returns the sine offset. */
f32 func_00526790(s16 id)
{
    s16 i = id - 0x2E4;

    D_0058DD18[i] += 1.0f;
    while (D_0058DD10[i] < D_0058DD18[i]) {
        D_0058DD18[i] -= D_0058DD10[i];
    }
    if (D_0058DD00[i] < D_0058DD08[i]) {
        D_0058DD00[i] = D_0058DD00[i] + 0.02;
        if (D_0058DD08[i] < D_0058DD00[i]) {
            D_0058DD00[i] = D_0058DD08[i];
        }
    }
    if (D_0058DD00[i] > D_0058DD08[i]) {
        D_0058DD00[i] = D_0058DD00[i] - 0.1;
        if (D_0058DD00[i] < D_0058DD08[i]) {
            D_0058DD00[i] = D_0058DD08[i];
        }
    }
    return (D_0058DD00[i] != 0.0) ? sinf(D_0058DD18[i] * 6.283185307179586 / D_0058DD10[i]) * D_0058DD00[i] : 0.0f;
}
