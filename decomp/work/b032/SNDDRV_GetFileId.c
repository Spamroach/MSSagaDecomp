#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 SNDDRVN_GetPlayFml(u16 id);
extern u16 sndFileTbl[];
/* code */
/* Returns the disc file id of a streamed sound, or -1 for sound effects. */
s32 SNDDRV_GetFileId(u16 id)
{
    if ((u32)SNDDRVN_GetPlayFml(id) < 2) {
        return sndFileTbl[id];
    }
    return -1;
}
