#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns 1 when a technique's item kind is in the range 5-16, otherwise 0. */
s32 func_0053D988(u16 tech)
{
    GlbRecBFA8 *item;

    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[tech & 0x7FFF].unk20];
    switch (item->unkF) {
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
        return 1;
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
        return 0;
    }
    return 0;
}
