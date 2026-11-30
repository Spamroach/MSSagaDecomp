#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u32 D_005F9F10;
/* code */
/* Returns the first id (from 0x65E) whose flag bit is clear, or -1 when all 32 are set. */
s32 func_00573B90(void)
{
    s32 i;
    u32 bit = 1;

    for (i = 0; i < 32; i++) {
        if (!(D_005F9F10 & bit)) {
            return i + 0x65E;
        }
        bit <<= 1;
    }
    return -1;
}
