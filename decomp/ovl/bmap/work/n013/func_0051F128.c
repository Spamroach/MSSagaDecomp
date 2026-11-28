#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Sets up and links the translucent black full-screen 2D prim (0x6BE) shown behind the event scene's pause text. */
void func_0051F128(void)
{
    B3d2DDrawPrim *prim;

    prim = B3D_Get2DDrawPrim(0x6BE);
    if (prim == NULL) {
        PS2_SysError2("EvtScene:Handle Error\n");
    }
    prim->unkC = 0x17;
    prim->unk8 = 0xF81;
    prim->unkD = 1;
    prim->unkE = 0xF0;
    prim->unkF = 3;
    prim->color.r = 0;
    prim->color.g = 0;
    prim->color.b = 0;
    prim->color.a = 0xDC;
    prim->unk28 = -1;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = 0x200;
    prim->unk30 = 0x1C0;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->x = 0.0f;
    prim->y = 0.0f;
    prim->unk48 = ourGlobals.zBufferNear;
    B3D_Link2DDrawPrim(0x6BE);
}
