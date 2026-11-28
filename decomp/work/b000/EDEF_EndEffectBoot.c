#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00104C00(Task *task);
/* code */
/* Starts the end-of-scene effect task (4 bytes of cleared state) unless it is already running. */
void EDEF_EndEffectBoot(void)
{
    Task *task;

    if (D_00285890 == NULL) {
        task = SYS_RgstTask(func_00104C00, 4, 0x63);
        memset(task->state, 0, 4);
        D_00285890 = task;
    }
}
