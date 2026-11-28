#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the master charge window's 2D prims (0x532..0x539). */
void func_00690488(void)
{
    s32 i;

    for (i = 0x532; i < 0x53A; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
