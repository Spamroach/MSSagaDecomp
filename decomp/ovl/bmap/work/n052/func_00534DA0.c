#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
/* code */
/* Returns 1 when every request of the preload list has finished loading (or the list is empty). */
s32 func_00534DA0(void)
{
    FmapSakiWork *work;
    s16 i;

    if (FMAP_glb_task_saki_info == 0) {
        return 1;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return 1;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != -1 && work->readId[i] != -2) {
            return 0;
        }
    }
    return 1;
}
