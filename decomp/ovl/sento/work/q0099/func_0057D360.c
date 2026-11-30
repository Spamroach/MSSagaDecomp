#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Unlinks the 13 2D draw prims of the escort (koei) party panel and clears its task pointer. */
void func_0057D360(void)
{
    s32 id;

    for (id = 0x2C4; id < 0x2D1; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
    D_00601B60 = NULL;
}
