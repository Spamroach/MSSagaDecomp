#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00586750;
/* code */
/* Removes the event scene's pause screen overlay (2D prim 0x6BE) while the scene is paused. */
void func_0051F1F0(void)
{
    if (D_00586750 != 0) {
        B3D_UnLink2DDrawPrim(0x6BE);
    }
}
