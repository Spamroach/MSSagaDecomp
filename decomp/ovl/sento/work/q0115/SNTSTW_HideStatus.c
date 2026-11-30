#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Hides the six status icon primitives of MS slot `id`. */
void SNTSTW_HideStatus(s32 id)
{
    s32 primId;
    s32 i;
    B3d2DDrawPrim *prim;

    primId = id * 6 + 0x3FB;
    for (i = 5; i >= 0; i--) {
        prim = B3D_Get2DDrawPrim(primId);
        primId++;
        prim->unk8 &= ~1;
    }
}
