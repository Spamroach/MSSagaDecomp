#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Unlinks the prims of the four party status panels and forgets the window task. */
void func_00589610(void)
{
    s32 i;
    s32 j;
    s32 id;

    id = 0x417;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 0x35; j++) {
            B3D_UnLink2DDrawPrim(id);
            id++;
        }
    }
    D_00602874 = NULL;
}
