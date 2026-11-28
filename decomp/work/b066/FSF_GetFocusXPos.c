#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Returns the focus X position; mode 1 converts it back to unzoomed area-relative coordinates. */
f32 FSF_GetFocusXPos(s32 mode)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originX = area->x + cur->offsetX;

    if (mode == 1) {
        return (area->focusX - originX) / cur->zoom + originX - area->x;
    }
    return area->focusX;
}
