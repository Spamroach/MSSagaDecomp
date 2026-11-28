#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Converts a 0..127 volume to the stream attenuation (0 = -960, 127 = 0). */
s32 func_00111160(s32 volume)
{
    if (volume == 0) {
        return -960;
    }
    if (volume == 127) {
        return 0;
    }
    return (s32)((960.0 - volume * 7.6) * -1.0);
}
