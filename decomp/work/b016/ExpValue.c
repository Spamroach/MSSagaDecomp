#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Widens a 32-bit value to a 64-bit long, sign-extending from bit 15 for type 3 and from bit 31
 * otherwise (note: long is 64 bits with this compiler; long long is 128). */
long ExpValue(s32 value, s8 type)
{
    unsigned long high = 0xFFFFFFFF00000000L;
    unsigned long low = 0xFFFFFFFFL;

    if (type == 3) {
        if (value & 0x8000) {
            return value | high;
        }
        return value & low;
    }
    if (value < 0) {
        return value | high;
    }
    return value & low;
}
