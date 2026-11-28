#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Converts a stream attenuation back to a 0..127 volume (-960 = 0, 0 = 127). */
s32 func_001111E8(s32 vol)
{
    if (vol == 0) {
        return 127;
    }
    if (vol == -960) {
        return 0;
    }
    return (s32)((vol + 960) / 7.6);
}
