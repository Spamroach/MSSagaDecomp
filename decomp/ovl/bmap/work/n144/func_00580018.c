#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Deletes the screen-effect camera (number 0x17) if it exists. */
void func_00580018(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera != NULL) {
            B3D_DelCamera(0x17);
        }
    }
}
