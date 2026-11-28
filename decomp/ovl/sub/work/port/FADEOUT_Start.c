#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3A00;
extern void func_00682F60(Task *task);
extern void func_00683068(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames);
/* code */
/* Starts the fade-out task. */
void FADEOUT_Start(s32 frames)
{
    D_006C3A00 = SYS_RgstTask(func_00682F60, 0x18, 0xFE);
    func_00683068(0x261, 4, 0xA0, 0, frames);
}
