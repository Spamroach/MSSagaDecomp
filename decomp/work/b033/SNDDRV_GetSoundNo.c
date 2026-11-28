#include "common.h"
#include "game_decls.h"
/* decls */
extern u16 sndFileTbl[];
/* code */
/* Looks up the sound number whose file id equals dataId; -1 if none. */
s32 SNDDRV_GetSoundNo(u16 dataId)
{
    s32 i;

    for (i = 0; i < 0xFC; i++) {
        if (sndFileTbl[i] == dataId) {
            return i;
        }
    }
    return -1;
}
