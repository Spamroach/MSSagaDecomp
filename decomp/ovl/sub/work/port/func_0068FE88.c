#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
/* Unlinks the confirmation window's 2D draw primitives (0x267-0x26C). */
void func_0068FE88(void)
{
    s32 prim;

    for (prim = 0x267; prim < 0x26D; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
