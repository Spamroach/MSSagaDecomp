#include "common.h"
#include "game_decls.h"
#include "staff_decls.h"
/* decls */
/* code */
/* Unlinks the staff-roll 2D primitives and deletes their textures. */
void func_005174C8(void)
{
    B3D_UnLink2DDrawPrim(0x5E5);
    B3D_UnLink2DDrawPrim(0x5E6);
    B3D_UnLink2DDrawPrim(0x5E7);
    B3D_DelTexture(0xA5);
    B3D_DelTexture(0xA6);
    B3D_DelTexture(0xA7);
    B3D_UnLink2DDrawPrim(0x5E8);
    B3D_UnLink2DDrawPrim(0x5E9);
    B3D_DelTexture(0xA8);
    B3D_DelTexture(0xA9);
}
