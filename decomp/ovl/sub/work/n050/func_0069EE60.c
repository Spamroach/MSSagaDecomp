#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Releases all 2D prims of the item selection window (frame 0x41B.. and the item icons up to 0x440). */
void func_0069EE60(void)
{
    s32 i;

    for (i = 0x41B; i < 0x441; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
