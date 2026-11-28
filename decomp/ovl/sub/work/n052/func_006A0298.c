#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks all 2D draw prims of the technique select window. */
void func_006A0298(void)
{
    s32 prim;

    for (prim = 0x441; prim < 0x47F; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
