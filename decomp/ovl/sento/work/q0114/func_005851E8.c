#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Unlinks the battle result window's 2D primitives (0x3AD..0x3FA). */
void func_005851E8(void)
{
    s32 i;

    for (i = 0x3AD; i < 0x3FB; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}
