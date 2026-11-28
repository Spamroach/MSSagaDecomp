#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
/* Unlinks the five 2D draw prims of the info window frame. */
void func_0068DF60(void)
{
    s32 id;

    for (id = 0x262; id < 0x267; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}
