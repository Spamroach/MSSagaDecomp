#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601B68[4];
extern s32 D_005C7FE8[];
/* code */
/* Frees the 30 draw prims of selection list `id` and deletes its task. */
void func_005818B0(u8 id)
{
    s32 i;
    s32 prim = D_005C7FE8[id];

    for (i = 0; i < 30; i++) {
        B3D_UnLink2DDrawPrim(prim++);
    }
    SYS_DelTask(D_00601B68[id]);
    D_00601B68[id] = 0;
}
