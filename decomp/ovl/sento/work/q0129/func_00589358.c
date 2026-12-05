#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern f32 func_00589358(s32 frame);
/* code */
/* Ease-out position of a window sliding in over 20 frames (336 -> 418). */
f32 func_00589358(s32 frame)
{
    s32 rest = 20 - frame;

    return (1.0f - (f32)(rest * rest) / 400.0f) * 82.0f + 336.0f;
}
