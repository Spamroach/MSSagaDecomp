#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the master technique window's 2D prims (0x52A..0x531). */
void func_00690A98(void)
{
    s32 i;

    for (i = 0x52A; i < 0x532; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
