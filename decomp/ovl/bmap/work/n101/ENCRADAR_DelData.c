#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00596C7C;
/* code */
/* Frees the four encounter radar textures. */
s32 ENCRADAR_DelData(void)
{
    s32 i;

    if (D_00596C7C != 0) {
        D_00596C7C = 0;
        for (i = 0; i < 4; i++) {
            B3D_DelTexture(i + 0xB0);
        }
    } else {
        PS2_SysError2("ENCRADAR_DelData::error\n");
    }
    return 0;
}
