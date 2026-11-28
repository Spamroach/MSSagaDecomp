#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
/* code */
/* Empties the preload task's request list. */
void func_00534568(void)
{
    FmapSakiWork *work;
    s16 i;

    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        work->fileNo[i] = -1;
        work->readId[i] = -1;
    }
    work->cur = 0;
}
