#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
extern void func_00534A38(s16 fileNo);
/* code */
/* Removes every file from the preload list. */
void func_00534BE0(void)
{
    FmapSakiWork *work;
    s16 i;

    if (FMAP_glb_task_saki_info == 0) {
        return;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != -1) {
            func_00534A38(work->fileNo[i]);
        }
    }
}
