/* Notes: (1) the result of FIFO_LockMemory is compared with -1 and the failure branch only sets locals that
 * are never read again. The branch produces no code, but it is what keeps -1 in a saved register and the
 * `freeSize = remain` store between the FIFO_LockMemory and FIFO_GetAddress calls. The two assignments in
 * it are a guess (a single constant assignment is folded away too early and does not match).
 * (2) func_0010C820 is called with a second argument (the kind) that its definition does not take, so the
 * call goes through a cast; the original call site evidently saw an old or implicit declaration.
 * (3) `return 0` inside the loop rather than `break` (order of `$v0 = 0` and `lq $s0` in the epilogue). */
#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 ADXF_OpenAfs(s32 ptid, s32 fid);
extern s32 ADXF_ReadNw(s32 adxf, s32 nsct, void *buf);
/* code */
/* Starts ADXF reads for registered files waiting to be read, as long as read slots and FIFO memory are free. */
s32 func_0010B430(void)
{
    DiscPtInfo *hdr;
    s32 i;
    s32 j;
    u16 fileId;
    s32 type;
    u32 kind;
    s32 size;
    s32 found;
    s32 ptid;
    s32 adxf;
    s32 handle;
    u32 freeSize;
    u32 remain;
    void *addr;

    i = 0;
    freeSize = FIFO_KaihoKanoSize();
    do {
        if (D_003D7940 <= D_003D7941) {
            return 0;
        }
        if (D_003CABB0[i].fileId != 0xFFFF && D_003CABB0[i].unk5 == 1 && D_003CABB0[i].unk7 < 2) {
            fileId = D_003CABB0[i].fileId;
            type = D_003CABB0[i].flags & 0xF;
            kind = (u8)func_0010C7A0(type);
            if (kind < 2) {
                if (kind == 0 && D_003CABB0[i].unk8 == 0xFFFFFFFF && func_0010C7F0(fileId) != 0) {
                    D_003CABB0[i].unk6 = 2;
                    D_003CABB0[i].unk5 = 3;
                    if (type == 0xC) {
                        func_0010C010(D_003CABB0[i].handle);
                    } else {
                        FIFO_CloseMemory(FIFO_GetHandle(fileId + 0x6590));
                    }
                } else {
                    size = ((s32 (*)())func_0010C820)(fileId, kind);
                    if (size != 0) {
                        if (type == 0xA) {
                            func_0010C010(D_003CABB0[i].handle);
                        } else {
                            D_003CABB0[i].unkC = size << 11;
                            D_003CABB0[i].unk5 = 3;
                            D_003CABB0[i].unk6 = 0;
                            FIFO_CloseMemory(FIFO_GetHandle(fileId));
                        }
                    } else {
                        if (!(D_003CABB0[i].flags & 0x70)) {
                            found = 0;
                            for (j = 0; j < 1; j++) {
                                if (fileId <= D_003CAC78[j].count) {
                                    ptid = (s8)D_003CAC78[j].id;
                                    if (j > 0) {
                                        fileId -= D_003CAC78[j - 1].count;
                                    }
                                    found = 1;
                                    break;
                                }
                            }
                            if (found) {
                                adxf = ADXF_OpenAfs(ptid, fileId);
                                hdr = &D_003CAC78[j].work;
                                size = hdr->fileSize[fileId];
                                D_003CABB0[i].flags |= 0x10;
                            } else {
                                for (;;) {
                                }
                            }
                        } else if (D_003CABB0[i].flags & 0x10) {
                            found = 0;
                            for (j = 0; j < 1; j++) {
                                if (fileId <= D_003CAC78[j].count) {
                                    ptid = (s8)D_003CAC78[j].id;
                                    if (j > 0) {
                                        fileId -= D_003CAC78[j - 1].count;
                                    }
                                    found = 1;
                                    break;
                                }
                            }
                            if (found) {
                                adxf = ADXF_OpenAfs(ptid, fileId);
                                if (adxf == 0) {
                                    for (;;) {
                                    }
                                }
                                hdr = &D_003CAC78[j].work;
                                size = hdr->fileSize[fileId];
                            } else {
                                for (;;) {
                                }
                            }
                        }
                        size <<= 11;
                        remain = freeSize - size;
                        if (remain > 0x37FFFF) {
                            handle = FIFO_GetMemory(fileId, size);
                            D_003CABB0[i].unkC = size;
                            if (handle != -1) {
                                if (FIFO_LockMemory(handle) == -1) {
                                    /* error path that sets only locals nobody reads afterwards */
                                    j = 0;
                                    found = 1;
                                }
                                freeSize = remain;
                                addr = FIFO_GetAddress(handle);
                                ADXF_ReadNw(adxf, size >> 11, addr);
                                D_003CABB0[i].adxf = adxf;
                                D_003CABB0[i].unk5 = 2;
                                D_003D7941++;
                            }
                        } else {
                            ADXF_Close(adxf);
                        }
                    }
                }
            }
        }
        i++;
    } while (i < 10);
    return 0;
}
