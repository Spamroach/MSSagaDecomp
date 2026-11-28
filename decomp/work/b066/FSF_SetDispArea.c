#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
extern void FSF_ResetFocus(void);
extern void func_00125D60(s32 mode);
/* code */
/* Sets the text display area and resets the drawing state; returns 1 if a font is selected. */
s32 FSF_SetDispArea(s16 x, s16 y, s16 w, s16 h, s16 lineHeight)
{
    FsfCurrent *cur = &D_004431E0.cur;
    FsfDispArea *area = &cur->area;
    FsfClip *clip;

    area->x = x;
    area->y = y;
    area->w = w;
    area->h = h;
    area->unk8 = lineHeight;
    cur->unk36 = 4;
    cur->zoom = 1.0f;
    cur->color = 0xFFFFFFFF;
    cur->unk38 = 1;
    cur->unk3A = 3;
    cur->unk3C = 0x800;
    cur->unk24 = 0;
    cur->unk2A = 0;
    cur->unk2C = 0;
    cur->unk37 = 0;
    cur->offsetY = 0;
    cur->offsetX = 0;
    FSF_ResetFocus();
    clip = &cur->clip;
    clip->unk4 = area->focusX;
    clip->unk0 = area->focusX;
    clip->unkC = area->focusY;
    clip->unk8 = area->focusY;
    clip->unk10 = -1;
    if (cur->font == 0xFF) {
        return 0;
    }
    func_00125D60(1);
    return 1;
}
