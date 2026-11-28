#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InputCharaNameWork { u8 state; u8 charaNo; char name[16]; } InputCharaNameWork;
extern Task *D_00543514;
extern s32 D_00543518;
extern void INPUTNAME_Init(void);
extern void INPUTNAME_Open(s32 mode, s32 id);
extern void INPUTNAME_SuspendON(void);
extern void INPUTNAME_SuspendOFF(void);
extern void INPUTNAME_Close(void);
extern s32 INPUTNAME_IsEnd(void);
extern void INPUTNAME_GetInfo(s32 *result);
extern void INPUTNAME_GetName(char *dst);
extern void YESNOMESW_Init(void);
extern void YESNOMESW_Open(s32 msgNo, s32 *msg);
extern void YESNOMESW_Close(void);
extern void YESNOMESW_GetInfo(s32 *result);
extern s32 YESNOMESW_IsEnd(void);
extern void INFOW_Init(void);
extern void INFOW_Open(s32 msgNo, s32 *args);
extern void INFOW_SuspendON(void);
extern void INFOW_SuspendOFF(void);
extern void INFOW_Close(void);
extern s32 INFOW_IsEnd(void);
extern void FADEOUT_Start(s32 frames);
extern s32 FADEOUT_IsEnd(void);
extern void FADE_Reset(void);
extern char *strcpy(char *dst, const char *src);
/* code */
/* Character name input task: name entry, confirmation, then stores the name (trailing spaces cut) and fades out. */
void func_00518B58(Task *task)
{
    s32 info[4];
    InputCharaNameWork *work = (InputCharaNameWork *)task->state;
    char *name;
    s32 i;
    s32 found;
    s32 ended;

    switch (work->state) {
    case 0:
        INPUTNAME_Init();
        YESNOMESW_Init();
        INFOW_Init();
        INPUTNAME_Open(0, work->charaNo);
        INFOW_Open(0x55, NULL);
        work->state = 1;
        break;
    case 1:
        INPUTNAME_GetInfo(info);
        if (info[0] == 10) {
            INPUTNAME_SuspendON();
            INFOW_SuspendON();
            YESNOMESW_Open(0x2A, NULL);
            work->state = 2;
        } else if (info[0] == 2) {
            D_00543518 = 2;
            FADEOUT_Start(6);
            work->state = 5;
        }
        break;
    case 2:
        YESNOMESW_GetInfo(info);
        if (info[0] == 2) {
            YESNOMESW_Close();
            INPUTNAME_SuspendOFF();
            INFOW_SuspendOFF();
            work->state = 1;
        } else if (info[0] == 1) {
            name = work->name;
            found = 0;
            INPUTNAME_GetName(name);
            for (i = 11; i >= 0; i--) {
                if (strncmp(&work->name[i], " ", 1) != 0) {
                    found = 1;
                    name[i + 1] = 0;
                    break;
                }
            }
            if (!found) {
                work->name[0] = 0;
            }
            strcpy((char *)0x01FDE880, name);
            FADEOUT_Start(6);
            work->state = 3;
            D_00543518 = 1;
        }
        break;
    case 3:
        if (FADEOUT_IsEnd() == 1) {
            INPUTNAME_Close();
            INFOW_Close();
            YESNOMESW_Close();
            work->state = 4;
        }
        break;
    case 4:
        if ((i = INPUTNAME_IsEnd()) == 1 && (ended = INFOW_IsEnd()) == 1 && YESNOMESW_IsEnd() == 1) {
            FADE_Reset();
            SYS_DelTask(task);
            D_00543514 = NULL;
        }
        break;
    case 5:
        if (FADEOUT_IsEnd() == 1) {
            INPUTNAME_Close();
            INFOW_Close();
            work->state = 6;
        }
        break;
    case 6:
        if ((ended = INPUTNAME_IsEnd()) == 1 && INFOW_IsEnd() == 1) {
            FADE_Reset();
            SYS_DelTask(task);
            D_00543514 = NULL;
        }
        break;
    }
}
