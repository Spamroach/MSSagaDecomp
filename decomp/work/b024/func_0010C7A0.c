#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Maps the low nibble of a code to a channel index (0..2), or -1 if unknown. */
s32 func_0010C7A0(s32 code)
{
    switch (code & 0xF) {
    case 4:
    case 12:
        return 0;
    case 2:
    case 10:
        return 1;
    case 1:
        return 2;
    }
    return -1;
}
