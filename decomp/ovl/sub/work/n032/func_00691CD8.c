#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the eight 2D prims 0x2A3..0x2AA. */
void func_00691CD8(void)
{
    s32 prim;

    for (prim = 0x2A3; prim < 0x2AB; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
