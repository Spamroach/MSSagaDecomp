#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the index of the registered camera entry of the given kind (-1 with an error when there is none). */
s8 func_00570998(s8 kind)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_005ED040[i].kind == kind) {
            return i;
        }
    }
    PS2_SysError2("RGST CAMERA TYPE NASHI\n");
    return -1;
}
