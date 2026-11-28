#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Maps an event scene command type to its group (0-3), or -1 for an unknown type. */
s32 func_0051EA38(s16 type)
{
    switch (type) {
    case 0:
        return 0;
    case 1:
    case 5:
        return 1;
    case 2:
    case 6:
        return 2;
    case 3:
    case 4:
    case 7:
        return 3;
    default:
        return -1;
    }
}
