#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; s32 prevCamera; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u16 timer; u16 flags; } EsefScreenWork;
extern B3dRGBA D_005A6038;
extern void func_0057FFD0(s32 camera);
extern s32 EVMF_SetCamera(s32 camera);
extern void MSF_Setup2DColWnd(void *wnd, s32 priority, s32 camera, u16 width, u16 height, B3dRGBA color, s16 x, s16 y, u8 mode, s32 arg9);
/* code */
/* Screen effect 27 (letterbox): puts a black bar at the top and the bottom of the screen and switches the message camera. */
s32 func_00580BA8(EsefScreenWork *work)
{
    s32 i;
    s32 mode;

    if (work->step == 0) {
        work->priority = 0x6B6;
        work->camera = 0x17;
        func_0057FFD0(work->camera);
        mode = 0;
        for (i = 0; i < 2; i++) {
            MSF_Setup2DColWnd(work->wnd + i * 0x34, work->priority + i, work->camera, 0x200, 0x34, D_005A6038, 0, i * 0x18C, mode, 0);
        }
        work->prevCamera = EVMF_SetCamera(work->camera);
        work->step++;
    }
    return 1;
}
