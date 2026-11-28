#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern void MCW_OpenMcWindow(s32 message);
extern void MCW_CloseMcWindow(void);
extern s32 MCW_GetMcWindowKey(void);
extern s32 MCW_OpenMcWindowIsEnd(void);
extern s32 MCW_CloseMcWindowIsEnd(void);
extern s32 func_0051DBF0(s32 step, s32 arg1);
/* code */
/* Memory card check task: checks the card in two steps and shows the result windows. */
void func_0051DA28(Task *task)
{
    McCheckWork *work = (McCheckWork *)task->state;
    s32 result;

    switch (work->state) {
    case 0:
        MCW_OpenMcWindow(0);
        work->nextState = 1;
        work->state = 5;
        break;
    case 1:
        result = func_0051DBF0(0, 0);
        if (result == 1) {
            MCW_CloseMcWindow();
            work->nextState = 7;
            work->state = 6;
        } else if (result == 2) {
            work->state = 2;
            work->unkC = 0;
        } else if (result == 3) {
            work->unkC = 1;
            work->state = 2;
        }
        break;
    case 2:
        result = func_0051DBF0(1, 0);
        if (result == 1) {
            MCW_CloseMcWindow();
            work->nextState = 7;
            work->state = 6;
        } else if (result == 2) {
            MCW_CloseMcWindow();
            if (work->unkC == 1) {
                work->message = 0x12;
            } else {
                work->message = 0x11;
            }
            work->nextState = 3;
            work->state = 6;
        } else if (result == 3) {
            MCW_CloseMcWindow();
            work->message = 0x12;
            work->nextState = result;
            work->state = 6;
        }
        break;
    case 3:
        MCW_OpenMcWindow(work->message);
        work->state = 4;
        break;
    case 4:
        result = MCW_GetMcWindowKey();
        if (result == 1) {
            MCW_CloseMcWindow();
            work->nextState = 0;
            work->state = 6;
        } else if (result == 0) {
            MCW_CloseMcWindow();
            work->nextState = 7;
            work->state = 6;
        }
        break;
    case 5:
        if (MCW_OpenMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 6:
        if (MCW_CloseMcWindowIsEnd() == 1) {
            work->state = work->nextState;
        }
        break;
    case 7:
        work->isEnd = 1;
        work->state = 8;
        break;
    case 8:
        break;
    }
}
