#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern void MCW_OpenMcWindow(s32 message);
extern void func_6A6990(s32 msgNo, s32 *args);
typedef struct SlFileHead { u8 unk0; char unk1[0xE]; char unkF[0x12]; u8 unk21; u8 unk22; u8 unk23; u8 unk24; u8 pad25; s16 unk26; u8 unk28; u8 unk29; u8 unk2A; u8 unk2B; u8 unk2C; u8 unk2D; } SlFileHead;
extern void func_0057B0D8(s32 mode);
extern u8 D_00654686;
extern s32 MCW_CloseMcWindowIsEnd(void);
extern u8 *func_0057F720(void);
extern s32 func_0057AB98(s32 *result);
extern void func_0057B298(void);
extern void func_0057AB40(void);
typedef struct SlLastSaveInfo { u8 pad0[0x25AD]; u8 unk25AD; u8 unk25AE; u8 pad25AF[0x2C1]; s16 unk2870; u8 pad2872[0x4B0]; u8 unk2D22; u8 pad2D23[9]; u8 slot; u8 unk2D2D; u8 unk2D2E; u8 unk2D2F; u8 unk2D30; u8 unk2D31; u8 unk2D32; } SlLastSaveInfo;
#define SL_LAST_SAVE ((SlLastSaveInfo *)0x01FFD000)
extern s32 D_006539E8;
extern void func_0057B6F0(void);
extern s32 D_006539E0;
extern s32 func_6A6EA0(void);
extern u8 D_006541F1;
extern s8 D_00654687;
extern s32 D_006539E4;
extern s32 func_00579DD8(void);
extern void func_6A6620(s32 msgNo, s32 *args);
extern s32 func_0057EAF8(s32 overwrite, s16 arg1, s16 arg2);
extern s32 func_0057B3E0(void);
extern SlFileHead D_00653A00[];
extern s32 func_0057B3C8(void);
extern s32 func_0057A2C0(void);
extern void func_0057B400(void);
typedef struct SlSaveWork { s32 unk0; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; } SlSaveWork;
extern void func_00579E28(u16 fileNo);
extern void func_0057A808(void);
extern void func_00579C30(s8 fadeOut);
extern s32 MCW_OpenMcWindowIsEnd(void);
extern void func_0057A1D8(void);
extern void MCW_CloseMcWindow(void);
extern s32 MCW_GetMcWindowKey(void);
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_00653CE0[16];
extern void func_6A6E88(void);
/* code */
/* Game-data save screen task: loads the screen, asks for confirmation, checks/formats the memory card, lists the files, writes the chosen one and closes. */
void func_0057DFC8(Task *task)
{
    SlSaveWork *work = (SlSaveWork *)task->state;
    s32 result;
    s32 ret;
    s32 key;
    s32 file;
    s32 handle;

    switch (work->unk0) {
    case 0:
        work->unk18 = _DISC_RegistReadFile(0x6489, 4, 0xFFFFFFFF);
        if (work->unk18 == -1) {
            break;
        }
        work->unk0 = 1;
    case 1:
        work->unk1C = _DISC_RegistReadFile(0x648A, 4, 0xFFFFFFFF);
        if (work->unk1C != -1) {
            work->unk0 = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->unk18) && DISC_ReadEndChk(work->unk1C)) {
            func_00579E28(0x6489);
            FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(0x648A)));
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0057F720();
            func_00579C30(1);
            func_6A6620(-1, NULL);
            work->unk0 = 3;
        }
        break;
    case 3:
        if (func_00579DD8() == 1) {
            work->unk0 = 4;
        }
        break;
    case 4:
        if (work->padOn == 1) {
            work->unk0 = 5;
        }
        break;
    case 5:
        func_0057AB40();
        func_6A6990(0x32, NULL);
        work->unk0 = 6;
        break;
    case 6:
        if (func_0057AB98(&result) == 1) {
            if (result == 1) {
                func_6A6990(-1, NULL);
                work->unk0 = 7;
            } else {
                work->unk0 = 0x21;
            }
        }
        break;
    case 7:
        MCW_OpenMcWindow(0);
        work->nextState = 8;
        work->unk0 = 0x1C;
        break;
    case 8:
        ret = MC_GetInfo(&D_006539E0, &D_006539E4, &D_006539E8);
        if (ret == 1) {
            if (D_006539E0 == 2) {
                if (D_006539E8 == 1) {
                    work->unk0 = 0xD;
                } else {
                    MCW_CloseMcWindow();
                    work->unk14 = 6;
                    work->nextState = 0xA;
                    work->unk0 = 0x1D;
                }
            } else {
                MCW_CloseMcWindow();
                work->unk14 = 1;
                work->nextState = 9;
                work->unk0 = 0x1D;
            }
        }
        break;
    case 9:
        if (MC_GetInfo(&D_006539E0, NULL, NULL) == 1 && D_006539E0 == 2) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 8;
            work->unk0 = 0x1D;
        } else if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 10:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 7;
                work->nextState = 0xB;
                work->retryState = 0x1D;
                work->unk0 = 0x1E;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 5;
                work->retryState = 0x1D;
                work->unk0 = 0x1E;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 8;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 11:
        ret = MC_Format();
        if (ret == 1) {
            MCW_CloseMcWindow();
            work->nextState = 0xE;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 8;
            work->nextState = 0xC;
            work->unk0 = 0x1D;
        }
        break;
    case 12:
        if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 13:
        ret = func_0057A2C0();
        if (ret == 1) {
            func_0057A808();
            MCW_CloseMcWindow();
            work->nextState = 0x10;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            work->unk0 = 8;
        }
        break;
    case 14:
        if (MC_GetInfo(&D_006539E0, &D_006539E4, &D_006539E8) == 1) {
            work->unk0 = 0xF;
        }
        break;
    case 15:
        ret = func_0057A2C0();
        if (ret == 1) {
            func_0057A808();
            work->unk0 = 0x10;
        } else if (ret == -1) {
            work->unk0 = 0xE;
        }
        break;
    case 16:
        D_006541F1 = 0x10;
        func_0057B0D8(1);
        func_6A6990(0x33, NULL);
        work->unk0 = 0x12;
        break;
    case 17:
        func_0057B400();
        work->unk0 = 0x12;
        break;
    case 18:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_0057B3C8();

            if (sel == 0) {
                SNDDRV_StartSound(0xFD);
                MC_InitSLSize();
                file = func_0057B3E0();
                D_00654687 = file;
                if (D_00653A00[file].unk0 == 0xFE) {
                    if (D_006539E4 >= 0x5EU) {
                        MCW_OpenMcWindow(0x10);
                        work->nextState = 0x14;
                        work->unk0 = 0x1C;
                    } else {
                        MCW_OpenMcWindow(9);
                        work->nextState = 0x13;
                        work->unk0 = 0x1C;
                    }
                } else {
                    MCW_OpenMcWindow(0xE);
                    work->nextState = 0x19;
                    work->unk0 = 0x1C;
                }
                func_0057B6F0();
            } else if (sel == 1) {
                func_0057B298();
                func_6A6990(-1, NULL);
                work->unk0 = 5;
            }
        } else if (ret == -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_OpenMcWindow(0);
            work->nextState = 8;
            work->unk0 = 0x1C;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 9;
            work->unk0 = 0x1C;
        }
        break;
    case 19:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 20:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 0xA;
                work->nextState = 0x15;
                work->unk0 = 0x1D;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 0x11;
                work->unk0 = 0x1D;
            }
        } else if (ret == -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 21:
        ret = func_0057EAF8(0, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            D_00654687 = D_00654686;
            SL_LAST_SAVE->slot = D_00653CE0[D_00654687].slot;
            head = &D_00653A00[D_00654687];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 0xB;
            work->nextState = 0x16;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0xC;
            work->nextState = 0x17;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 22:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x1F;
            work->unk0 = 0x1D;
        }
        break;
    case 23:
    case 24:
        if (MCW_GetMcWindowKey() != -1) {
            func_0057B298();
            MCW_CloseMcWindow();
            func_6A6990(-1, NULL);
            work->nextState = 5;
            work->retryState = 0x1D;
            work->unk0 = 0x1E;
        }
        break;
    case 25:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            key = MCW_GetMcWindowKey();
            if (key == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 0xD;
                work->nextState = 0x1A;
                work->unk0 = 0x1D;
            } else if (key == 1) {
                MCW_CloseMcWindow();
                work->nextState = 0x11;
                work->unk0 = 0x1D;
            }
        } else if (ret == -1) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 7;
            work->unk0 = 0x1E;
        }
        break;
    case 26:
        ret = func_0057EAF8(1, work->unk20, work->unk22);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            SL_LAST_SAVE->slot = D_00653CE0[D_00654687].slot;
            head = &D_00653A00[D_00654687];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 0xB;
            work->nextState = 0x16;
            work->unk0 = 0x1D;
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0xC;
            work->nextState = 0x17;
            work->unk0 = 0x1D;
        } else if (ret == -2) {
            func_0057B298();
            func_6A6990(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 9;
            work->unk0 = 0x1D;
        }
        break;
    case 27:
        break;
    case 28:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->unk0 = work->nextState;
        }
        break;
    case 29:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            if (work->unk14 != -1) {
                MCW_OpenMcWindow(work->unk14);
                work->unk14 = -1;
                work->unk0 = 0x1C;
            } else {
                work->unk0 = work->nextState;
            }
        }
        break;
    case 30:
        if (MC_CheckConnect() != 0) {
            work->unk0 = work->retryState;
        }
        break;
    case 31:
        func_00579C30(0);
        func_6A6E88();
        work->unk0 = 0x20;
        break;
    case 32:
        ret = func_00579DD8();
        if (ret == 1) {
            s32 end = func_6A6EA0();

            if (end == ret) {
                func_0057A1D8();
                handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
                FIFO_OpenMemory(handle);
                FIFO_UnLockMemory(handle);
                FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
                work->stat = end;
                work->unk0 = 0x23;
            }
        }
        break;
    case 33:
        func_00579C30(0);
        func_6A6E88();
        work->unk0 = 0x22;
        break;
    case 34:
        if (func_00579DD8() == 1 && func_6A6EA0() == 1) {
            func_0057A1D8();
            handle = FIFO_GetHandle(DISC_GetFifoId(0x648A));
            FIFO_OpenMemory(handle);
            FIFO_UnLockMemory(handle);
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->unk0 = 0x23;
        }
        break;
    }
}
