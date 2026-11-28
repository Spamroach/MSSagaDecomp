#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */

/* code */
/* Classifies a part/weapon kind (1-36) into group 0, 1 or 2; -1 when out of range. */
s32 func_0051BC30(s16 kind)
{
    if (kind >= 0x25) {
        return -1;
    }
    if ((kind >= 1 && kind <= 4) || kind == 0x23) {
        return 0;
    }
    if ((kind >= 5 && kind <= 0x1A) || (kind >= 0x1F && kind <= 0x22) || kind == 0x24) {
        return 1;
    }
    return 2;
}
