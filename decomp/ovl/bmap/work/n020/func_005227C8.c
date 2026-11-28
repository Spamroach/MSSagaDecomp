#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 func_005227E8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags, s8 mode);
/* code */
/* Moves a position against the map collision with mode 0 (wrapper of func_005227E8). */
s32 func_005227C8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags)
{
    return func_005227E8(pos, obj, move, out, flags, 0);
}
