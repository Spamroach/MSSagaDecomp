#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s16 FMAP_AnHandleSerch(s16 anim);
/* code */
/* Returns the animation handle of animation `id` (without the flag bit). */
s32 FMAP_getAnimeHandle(s16 id)
{
    return FMAP_AnHandleSerch(id) & 0x7FFF;
}
