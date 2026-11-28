#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Registers a file for decompression (mode 0) or reopens an already expanded one (mode 1). */
s32 DISC_RegistTenkai(u16 fileNo, u8 mode, u32 adr)
{
    DiscReadFile *file;
    s32 i;
    s32 j;
    s32 freeSlot;
    s32 status;
    s32 readId;
    u8 initial; /* the 1 stored into a new entry; kept in a variable of its own, set before the loop */

    for (i = 0, initial = 1; i < 20; i++) {
        if (fileNo != D_003D78D0[i].fileNo) {
            continue;
        }
        if (mode == 1) {
            FIFO_OpenMemory(FIFO_GetHandle(D_003D78D0[i].fileNo));
            func_0010BF68(fileNo);
            return 0;
        }
        if (mode != 0) {
            continue;
        }
        freeSlot = -1;
        for (j = 0, file = D_003CABB0; j < 10; j++, file++) {
            if (file->fileId == fileNo) {
                status = func_0010C7A0(file->flags);
                if (file->unk8 == adr && status == 0) {
                    switch (file->unk7) {
                    case 0:
                    case 1:
                        file->refCount++;
                        func_0010BF68(fileNo);
                        return file->handle;
                    case 2:
                    case 3:
                    case 4:
                        return -1;
                    }
                }
            } else if (file->fileId == 0xFFFF && freeSlot < 0) {
                freeSlot = j;
            }
        }
        if (freeSlot < 0) {
            return -3;
        }
        readId = func_0010BEB8();
        if (readId == -1) {
            for (;;) {
            }
        }
        file = &D_003CABB0[freeSlot];
        file->fileId = fileNo;
        file->refCount = initial;
        D_003CABB0[freeSlot].unk8 = adr;
        file->unk5 = initial;
        file->handle = readId;
        file->flags |= 4;
        func_0010BF68(fileNo);
        return file->handle;
    }
    return -2;
}
