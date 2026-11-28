#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the upgrade level info window's 2D prims (0x26D..0x2A2). */
void func_0068F508(void)
{
    s32 i;

    for (i = 0x26D; i < 0x2A3; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
