#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Moves the focus (text cursor) back to the start of the display area, applying the zoom. */
void FSF_ResetFocus(void)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    s16 originX = area->x + cur->offsetX;
    s16 originY = area->y + cur->offsetY;

    cur->clip.unk10 = -1;
    area->focusX = (f32)(area->x + area->unk8 - originX) * cur->zoom + originX;
    area->focusY = (f32)(area->y - originY) * cur->zoom + originY;
}
