#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_005A62B8;
/* code */
/* Closes the item-count window: unlinks its 2D prims and deletes its task. */
void func_0051C310(void)
{
    s32 id;

    for (id = 0x300; id < 0x305; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
    SYS_DelTask(D_005A62B8);
    D_005A62B8 = NULL;
}
