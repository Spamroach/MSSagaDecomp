#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
/* code */
/* Unlinks the draw prims of one party panel entry (type 0 = front row, 1 = back row). */
void SUBGAMEN_CharaPanelDrawDataUnlink(u16 prim, u8 type)
{
    s32 primNum[2] = { 0x2D, 0x2E };
    s32 i;

    for (i = 0; i < primNum[type]; i++) {
        B3D_UnLink2DDrawPrim(prim);
        prim++;
    }
}
