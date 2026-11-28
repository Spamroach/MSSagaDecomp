#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Compares two values whose types say signed (0) or unsigned (1): returns 0 if equal, 1 if a > b, 2 if a < b. */
s32 DaishoHikaku(s32 a, s32 aType, s32 b, s32 bType)
{
    if (aType == bType) {
        if (bType == 1) {
            if ((u32)a == (u32)b) {
                return 0;
            }
            return ((u32)a > (u32)b) ? 1 : 2;
        }
        if (a == b) {
            return 0;
        }
        return (a > b) ? 1 : 2;
    }
    if (aType == 1) {
        if (b < 0) {
            return 1;
        }
        if ((u32)a == (u32)b) {
            return 0;
        }
        return ((u32)a > (u32)b) ? 1 : 2;
    }
    if (bType == 1) {
        if (a < 0) {
            return 2;
        }
        if ((u32)a == (u32)b) {
            return 0;
        }
        return ((u32)a > (u32)b) ? 1 : 2;
    }
    if (a != b) {
        return (a > b) ? 1 : 2;
    }
    return 0;
}
