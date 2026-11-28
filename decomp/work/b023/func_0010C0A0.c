#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Compacts the read-file table, moving used entries down over free ones. */
void func_0010C0A0(void)
{
    s32 i;
    s32 j;
    s32 used;
    u16 fileId;
    s64 freeId; /* has to be 64-bit: a 32-bit one is merged with the compared 0xFFFF by the compiler */

    used = 0;
    for (i = 0; i < 10; i++) {
        if (D_003CABB0[i].fileId != 0xFFFF) {
            used = 1;
            break;
        }
    }
    if (used) {
        for (i = 0; i < 9; i++) {
            fileId = D_003CABB0[i].fileId;
            freeId = 0xFFFF;
            if (fileId == 0xFFFF) {
                for (j = i + 1; j < 10; j++) {
                    if (D_003CABB0[j].fileId != 0xFFFF) {
                        break;
                    }
                }
                if (j == 10) {
                    break;
                }
                D_003CABB0[i].fileId = D_003CABB0[j].fileId;
                D_003CABB0[i].handle = D_003CABB0[j].handle;
                D_003CABB0[i].refCount = D_003CABB0[j].refCount;
                D_003CABB0[i].unk8 = D_003CABB0[j].unk8;
                D_003CABB0[i].flags = D_003CABB0[j].flags;
                D_003CABB0[i].unk5 = D_003CABB0[j].unk5;
                D_003CABB0[i].unk6 = D_003CABB0[j].unk6;
                D_003CABB0[i].unk7 = D_003CABB0[j].unk7;
                D_003CABB0[i].unkC = D_003CABB0[j].unkC;
                D_003CABB0[i].adxf = D_003CABB0[j].adxf;
                D_003CABB0[j].fileId = freeId;
                D_003CABB0[j].handle = -1;
                D_003CABB0[j].refCount = 0;
                D_003CABB0[j].unk8 = 0;
                D_003CABB0[j].flags = 0;
                D_003CABB0[j].unk5 = 0;
                D_003CABB0[j].unk6 = 0;
                D_003CABB0[j].unk7 = 0;
                D_003CABB0[j].unkC = 0;
                D_003CABB0[j].adxf = 0;
            }
        }
        D_003D7942 = 0;
    }
}
