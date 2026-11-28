#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the background panel's 2D prims. */
void func_0069DFE0(void)
{
    s32 i;

    for (i = 0x2E7; i < 0x2E9; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
