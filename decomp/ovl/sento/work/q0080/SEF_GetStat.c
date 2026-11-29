#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u16 D_005ED178[100];
/* code */
/* Returns the status byte of a battle effect handle (3 when the handle is free). */
s32 SEF_GetStat(u8 no)
{
    if (D_005ED178[no] == 0xFFFF) {
        return 3;
    }
    return *(u8 *)FIFO_GetAddress(no + 1);
}
