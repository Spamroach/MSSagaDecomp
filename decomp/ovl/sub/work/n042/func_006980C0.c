#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the equipment set-up window's 2D prims (0x2D9..0x2E6). */
void func_006980C0(void)
{
    s32 id;

    for (id = 0x2D9; id < 0x2E7; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}
