#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */

/* code */
/* Removes the save screen background prims (0x6CA-0x6CE) and deletes its three textures. */
void func_00543CD8(void)
{
    s32 i;

    B3D_UnLink2DDrawPrim(0x6CA);
    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6CB);
    }
    for (i = 0; i < 2; i++) {
        B3D_UnLink2DDrawPrim(i + 0x6CD);
    }
    B3D_DelTexture(0x40);
    B3D_DelTexture(0x41);
    B3D_DelTexture(0x42);
}
