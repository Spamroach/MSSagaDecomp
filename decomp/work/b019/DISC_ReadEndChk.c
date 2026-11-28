#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 func_0010C010(s8 readId);
/* code */
/* Checks whether a read request finished; 1 done, 0 busy, -1 unknown id, -2 table full. */
s32 DISC_ReadEndChk(s8 readId)
{
    DiscReadFile *file;
    s32 i;
    s32 j;
    s32 status;
    u32 refNo;
    u16 fileNo;

    if ((u8)readId > 10) {
        for (;;) {
        }
    }
    for (i = 0, file = D_003CABB0; i < 10; i++, file++) {
        if (file->fileId == 0xFFFF) {
            continue;
        }
        if (file->handle != readId) {
            continue;
        }
        status = func_0010C7A0(file->flags);
        if (status == 1) {
            if (file->unk5 == 3) {
                if ((file->flags & 0xF) == 2) {
                    /* Count a reference to the expanded file in the reference table. */
                    refNo = D_003CABB0[i].fileId;
                    for (j = 0; j < 20; j++) {
                        if (D_003D78D0[j].fileNo == (u16)refNo) {
                            D_003D78D0[j].refCount++;
                            break;
                        }
                        if (D_003D78D0[j].fileNo == 0xFFFF) {
                            D_003D78D0[j].fileNo = refNo;
                            D_003D78D0[j].refCount = 1;
                            break;
                        }
                    }
                    if (j >= 20) {
                        return -2;
                    }
                }
            } else {
                return 0;
            }
            if (--file->refCount == 0) {
                func_0010C010(file->handle);
            }
            return 1;
        } else if (status == 0) {
            if (file->unk6 == 2) {
                if (file->unk8 == 0xFFFFFFFF) {
                    fileNo = file->fileId;
                    if (FIFO_CheckID(fileNo + 0x6590, 0) != 1) {
                        file->unk6 = 0;
                        if (FIFO_CheckID(fileNo, 0) != 1) {
                            file->unk5 = 1;
                        } else {
                            return 0;
                        }
                        goto busy;
                    }
                }
            } else {
                return 0;
            }
            if (--file->refCount == 0) {
                func_0010C010(file->handle);
            }
            return 1;
        } else {
            for (;;) {
            }
        }
    busy:
        return 0;
    }
    return -1;
}
