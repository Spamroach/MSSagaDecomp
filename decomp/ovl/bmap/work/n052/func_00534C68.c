#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
/* code */
/* Returns 1 while a file of the preload list is still loading; finishes and frees a loaded entry. */
s32 func_00534C68(s16 fileNo)
{
    FmapSakiWork *work;
    s16 i;
    s16 readId;

    if (FMAP_glb_task_saki_info == 0) {
        return 0;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return 0;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != fileNo) {
            continue;
        }
        readId = work->readId[i];
        if (readId == -1) {
            work->fileNo[i] = -1;
            return 0;
        }
        switch (work->mode[i]) {
        case 0:
            break;
        case 1:
            if (readId != -2) {
                return 1;
            }
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[i])));
            work->readId[i] = -1;
            work->fileNo[i] = -1;
            return 0;
        case 2:
            break;
        case 3:
            if (readId == -2) {
                DISC_RegistTenkai(work->fileNo[i], 1, 0);
                work->readId[i] = -1;
                work->fileNo[i] = -1;
                return 0;
            }
            break;
        }
        return 1;
    }
    return 0;
}
