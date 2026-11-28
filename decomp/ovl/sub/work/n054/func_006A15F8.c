#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Releases the 2D draw prims of the special-ability info window. */
void func_006A15F8(void)
{
    s32 i;

    for (i = 0x47F; i < 0x485; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
