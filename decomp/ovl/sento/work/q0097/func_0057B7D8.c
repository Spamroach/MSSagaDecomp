#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Alpha that rises from 0x7F over 15 frames. */
u8 func_0057B7D8(s32 frame)
{
    return (frame << 7) / 15 + 0x7F;
}
