#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Classifies a weapon kind: 0 = melee, 1 = shooting, -1 = unknown. */
s32 BLGF_QueryWeapon(s32 kind)
{
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 35:
        return 0;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 31:
    case 32:
    case 33:
    case 34:
    case 36:
        return 1;
    }
    return -1;
}
