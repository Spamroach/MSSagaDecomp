#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Cancels a read request; 1 accepted, -1 unknown id, -2 nothing to cancel. */
s32 DISC_ReadCancel(s8 readId)
{
    DiscReadFile *file;
    s32 i;
    s32 slot;

    if ((u8)readId > 10) {
        for (;;) {
        }
    }
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].handle == readId) {
            break;
        }
    }
    if (i == 10) {
        return -1;
    }
    slot = i;
    /* Another request on the same file: just mark this one cancelled.
     * (The break has to stay on the line of its if: a line note between them changes the code.) */
    for (i = 0; i < 10; i++) {
        if (slot == i) {
            continue;
        }
        if (D_003CABB0[slot].fileId == 0xFFFF) break;
        if (D_003CABB0[slot].fileId == D_003CABB0[i].fileId) {
            D_003CABB0[slot].unk7 = 1;
            return 1;
        }
    }
    file = &D_003CABB0[slot];
    if (file->refCount == 1) {
        file->unk7 = 2;
        return 1;
    }
    if (file->refCount >= 2) {
        file->unk7 = 1;
        file->refCount--;
        if (file->flags & 4) {
            if (file->unk6 == 2 && D_003CABB0[slot].unk8 == 0xFFFFFFFF) {
                DISC_GetFifoId(file->fileId);
                FIFO_OpenMemory(FIFO_GetHandle(file->fileId + 0x6590));
            }
        }
        return 1;
    }
    return -2;
}
