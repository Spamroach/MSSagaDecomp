#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Returns the message number for the current game mode in the save data (-1 for none). */
s32 func_00537E60(void)
{
    switch (GLB_DATA->unkB8F) {
    case 0:
        return -1;
    case 2:
    case 0x82:
        return 0x2E4;
    case 1:
    case 0x81:
        return 0x2E5;
    }
    return -1;
}
