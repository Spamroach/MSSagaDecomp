#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct EdefEndWork { s16 step; s16 timer; } EdefEndWork;
extern s32 (*D_00285B90[])(EdefEndWork *work);
/* code */
/* End-of-scene effect task: runs the current step handler until one returns 1. */
void func_00104C00(Task *task)
{
    EdefEndWork *work;

    do {
        work = (EdefEndWork *)task->state;
    } while (D_00285B90[work->step](work) != 1);
}
