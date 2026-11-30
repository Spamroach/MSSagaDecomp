#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Scale factor that shrinks from 3.0 as the frame counter grows (3 - 2t/15). */
f32 func_0057B760(s32 frame)
{
    return 3.0f - (2.0f * (f32)frame) / 15.0f;
}
