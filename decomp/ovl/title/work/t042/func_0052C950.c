#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
/* code */
/* Shows or hides a 2D draw prim (bit 0 of its flags). */
void func_0052C950(s32 id, s8 visible)
{
    B3d2DDrawPrim *prim;

    prim = B3D_Get2DDrawPrim(id);
    if (visible == 0) {
        prim->unk8 &= 0xFFFE;
    } else {
        prim->unk8 |= 1;
    }
}
