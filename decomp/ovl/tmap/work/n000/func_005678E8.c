#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct InputMsNameWork { u8 state; u8 pad1[3]; s32 msNo; char name[0x20]; } InputMsNameWork;
extern Task *D_0064F950;
extern void INPUTNAME_Init(void);
extern void INPUTNAME_Open(s32 mode, s32 id);
extern void INPUTNAME_Close(void);
extern s32 INPUTNAME_IsEnd(void);
extern void INPUTNAME_GetInfo(s32 *result);
extern void INPUTNAME_GetName(char *dst);
extern char *strcpy(char *dst, const char *src);
extern void func_6A6990(s32 msgNo, s32 *args);
extern void func_69C110(s32 frames);
extern s32 func_69C190(void);
extern void func_69C1B8(void);
/* code */
/* Mobile suit name input task: name entry, stores the name (trailing full-width spaces cut), then fades out. */
void func_005678E8(Task *task)
{
    s32 info[4];
    InputMsNameWork *work = (InputMsNameWork *)task->state;
    s32 i;
    s32 found;

    switch (work->state) {
    case 0:
        INPUTNAME_Init();
        INPUTNAME_Open(1, work->msNo);
        func_6A6990(0x4F, NULL);
        work->state = 1;
        break;
    case 1:
        INPUTNAME_GetInfo(info);
        if (info[0] == 10) {
            found = 0;
            INPUTNAME_GetName(work->name);
            for (i = 14; i >= 0; i -= 2) {
                if (strncmp(&work->name[i], "\201\100", 2) != 0) { /* not a full-width space */
                    found = 1;
                    work->name[i + 2] = 0;
                    break;
                }
            }
            if (!found) {
                work->name[0] = 0;
            }
            /* msNo >= 0: a unit record (0x7C bytes each); negative: a record of the 0x48-byte table before it */
            if (work->msNo >= 0) {
                strcpy((char *)(0x01FDEDA8 + work->msNo * 0x7C), work->name);
            } else {
                strcpy((char *)(0x01FDDB90 + -work->msNo * 0x48), work->name);
            }
            func_69C110(6);
            work->state = 2;
        } else if (info[0] == 2) {
            func_69C110(6);
            work->state = 2;
        }
        break;
    case 2:
        if (func_69C190() == 1) {
            INPUTNAME_Close();
            work->state = 3;
        }
        break;
    case 3:
        if (INPUTNAME_IsEnd() == 1) {
            func_69C1B8();
            SYS_DelTask(task);
            D_0064F950 = NULL;
        }
        break;
    }
}
