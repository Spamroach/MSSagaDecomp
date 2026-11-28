#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */

/* code */
/* Releases the 2D draw prims of the play time / money panel. */
void func_00568248(void)
{
    s32 i;

    for (i = 0x2F8; i < 0x30A; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
