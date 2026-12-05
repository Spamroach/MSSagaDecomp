#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern f32 func_005893A8(s32 frame);
/* code */
/* Ease-out position of a window sliding out over 20 frames (418 -> 336). */
f32 func_005893A8(s32 frame)
{
    s32 rest = 20 - frame;

    return 418.0f - (1.0f - (f32)(rest * rest) / 400.0f) * 82.0f;
}
