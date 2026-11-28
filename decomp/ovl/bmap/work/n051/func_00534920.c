#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
typedef struct FmapBunkatsu { s8 state; s8 group; s16 fileNo; s16 unk4; s8 readId; s8 msSlot; s16 msNo; s16 model; s16 index; } FmapBunkatsu;
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
/* code */
/* Queues a file for preloading unless it is already loaded/split or already queued. */
void func_00534920(s16 fileNo, s16 mode)
{
    FmapSakiWork *work;
    s16 i;
    s16 slot;

    if (FMAP_glb_task_saki_info == 0) {
        return;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 64; i++) {
        if (FMAP_glb_bunkatsu[i].fileNo == fileNo) {
            return;
        }
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] == fileNo) {
            return;
        }
    }
    slot = work->cur;
    for (i = 0; i < 20; i++) {
        if (work->fileNo[slot] == -1) {
            work->fileNo[slot] = fileNo;
            work->readId[slot] = -1;
            work->mode[slot] = mode;
            break;
        }
        slot++;
        if (slot >= 20) {
            slot = 0;
        }
    }
}
