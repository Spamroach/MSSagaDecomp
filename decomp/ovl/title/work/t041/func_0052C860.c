#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00545EB8;
/* code */
/* Releases the title screen pictures: deletes the ten textures, unlinks the 2D primitives and stops the blink task. */
void func_0052C860(void)
{
    B3D_DelTexture(0xA5);
    B3D_DelTexture(0xA6);
    B3D_DelTexture(0xA7);
    B3D_DelTexture(0xA8);
    B3D_DelTexture(0xA9);
    B3D_DelTexture(0xAA);
    B3D_DelTexture(0xAB);
    B3D_DelTexture(0xAC);
    B3D_DelTexture(0xAD);
    B3D_DelTexture(0xAE);
    B3D_UnLink2DDrawPrim(0x5E5);
    B3D_UnLink2DDrawPrim(0x5E6);
    B3D_UnLink2DDrawPrim(0x5E7);
    B3D_UnLink2DDrawPrim(0x5E8);
    B3D_UnLink2DDrawPrim(0x5E9);
    B3D_UnLink2DDrawPrim(0x5EA);
    B3D_UnLink2DDrawPrim(0x5EB);
    B3D_UnLink2DDrawPrim(0x5EC);
    B3D_UnLink2DDrawPrim(0x5ED);
    B3D_UnLink2DDrawPrim(0x5EE);
    B3D_UnLink2DDrawPrim(0x5EF);
    B3D_UnLink2DDrawPrim(0x5F0);
    B3D_UnLink2DDrawPrim(0x5F1);
    B3D_UnLink2DDrawPrim(0x5F2);
    SYS_DelTask(D_00545EB8);
    D_00545EB8 = 0;
}
