#include "common.h"
#include "game_decls.h"
/* decls */
extern void ADXF_Close(s32 adxf);
extern s32 ADXF_GetStat(s32 adxf);
extern void ADXF_StopNw(s32 adxf);
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 func_0010C7F0(u16 fileId);
/* code */
/* Advances every registered read file: stops its ADXF read, opens its FIFO memory, or closes it once the read has stopped. */
void func_0010B280(void)
{
    s32 i;
    s32 handle;
    s32 step;

    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId == 0xFFFF) {
        } else if (D_003CABB0[i].unk7 == 2) {
            step = D_003CABB0[i].unk5;
            switch (step) {
            case 2:
                ADXF_StopNw(D_003CABB0[i].adxf);
                step = 3;
                D_003CABB0[i].unk7 = step;
                break;
            case 3:
                if (D_003CABB0[i].unk6 == 0) {
                    FIFO_OpenMemory(FIFO_GetHandle(D_003CABB0[i].fileId));
                } else if (D_003CABB0[i].unk6 == 2) {
                    if (D_003CABB0[i].unk8 == 0xFFFFFFFF && func_0010C7F0(D_003CABB0[i].fileId) != 0) {
                        DISC_GetFifoId(D_003CABB0[i].fileId);
                        FIFO_OpenMemory(FIFO_GetHandle(D_003CABB0[i].fileId + 0x6590));
                    }
                } else {
                    break;
                }
            case 1:
                func_0010C010(D_003CABB0[i].handle);
                break;
            }
        } else if (D_003CABB0[i].unk7 == 3 && ADXF_GetStat(D_003CABB0[i].adxf) == 1) {
            ADXF_Close(D_003CABB0[i].adxf);
            handle = FIFO_GetHandle(D_003CABB0[i].fileId);
            FIFO_UnLockMemory(handle);
            FIFO_FreeMemory(handle);
            func_0010C010(D_003CABB0[i].handle);
            D_003D7941--;
        }
    }
}
