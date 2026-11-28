#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlLoadWork { s32 state; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; } SlLoadWork;
typedef struct SlSaveFileEntry { char path[0x40]; u16 year; u8 month; u8 day; u8 hour; u8 min; u8 sec; u8 slot; } SlSaveFileEntry;
extern SlSaveFileEntry D_005453E0[16];
extern SlFileHead D_00545100[];
extern s32 D_005450E0;
extern s32 D_005450E4;
extern s32 D_005450E8;
extern u8 D_005458F0;
extern u8 D_005458F1;
extern s8 D_00545D87;
extern char D_005447C8[];
extern char *strcpy(char *dst, const char *src);
extern char *strcat(char *dst, const char *src);
extern void INFOW_Open(s32 msgNo, s32 *args);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void INFOW_Close(void);
extern s32 INFOW_IsEnd(void);
extern void MCW_OpenMcWindow(s32 message);
extern void MCW_CloseMcWindow(void);
extern s32 MCW_OpenMcWindowIsEnd(void);
extern s32 MCW_CloseMcWindowIsEnd(void);
extern s32 MCW_GetMcWindowKey(void);
extern void func_0051FF20(s8 fadeOut);
extern s32 func_005200C8(void);
extern void func_00520118(u16 fileNo);
extern void func_005204C8(void);
extern s32 func_005205B0(void);
extern void func_00520AF8(void);
extern void func_00520E30(void);
extern s32 func_00520E88(s32 *result);
extern void func_005213C8(s32 mode);
extern void func_00521588(void);
extern s32 func_005216B8(void);
extern s32 func_005216D0(void);
extern void func_005216F0(void);
extern void func_005219E0(void);
extern void func_00525B60(void);
/* code */
/* Game-data load screen task: loads the screen, asks for confirmation, checks the memory card, lists the files, reads the chosen one and closes. */
void func_00523300(Task *task)
{
    SlLoadWork *work = (SlLoadWork *)task->state;
    s32 result;
    s32 ret;
    s32 file;
    s32 handle;

    switch (work->state) {
    case 0:
        work->unk18 = _DISC_RegistReadFile(0x6489, 4, 0xFFFFFFFF);
        if (work->unk18 != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->unk18) == 1) {
            func_00520118(0x6489);
            FIFO_LockMemory(FIFO_GetMemory(0xD837, 0xF200));
            func_0051FF20(1);
            INFOW_Open(-1, NULL);
            work->state = 2;
        }
        break;
    case 2:
        if (func_005200C8() == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (work->padOn == 1) {
            work->state = 4;
        }
        break;
    case 4:
        func_00520E30();
        INFOW_ChangeMessage(0x56, NULL);
        work->state = 5;
        break;
    case 5:
        if (func_00520E88(&result) == 1) {
            if (result == 1) {
                INFOW_ChangeMessage(-1, NULL);
                work->state = 6;
            } else {
                work->state = 0x18;
            }
        }
        break;
    case 6:
        MCW_OpenMcWindow(0);
        work->nextState = 7;
        work->state = 0x13;
        break;
    case 7:
        ret = MC_GetInfo(&D_005450E0, &D_005450E4, &D_005450E8);
        if (ret == 1) {
            if (D_005450E0 == 2) {
                if (D_005450E8 == 1) {
                    work->state = 10;
                } else {
                    MCW_CloseMcWindow();
                    work->unk14 = 2;
                    work->nextState = 9;
                    work->state = 0x14;
                }
            } else {
                MCW_CloseMcWindow();
                work->unk14 = 1;
                work->nextState = 8;
                work->state = 0x14;
            }
        }
        break;
    case 8:
        if (MC_GetInfo(&D_005450E0, NULL, NULL) == 1 && D_005450E0 == 2) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (MCW_GetMcWindowKey() != -1) {
            MCW_CloseMcWindow();
            work->nextState = 4;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 9:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                MCW_CloseMcWindow();
                work->nextState = 4;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        }
        break;
    case 10:
        ret = func_005205B0();
        if (ret == 1) {
            if (D_005458F0 == 0) {
                MCW_CloseMcWindow();
                work->unk14 = 2;
                work->nextState = 0xB;
                work->state = 0x14;
            } else {
                func_00520AF8();
                MCW_CloseMcWindow();
                work->nextState = 0xC;
                work->state = 0x14;
            }
        } else if (ret == -1) {
            work->state = 7;
        }
        break;
    case 11:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                MCW_CloseMcWindow();
                work->nextState = 4;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            MCW_CloseMcWindow();
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x14;
        } else if (ret == -2) {
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        }
        break;
    case 12:
        D_005458F1 = 0x10;
        func_005213C8(0);
        INFOW_ChangeMessage(0x57, NULL);
        work->state = 0xD;
        break;
    case 13:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            s32 sel = func_005216B8();

            if (sel == 0) {
                file = func_005216D0();
                if (D_00545100[file].unk0 == 0xFF) {
                    SNDDRV_StartSound(0xFD);
                    func_005219E0();
                    MCW_OpenMcWindow(0xF);
                    work->nextState = 0xE;
                    work->state = 0x13;
                } else if (D_00545100[file].unk0 != 0xFE) {
                    SNDDRV_StartSound(0xFD);
                    func_005219E0();
                    D_00545D87 = file;
                    strcpy(D_005447C8, D_005453E0[file].path);
                    strcat(D_005447C8, D_005453E0[file].path);
                    MC_InitSLSize();
                    MCW_OpenMcWindow(3);
                    work->nextState = 0xF;
                    work->state = 0x13;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            } else if (sel == 1) {
                func_00521588();
                INFOW_ChangeMessage(-1, NULL);
                work->state = 4;
            }
        } else if (ret == -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            work->unk14 = 0;
            work->nextState = 7;
            work->state = 0x12;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_OpenMcWindow(1);
            work->nextState = 8;
            work->state = 0x13;
        }
        break;
    case 14:
        ret = MC_CheckConnect();
        if ((u32)ret < 2) {
            if (MCW_GetMcWindowKey() != -1) {
                func_005216F0();
                MCW_CloseMcWindow();
                work->nextState = 0xD;
                work->retryState = 0x14;
                work->state = 0x15;
            }
        } else if (ret == -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 6;
            work->retryState = 0x14;
            work->state = 0x15;
        }
        break;
    case 15:
        handle = FIFO_GetHandle(0xD837);
        ret = MC_Read(D_005447C8, FIFO_GetAddress(handle), 0xF200);
        if (ret == 1) {
            SlFileHead *head;

            SNDDRV_StartSound(0x103);
            func_00525B60();
            SL_LAST_SAVE->slot = D_005453E0[D_00545D87].slot;
            head = &D_00545100[D_00545D87];
            SL_LAST_SAVE->unk2D2D = head->unk28;
            SL_LAST_SAVE->unk2D2E = head->unk29;
            SL_LAST_SAVE->unk2D2F = head->unk2A;
            SL_LAST_SAVE->unk2D30 = head->unk2B;
            SL_LAST_SAVE->unk2D31 = head->unk2C;
            SL_LAST_SAVE->unk2D32 = head->unk2D;
            MCW_CloseMcWindow();
            work->unk14 = 5;
            work->nextState = 0x10;
            work->state = 0x14;
        } else if (ret == -1 || ret == -3) {
            MCW_CloseMcWindow();
            work->unk14 = 4;
            work->nextState = 0x11;
            work->state = 0x14;
        } else if (ret == -2) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->unk14 = 1;
            work->nextState = 8;
            work->state = 0x14;
        } else if (ret == -4) {
            MCW_CloseMcWindow();
            work->unk14 = 0xF;
            work->nextState = 0x11;
            work->state = 0x14;
        }
        break;
    case 16:
        if (MCW_GetMcWindowKey() != -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->nextState = 0x16;
            work->state = 0x14;
        }
        break;
    case 17:
        if (MCW_GetMcWindowKey() != -1) {
            func_00521588();
            INFOW_ChangeMessage(-1, NULL);
            MCW_CloseMcWindow();
            work->retryState = 0x14;
            work->nextState = 4;
            work->state = 0x15;
        }
        break;
    case 18:
        break;
    case 19:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 20:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            if (work->unk14 != -1) {
                MCW_OpenMcWindow(work->unk14);
                work->unk14 = -1;
                work->state = 0x13;
            } else {
                work->state = work->nextState;
            }
        }
        break;
    case 21:
        if (MC_CheckConnect() != 0) {
            work->state = work->retryState;
        }
        break;
    case 22:
        func_0051FF20(0);
        INFOW_Close();
        work->state = 0x17;
        break;
    case 23:
        if (func_005200C8() == 1 && INFOW_IsEnd() == 1) {
            func_005204C8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 1;
            work->state = 0x1A;
        }
        break;
    case 24:
        func_0051FF20(0);
        INFOW_Close();
        work->state = 0x19;
        break;
    case 25:
        if (func_005200C8() == 1 && INFOW_IsEnd() == 1) {
            func_005204C8();
            FIFO_UnLockMemory(FIFO_GetHandle(0xD837));
            work->stat = 2;
            work->state = 0x1A;
        }
        break;
    }
}
