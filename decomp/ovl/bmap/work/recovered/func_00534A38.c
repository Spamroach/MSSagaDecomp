#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
extern void FMAP_DISC_ReadCancel(s16 readId, s16 fileNo);
/* code */
/* Removes a file from the preload list, finishing (open/expand) or cancelling its disc read. */
void func_00534A38(s16 fileNo)
{
    FmapSakiWork *work;
    s16 i;
    s16 readId;
    register s32 sentinel __asm__("$2");

    if (FMAP_glb_task_saki_info == 0) {
        return;
    }
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        if (work->fileNo[i] != fileNo) {
            continue;
        }
        readId = work->readId[i];
        if (readId == -2) {
            switch (work->mode[i]) {
            case 0:
                break;
            case 1:
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[i])));
                break;
            case 2:
                break;
            case 3:
                DISC_RegistTenkai(work->fileNo[i], 1, 0);
                break;
            }
        } else if (readId != ({
            sentinel = -1;
            __asm__ ("" : "+r"(sentinel));
            sentinel;
        })) {
            if (DISC_ReadEndChk(work->readId[i]) != 1) {
                FMAP_DISC_ReadCancel(work->readId[i], work->fileNo[i]);
            } else {
                switch (work->mode[i]) {
                case 0:
                case 1:
                    FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[i])));
                    break;
                case 2:
                case 3:
                    DISC_RegistTenkai(work->fileNo[i], 1, 0);
                    break;
                }
            }
        }
        work->readId[i] = -1;
        work->fileNo[i] = -1;
    }
}
