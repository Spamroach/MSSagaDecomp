#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00596C70;
/* code */
/* Stops the encounter radar task and unlinks its four 2D prims. */
s32 ENCRADAR_Close(void)
{
    s32 i;

    if (D_00596C70 != NULL) {
        SYS_DelTask(D_00596C70);
        D_00596C70 = NULL;
        for (i = 0; i < 4; i++) {
            B3D_UnLink2DDrawPrim(i + 0x6BA);
        }
    } else {
        PS2_SysError2("ENCRADAR_Close::error\n");
    }
    return 0;
}
