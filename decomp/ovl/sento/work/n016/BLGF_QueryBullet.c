#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Classifies a bullet kind: 0 for kinds 0-4, 1 for kinds 5-8, -1 otherwise. */
s32 BLGF_QueryBullet(s32 kind)
{
    if (kind < 5) {
        return 0;
    }
    if (kind < 9) {
        return 1;
    }
    return -1;
}
