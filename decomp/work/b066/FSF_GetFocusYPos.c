#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Returns the focus Y position; mode 1 converts it back to unzoomed area-relative coordinates. */
f32 FSF_GetFocusYPos(s32 mode)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originY = area->y + cur->offsetY;

    if (mode == 1) {
        return (area->focusY - originY) / cur->zoom + originY - area->y;
    }
    return area->focusY;
}
