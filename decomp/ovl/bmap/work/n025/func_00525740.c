#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Stops sound 0x10D if it is playing. */
void func_00525740(void)
{
    switch (SNDDRV_GetStat(0x10D)) {
    case 0:
    case 3:
    case 4:
    case 5:
        break;
    default:
        SNDDRV_StopSound(0x10D);
        break;
    }
}
