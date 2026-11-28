#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the 2D draw prims 0x2AB-0x2BC used by the weapon select window. */
void func_00693988(void)
{
    s32 prim;

    for (prim = 0x2AB; prim < 0x2BD; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}
