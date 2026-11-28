#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Unlinks 2D draw primitive 0x6C0; returns 1 when that succeeded. */
s32 func_00103B08(void)
{
    return B3D_UnLink2DDrawPrim(0x6C0) == 1;
}
