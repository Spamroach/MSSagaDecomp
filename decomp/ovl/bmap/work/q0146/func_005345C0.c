#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Advances one preload request: starts its disc read, then opens/expands the file once loaded. */
void func_005345C0(s16 no)
{
    FmapSakiWork *work;
    s16 slot;
    s16 readId;

    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    slot = work->readId[no];
    if (slot == -1) {
        switch (work->mode[no]) {
        case 0:
            if (FIFO_CheckID(DISC_GetFifoId(work->fileNo[no]), 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 4, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        case 1:
            if (FIFO_CheckID(DISC_GetFifoId(work->fileNo[no]), 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 4, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        case 2:
            if (FIFO_CheckID(work->fileNo[no], 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 2, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        case 3:
            if (FIFO_CheckID(work->fileNo[no], 0) == 1) {
                work->fileNo[no] = slot;
            } else if ((readId = FMAP_DISC_RegistReadFile(work->fileNo[no], 2, 0xFFFFFFFF)) >= 0 || readId < -2) {
                work->readId[no] = readId;
            }
            break;
        }
    }
    if (work->readId[no] >= 0 && DISC_ReadEndChk(work->readId[no]) == 1) {
        switch (work->mode[no]) {
        case 0:
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->fileNo[no])));
            work->fileNo[no] = -1;
            work->readId[no] = -1;
            break;
        case 1:
            work->readId[no] = -2;
            break;
        case 2:
            DISC_RegistTenkai(work->fileNo[no], 1, 0);
            work->fileNo[no] = -1;
            work->readId[no] = -1;
            break;
        case 3:
            work->readId[no] = -2;
            break;
        }
    }
}
