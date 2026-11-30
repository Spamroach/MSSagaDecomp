#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Unlinks the enemy-info window's 2D draw primitives (ids 0x297..0x2B2). */
void func_0057A6B8(void)
{
    s32 id;

    for (id = 0x297; id < 0x2B3; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}
