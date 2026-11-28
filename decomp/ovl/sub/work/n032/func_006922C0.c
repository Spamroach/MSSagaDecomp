#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the mobile suit window's five 2D prims (0x5A4..0x5A8). */
void func_006922C0(void)
{
    s32 prim;

    for (prim = 0x5A4; prim < 0x5A9; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
