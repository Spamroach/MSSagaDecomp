#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns the size entry of a resident sound file from the disc partition table (0 if not resident). */
u16 func_0010C820(u16 soundNo)
{
    u16 size;
    s32 i;
    DiscPtInfo *info;

    size = 0;
    if (FIFO_CheckID(soundNo, 0) == 1) {
        for (i = 0; i < 1; i++) {
            if (soundNo <= D_003CAC78[i].count) {
                info = &D_003CAC78[i].work;
                size = info->fileSize[soundNo];
                break;
            }
        }
    }
    return size;
}
