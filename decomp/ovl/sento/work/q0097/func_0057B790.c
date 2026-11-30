#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Scale factor that grows from 1.0 with the frame counter (1 + 3t/15). */
f32 func_0057B790(s32 frame)
{
    return ((f32)frame * 3.0f) / 15.0f + 1.0f;
}
