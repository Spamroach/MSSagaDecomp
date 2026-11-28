#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_005897B8(Task *task);
extern void func_005899C8(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames);
extern Task *D_00602878;
/* code */
/* Starts the fade-in task. */
void FADEIN_Start(s32 frames)
{
    D_00602878 = SYS_RgstTask(func_005897B8, 0x18, 0xFE);
    func_005899C8(0x261, 4, 0xA0, 0xFF, frames);
}
