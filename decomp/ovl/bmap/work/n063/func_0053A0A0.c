#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0058ECEC;
extern f32 D_00630D40[4];
extern f32 D_00630D50[4];
extern f32 D_00630D60[4];
/* code */
/* Clears the town-event camera shake mode and its velocity, target and offset vectors. */
void func_0053A0A0(void)
{
    s16 i;

    D_0058ECEC = 0;
    for (i = 0; i < 3; i++) {
        D_00630D40[i] = D_00630D50[i] = D_00630D60[i] = 0.0f;
    }
}
