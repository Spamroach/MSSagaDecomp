#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Sets the font scale (size follows from the image's base size); returns the previous scale. */
f32 FSF_SetFontScale(f32 scale)
{
    FsfCurrent *cur = &D_004431E0.cur;
    f32 old;

    if (cur->font == 0xFF) {
        return 0.0f;
    }
    old = cur->scale;
    cur->scale = scale;
    cur->size = D_004431E0.image->info->fontSize * scale;
    if (old == 0.0f) {
        return scale;
    }
    return old;
}
