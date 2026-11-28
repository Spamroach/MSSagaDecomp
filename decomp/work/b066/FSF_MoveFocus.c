#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Sets the focus position; mode 1 takes unzoomed area-relative coordinates and applies the zoom. */
void FSF_MoveFocus(s32 mode, f32 x, f32 y)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originX = area->x + cur->offsetX;
    s16 originY = area->y + cur->offsetY;

    if (mode == 1) {
        area->focusX = ((f32)area->x + x - originX) * cur->zoom + originX;
        area->focusY = ((f32)area->y + y - originY) * cur->zoom + originY;
    } else {
        area->focusX = x;
        area->focusY = y;
    }
    D_004431E0.cur.clip.unk10 = -1;
}
