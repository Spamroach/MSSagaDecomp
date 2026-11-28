#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; s32 prevCamera; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u16 timer; u16 flags; } EsefScreenWork;
typedef struct EsefGradDef { B3dRGBA colors[4]; s32 additive; } EsefGradDef;
extern EsefGradDef D_0059AEA8[20];
extern Task **func_0057FF88(s32 id);
extern void func_0057FFD0(s32 camera);
extern s32 ESEF_ScreenEffectStop(s32 id);
extern s32 MSF_Setup2DGrdWnd(void *wnd, s32 priority, s32 camera, u16 width, u16 height, B3dRGBA *colors, s16 x, s16 y, u8 mode, s32 arg9);
/* code */
/* Gradient screen effects 31-50: stops the other gradients and puts up a full-screen gradient window from the effect's colour set. */
s32 func_00580EA0(EsefScreenWork *work)
{
    EsefGradDef *def;
    s32 i;
    u16 height;
    s16 y;

    if (work->step == 0) {
        for (i = 31; i < 51; i++) {
            if (work->id != i && func_0057FF88(i) != NULL) {
                ESEF_ScreenEffectStop(i);
            }
        }
        work->camera = 3;
        work->priority = 0x5E5;
        func_0057FFD0(work->camera);
        if (func_0057FF88(0x1B) != NULL) {
            height = 0x158;
            y = 0x34;
        } else {
            height = 0x1C0;
            y = 0;
        }
        def = &D_0059AEA8[work->id - 31];
        MSF_Setup2DGrdWnd(work->wnd, work->priority, work->camera, 0x200, height, def->colors, 0, y, 0, 0);
        if (def->additive) {
            (*(SwefSwEffectSprite **)work->wnd)->unkD = 3;
        }
        work->step++;
    }
    return 1;
}
