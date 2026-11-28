#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0064FA00;
/* code */
/* Removes the "Owned" window: unlinks its prims and deletes its task. */
void func_00567E68(void)
{
    s32 prim;

    for (prim = 0x2FB; prim < 0x300; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
    SYS_DelTask(D_0064FA00);
    D_0064FA00 = NULL;
}
