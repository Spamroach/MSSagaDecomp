#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Moves 2D draw primitive `id` by (dx, dy); ignores negative ids. */
void func_00125F98(s32 id, f32 dx, f32 dy)
{
    B3d2DDrawPrim *prim;

    if (id >= 0) {
        prim = B3D_Get2DDrawPrim(id);
        prim->x += dx;
        prim->y += dy;
    }
}
