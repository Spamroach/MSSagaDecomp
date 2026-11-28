#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
extern Task *D_00543510;
extern void func_00517AB0(Task *task);
extern void func_00517CC0(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames);
/* code */
/* Starts the fade-in task. */
void FADEIN_Start(s32 frames)
{
    D_00543510 = SYS_RgstTask(func_00517AB0, 0x18, 0xFE);
    func_00517CC0(0x261, 4, 0xA0, 0xFF, frames);
}
