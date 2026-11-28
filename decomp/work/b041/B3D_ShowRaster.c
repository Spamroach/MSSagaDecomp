#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RwRasterShowRaster(void *raster, void *dev, s32 flags);
extern void *D_00285E6C;
extern s32 D_00443120;
/* code */
/* Shows the frame raster if a pending-show flag is set, then clears the flag. */
s32 B3D_ShowRaster(void)
{
    if (D_00285E6C != 0) {
        if (D_00443120 != 0) {
            RwRasterShowRaster(D_00285E6C, 0, 0);
        }
        D_00443120 = 0;
    }
    return 1;
}
