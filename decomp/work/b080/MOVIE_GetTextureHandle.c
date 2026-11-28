#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the texture id used by the movie with the given base id. */
s32 MOVIE_GetTextureHandle(s32 id)
{
    return id + 0x40;
}
