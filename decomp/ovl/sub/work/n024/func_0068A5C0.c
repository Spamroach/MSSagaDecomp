#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks all 2D prims of the pilot info window. */
void func_0068A5C0(void)
{
    s32 prim;

    for (prim = 0x2BD; prim < 0x2D9; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
