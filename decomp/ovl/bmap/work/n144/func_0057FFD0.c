#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Creates the screen-effect camera (number 0x17) the first time it is needed. */
void func_0057FFD0(s32 camera)
{
    if (camera == 0x17) {
        if (((B3dCamera *)B3D_GetCamera(0x17))->camera == NULL) {
            B3D_CreateCamera(0x17);
            ((B3dCamera *)B3D_GetCamera(0x17))->unk20 = 3;
        }
    }
}
