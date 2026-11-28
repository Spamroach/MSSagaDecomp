/* MATCHING. What it took (see work/b023/scratch/z/ for the experiments):
 * - every access is D_003CABB0[i].x (no file pointer variable): the loop optimizer then makes the pointer giv
 *   from the last zero-offset access and increments it before the i*20 giv, as the original does.
 * - the size/type of a recognised header are assigned inside the magic loop (before the break), the fallback
 *   after it under `j >= 3`; the extra loop depth of that assignment is what puts size in $s4 and the pointer
 *   giv in $s5, and `type` is a separate s8.
 * - LAST-RESORT TRICK (the only one): the constant 2 stored to unk6 goes through a one-byte local struct that
 *   is zero-initialised before the loop (`state`). With a plain `unk6 = 2` the second loop pass pairs that
 *   QImode constant with the SImode `case 2` constant and hoists both out of the loop (they are then reloaded
 *   in $a2/$v1 and `next = total + size` is scheduled after the FIFO_UnLockMemory call: 17 instructions differ).
 *   The original keeps a QImode `li $v0,2` in the block after the switch; a QImode register whose first
 *   reference is outside the loop is not a loop movable, which is what `state` reproduces. An ordinary u8
 *   local does not work (it is promoted to SImode and the delay-slot pass then drops the load on the default
 *   path). The dead initialisation generates no code. The real source form is unknown. */
#include "common.h"
#include "game_decls.h"
/* decls */
extern int strncmp(const char *a, const char *b, unsigned int n);
/* code */
/* Unpacks (or copies) the files that finished loading into their destination buffers; returns 1 once over 0x17FFFF bytes were done this call. */
s32 func_0010BAE8(void)
{
    char *magic[3] = { "CMP0", "RLN0", "SD0" };
    struct {
        u8 value;
    } state = { 0 };
    s32 i;
    s32 j;
    s8 type;
    u32 size;
    u32 total;
    u32 next;
    u32 adr;
    s32 work;
    s32 handle;
    u8 *dst;
    PsDecHeader *src;
    s32 fifoId;
    s32 slot;

    total = 0;
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            continue;
        }
        if (D_003CABB0[i].unk5 != 3) {
            continue;
        }
        if (D_003CABB0[i].unk6 != 0) {
            continue;
        }
        if (D_003CABB0[i].unk7 >= 2) {
            continue;
        }
        if ((s8)func_0010C7A0(D_003CABB0[i].flags) != 0) {
            continue;
        }
        src = FIFO_GetAddress(FIFO_GetHandle(D_003CABB0[i].fileId));
        if (src == NULL) {
            for (;;) {
            }
        }
        for (j = 0; j < 3; j++) {
            if (strncmp((char *)src, magic[j], 4) == 0) {
                size = src->size;
                type = j;
                break;
            }
        }
        if (j >= 3) {
            size = D_003CABB0[i].unkC;
            type = 3;
        }
        adr = D_003CABB0[i].unk8;
        if (adr == 0xFFFFFFFF) {
            fifoId = D_003CABB0[i].fileId + 0x6590;
            work = FIFO_GetMemory(fifoId, size);
            if (work == -1) {
                continue;
            }
            work = FIFO_GetHandle(fifoId);
            FIFO_LockMemory(work);
            dst = FIFO_GetAddress(work);
        } else {
            slot = func_0010BE78(adr);
            if (slot >= 0) {
                if ((u8)D_003D78B8[slot].flag == 1) {
                    continue;
                }
                D_003D78B8[slot].flag = 1;
                dst = (u8 *)D_003D78B8[slot].adr;
            } else {
                dst = (u8 *)D_003CABB0[i].unk8;
            }
        }
        handle = FIFO_GetHandle(D_003CABB0[i].fileId);
        FIFO_LockMemory(handle);
        src = FIFO_GetAddress(handle);
        switch (type) {
        case 0:
            PS_DecZero(dst, src);
            break;
        case 1:
            PS_DecRunlen(dst, src);
            break;
        case 2:
            PS_DecSlide(dst, src);
            break;
        case 3:
            memcpy(dst, src, size);
            break;
        }
        state.value = 2;
        D_003CABB0[i].unk6 = state.value;
        next = total + size;
        FIFO_UnLockMemory(handle);
        FIFO_OpenMemory(handle);
        if (adr == 0xFFFFFFFF) {
            FIFO_UnLockMemory(work);
            if ((D_003CABB0[i].flags & 0xF) == 12) {
                func_0010C010(D_003CABB0[i].handle);
            } else {
                for (j = 0; j < D_003CABB0[i].refCount; j++) {
                    FIFO_CloseMemory(work);
                }
            }
        }
        total = next;
        if (next > 0x17FFFF) {
            return 1;
        }
    }
    return 0;
}
