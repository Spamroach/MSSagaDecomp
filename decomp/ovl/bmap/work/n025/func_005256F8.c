#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Starts sound 0x10D unless it is already playing. */
void func_005256F8(void)
{
    switch (SNDDRV_GetStat(0x10D)) {
    case 0:
    case 3:
    case 4:
    case 5:
        SNDDRV_StartSound(0x10D);
        break;
    }
}
