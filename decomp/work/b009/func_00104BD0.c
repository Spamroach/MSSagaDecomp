#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 B3D_DelCamera(s32 camera);
/* code */
/* Deletes camera 0x17 (used by the screen fade windows) if it exists. */
void func_00104BD0(void)
{
    if (*(s32 *)B3D_GetCamera(0x17) != 0) {
        B3D_DelCamera(0x17);
    }
}
