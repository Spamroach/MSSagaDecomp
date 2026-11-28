#include "common.h"
#include "game_decls.h"
#include "emov_decls.h"
/* decls */
extern void func_005179C0(Task *task);
extern Task *D_00536510;
/* code */
/* Registers the ending-movie task and resets its step counter. */
void ENDMOVIE_Start(void)
{
    Task *task;

    task = SYS_RgstTask(func_005179C0, 8, 0xFF);
    D_00536510 = task;
    task->state[0] = 0;
}
