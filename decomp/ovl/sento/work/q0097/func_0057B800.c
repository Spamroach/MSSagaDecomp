#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Fade-out alpha for frame 0..15 (255 - frame * 17). */
u8 func_0057B800(s32 frame)
{
    return ~(frame * 17);
}
