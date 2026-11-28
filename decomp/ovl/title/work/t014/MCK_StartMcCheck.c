#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct McCheckWork { s32 state; s32 nextState; s32 isEnd; s32 unkC; s32 message; } McCheckWork;
extern Task *D_00543B10;
extern void func_0051DA28(Task *task);
/* code */
/* Starts the memory card check task. */
void MCK_StartMcCheck(void)
{
    McCheckWork *work;

    D_00543B10 = SYS_RgstTask(func_0051DA28, 0x14, 0xFF);
    work = (McCheckWork *)D_00543B10->state;
    work->state = 0;
    work->isEnd = 0;
    work->unkC = 0;
}
