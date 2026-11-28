#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; u8 pad8[4]; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u8 pad7E[2]; u16 flags; } EsefScreenWork;
extern Task *D_0059ADB8[5];
extern u8 D_0059ADF0[][4];
extern Task **func_0057FF88(s32 id);
extern void func_0057FFD0(s32 camera);
extern s32 ESEF_ScreenEffectStop(s32 id);
extern s32 EVMF_GetCamera(void);
extern s32 MSF_Setup2DColWnd(void *wnd, s32 priority, s32 camera, u16 width, u16 height, B3dRGBA color, s16 x, s16 y, u8 mode, s32 arg9);
#define ABS(x) (((x) >= 0) ? (x) : -(x))
/* code */
/* Colour-fade screen effect: sets up a full-screen coloured window, then fades its alpha in or out. */
s32 func_005800E8(EsefScreenWork *work)
{
    s32 i;
    s32 j;
    s32 mode;
    s32 alpha;
    s32 current;
    u16 height;
    s16 y;
    B3dRGBA color;

    switch (work->step) {
    case 0:
        for (i = 0; i < 20; i++) {
            if (work->id != i && func_0057FF88(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        if (work->id < 11 && func_0057FF88(20) != NULL) {
            ESEF_ScreenEffectStop(20);
        }
        work->camera = 0x17;
        mode = 2;
        if (work->id == 0x13 || work->id == 8) {
            mode = 1;
            work->camera = EVMF_GetCamera();
        }
        work->priority = (work->id >= 11) ? 0x6B5 : 0x6B4;
        work->fade = D_0059ADF0[work->id];
        func_0057FFD0(work->camera);
        alpha = (work->id < 11) ? 0xFF : 0;
        if (work->id == 9 || work->id == 10) {
            alpha = 0xB4;
        }
        if (func_0057FF88(0x1B) != NULL) {
            height = 0x158;
            y = 0x34;
        } else {
            height = 0x1C0;
            y = 0;
        }
        color.r = work->fade[1];
        color.g = work->fade[2];
        color.b = work->fade[3];
        color.a = alpha;
        MSF_Setup2DColWnd(work->wnd, work->priority, work->camera, 0x200, height, color, 0, y, mode, 0);
        work->step++;
        break;
    case 1:
        if (work->flags & 0x8000) {
            break;
        }
        alpha = (work->id < 11) ? 0 : 0xFF;
        current = work->colors[0].a;
        if (ABS(current - alpha) <= work->fade[0]) {
            if (alpha != 0) {
                for (j = 0; j < 4; j++) {
                    work->colors[j].a = 0xFF;
                }
            } else {
                ESEF_ScreenEffectStop(work->id);
            }
        } else {
            alpha = work->colors[0].a;
            if (work->id < 11) {
                alpha -= work->fade[0];
            } else {
                alpha += work->fade[0];
            }
            if (alpha < 0) {
                alpha = 0;
            }
            if (alpha > 0xFF) {
                alpha = 0xFF;
            }
            for (j = 0; j < 4; j++) {
                work->colors[j].a = alpha;
            }
        }
        break;
    }
    return 1;
}
