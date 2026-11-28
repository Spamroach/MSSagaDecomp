#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 sceMSIn_PutMsg(void *port, s32 cable, s32 msg);
/* code */
/* Per-frame sound update: loads finished HD/BD banks to the IOP/SPU2, runs the effect fade and sends SE key-ons. */
void SND_Main(void)
{
    SndSifDmaData dma;
    u8 msg[8];
    s32 i;
    s32 j;
    s32 sent;
    u8 arg;
    u8 *hd;
    u8 *bd;
    s32 hdHandle;
    s32 bdHandle;

    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 5) {
            D_00443080 = 0;
            SND_naizoReset();
            sceSifFreeIopHeap((void *)D_00442D80[i].unk0);
            D_00443084--;
            for (j = 0; j < 1; j++) {
                if (D_00442F00[j].state == 1) {
                    D_00442F00[i].state = 0;
                }
            }
            D_00442DC8[i] = 0;
        }
    }

    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 1) {
            if (D_00442DC0[i].hdReadId >= 0 && DISC_ReadEndChk(D_00442DC0[i].hdReadId) == 1) {
                D_00442DC0[i].hdReadId = -1;
            }
            if (D_00442DC0[i].bdReadId >= 0 && DISC_ReadEndChk(D_00442DC0[i].bdReadId) == 1) {
                D_00442DC0[i].bdReadId = -1;
            }
            if (D_00442DC0[i].hdReadId < 0 && D_00442DC0[i].bdReadId < 0) {
                hdHandle = FIFO_GetHandle(DISC_GetFifoId(D_00442DC0[i].hdFile));
                hd = FIFO_GetAddress(hdHandle);
                bdHandle = FIFO_GetHandle(DISC_GetFifoId(D_00442DC0[i].bdFile));
                bd = FIFO_GetAddress(bdHandle);
                D_00443090 = SND_GetNotenoStartPos(hd);
                do {
                } while (SND_ExecRPC(&D_00442FC0, 1, 0) < 0);
                do {
                } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
                SND_BdTransToSPU2(hd + 0x10, &D_00442D80[i], bd);
                SND_HdTransToIOP(hd + 0x10, &D_00442D80[i], hd);
                do {
                } while (SND_ExecRPC(&D_00442FC0, 0x4000000B, (s32)&D_00442D80[i]) < 0);
                FIFO_OpenMemory(hdHandle);
                FIFO_OpenMemory(bdHandle);
                D_00442DC8[i] = 4;
                D_00443084++;
                do {
                } while (SND_ExecRPC(&D_00442FC0, 2, 0) < 0);
            }
        } else if (D_00442DC8[i] == 2) {
            hd = (u8 *)D_00442D80[i].unk0;
            bd = (u8 *)D_00442D80[i].unk4;
            D_00443090 = SND_GetNotenoStartPos(hd);
            do {
            } while (SND_ExecRPC(&D_00442FC0, 1, 0) < 0);
            do {
            } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
            SND_BdTransToSPU2(hd + 0x10, &D_00442D80[i], bd);
            SND_HdTransToIOP(hd + 0x10, &D_00442D80[i], hd);
            do {
            } while (SND_ExecRPC(&D_00442FC0, 0x4000000B, (s32)&D_00442D80[i]) < 0);
            D_00442DC8[i] = 4;
            D_00443084++;
            do {
            } while (SND_ExecRPC(&D_00442FC0, 2, 0) < 0);
        }
    }

    if (D_00443094 > 0) {
        D_00443094--;
        D_00443098 -= D_0044309C;
        do {
        } while (SND_ExecRPC(&D_00442FC0, 6, D_00443098) < 0);
        if (D_00443094 <= 0 || D_00443098 <= 0) {
            do {
            } while (SND_ExecRPC(&D_00442FC0, 9, 0) < 0);
            D_00443094 = -1;
        }
    } else if (D_00443094 == -1) {
        do {
        } while (SND_ExecRPC(&D_00442FC0, 6, 0x300) < 0);
        D_00443094 = 0;
    }

    sent = 0;
    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].state == 3) {
            D_00442F00[i].seNo = -1;
            D_00442F00[i].key = 0xFF;
            D_00442F00[i].state = 0;
        } else if (D_00442F00[i].state == 1) {
            if (sceMSIn_PutMsg(D_00442DD0, 0, (D_0044308C | 0xC0) & 0xFF) != 0) {
                for (;;) {
                }
            }
            /* The 1 and the final 0 go through one local: stored as plain constants, the 1 is hoisted out of
             * the loop into a saved register together with the state == 1 compare (the original reloads it). */
            msg[0] = 0xF9;
            arg = 1;
            msg[1] = arg;
            msg[2] = D_0044308C;
            msg[3] = D_00442F00[i].panpot;
            arg = 0;
            msg[4] = arg;
            if (sceMSIn_PutHsMsg(D_00442DD0, 0, msg) != 0) {
                for (;;) {
                }
            }
            msg[0] = 0xFD;
            msg[1] = 0x10;
            msg[2] = D_0044308C;
            msg[3] = D_00442F00[i].seNo;
            msg[4] = D_00442F00[i].key;
            msg[5] = D_00442F00[i].volume;
            msg[6] = 0;
            if (sceMSIn_PutHsMsg(D_00442DD0, 0, msg) != 0) {
                for (;;) {
                }
            }
            sent = 1;
            D_00442F00[i].state = 2;
        } else if (D_00442F00[i].state == 2) {
            if (SND_GetStat(i) == 0) {
                D_00442F00[i].state = 3;
            }
        }
    }

    if (sent) {
        u32 id;

        dma.data = (u32)&D_00442E00;
        dma.addr = D_00443088;
        dma.size = 0x100;
        dma.mode = 0;
        do {
            FlushCache(0);
            id = sceSifSetDma(&dma, 1);
            while (sceSifDmaStat(id) >= 0) {
            }
        } while (id == 0);
        D_00442E00.unk4 = 0;
    }
}
