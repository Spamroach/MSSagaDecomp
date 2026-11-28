#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the target side of an action kind: 1 = own side, 2 = enemy side. */
s32 BLGF_GetTarget(s32 kind)
{
    s32 target;

    target = 1;
    switch (kind) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 10:
        target = 2;
        break;
    }
    return target;
}
