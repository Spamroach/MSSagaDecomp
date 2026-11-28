#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_003D78C0[10];
extern s32 ADXF_GetStat(s32 adxf);
extern void ADXF_Close(s32 adxf);
/* code */
/* Polls the ADX file reads in progress and finishes (closes, unlocks or retries) the ones that ended. */
s32 func_0010B8B8(void)
{
    s32 i;
    s32 j;
    s32 stat;
    s32 type;
    s32 handle;
    u8 *retry;

    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
            continue;
        }
        if (D_003CABB0[i].unk5 != 2) {
            continue;
        }
        if (D_003CABB0[i].unk7 >= 2) {
            continue;
        }
        stat = ADXF_GetStat(D_003CABB0[i].adxf);
        if (stat == 1) {
            D_003CABB0[i].unk5 = 1;
        } else if (stat == 3) {
            D_003D7941--;
            ADXF_Close(D_003CABB0[i].adxf);
            type = D_003CABB0[i].flags & 0xF;
            func_0010C7A0(type);
            D_003CABB0[i].unk5 = 3;
            D_003CABB0[i].adxf = 0;
            handle = FIFO_GetHandle(D_003CABB0[i].fileId);
            FIFO_UnLockMemory(handle);
            if (type == 10) {
                func_0010C010(D_003CABB0[i].handle);
            } else if (type == 2) {
                D_003CABB0[i].unk6 = 2;
                for (j = 0; j < D_003CABB0[i].refCount; j++) {
                    FIFO_CloseMemory(handle);
                }
            } else {
                FIFO_CloseMemory(handle);
            }
        } else if (stat == 4) {
            ADXF_Close(D_003CABB0[i].adxf);
            if (D_003CABB0[i].flags & 0x10) {
                D_003CABB0[i].unk5 = 1;
                FIFO_UnLockMemory(handle);
                FIFO_FreeMemory(handle);
            } else if (D_003CABB0[i].flags & 0x20) {
                retry = &D_003D78C0[(u8)D_003CABB0[i].handle];
                if (++*retry >= 5) {
                    *retry = 1;
                    D_003CABB0[i].flags |= 0x10;
                }
                D_003CABB0[i].unk5 = 1;
                handle = FIFO_GetHandle(D_003CABB0[i].fileId);
                FIFO_UnLockMemory(handle);
                FIFO_FreeMemory(handle);
            }
        }
    }
    return 0;
}
