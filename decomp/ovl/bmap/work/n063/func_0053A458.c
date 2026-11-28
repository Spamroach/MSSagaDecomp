#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Hides the town-effect gradient quad (clears the draw bit of 2D prim 0x6A6). */
void func_0053A458(void)
{
    B3D_Get2DDrawPrim(0x6A6)->unk8 &= ~1;
}
