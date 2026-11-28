#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Converts a file number to its FIFO id, or -1 when out of range. */
s32 DISC_GetFifoId(u16 fileNo)
{
    if (fileNo > 0x6590) {
        return -1;
    }
    return fileNo + 0x6590;
}
