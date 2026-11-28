#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Sets the font size (scale follows from the image base size); returns the previous size. */
f32 FSF_SetFontSize(f32 size)
{
    FsfCurrent *cur = &D_004431E0.cur;
    f32 old;

    if (cur->font == 0xFF) {
        return 0.0f;
    }
    old = cur->size;
    cur->size = size;
    cur->scale = size / D_004431E0.image->info->fontSize;
    if (old == 0.0f) {
        return size;
    }
    return old;
}
