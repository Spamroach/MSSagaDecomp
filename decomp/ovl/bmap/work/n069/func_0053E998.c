#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Closes the window: unlinks its 2D prims 0x2E7..0x2FA and deletes its task. */
void func_0053E998(void)
{
    s32 prim;

    for (prim = 0x2E7; prim < 0x2FB; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
    SYS_DelTask((Task *)D_00630EA8);
    D_00630EA8 = 0;
}
