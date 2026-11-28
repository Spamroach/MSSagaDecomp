#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void func_0051A718(Task *task);
extern Task *D_00543928;
/* code */
/* Starts the task that loads the global game data and clears its two state bytes. */
void GLB_LoadGlbData(void)
{
    Task *task = SYS_RgstTask(func_0051A718, 2, 0xFF);
    u8 *state = task->state;

    D_00543928 = task;
    state[0] = 0;
    state[1] = 0;
}
