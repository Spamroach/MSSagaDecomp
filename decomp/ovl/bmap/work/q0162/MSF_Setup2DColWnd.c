#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Sets up an untextured window element filled with one color. */
s32 MSF_Setup2DColWnd(void *wnd, s32 priority, s32 camera, u16 width, u16 height, B3dRGBA color, s16 x, s16 y, u8 mode, s32 arg9)
{
    B3dRGBA colors[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        colors[i] = color;
    }
    return func_00573E98((MsfFormElem *)wnd, priority, camera, -1, width, height, (MsfColor *)colors, NULL, x, y, mode, arg9);
}
