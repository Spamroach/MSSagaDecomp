#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Hides the map fade camera and unlinks the fade overlay prim. */
void func_005415A0(void)
{
    ((B3dCameraParam *)B3D_GetCamera(0x16))->flags &= 0xFFFE;
    B3D_UnLink2DDrawPrim(0x6B8);
}
