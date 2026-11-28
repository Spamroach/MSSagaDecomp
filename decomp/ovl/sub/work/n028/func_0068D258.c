#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the command panel's 2D draw primitives (0x2E9-0x2F7). */
void func_0068D258(void)
{
    s32 prim;

    for (prim = 0x2E9; prim < 0x2F8; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
