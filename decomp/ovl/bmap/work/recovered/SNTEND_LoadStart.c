#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00594CFC;
extern void func_0054F6E0(Task *task);
/* code */
void SNTEND_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_0054F6E0, 12, 255);
    u8 *state = task->state;
    D_00594CFC = task;
    ((s32 *)state)[2] = -1;
    state[0] = 0;
}
