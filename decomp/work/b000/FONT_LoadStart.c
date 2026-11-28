#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_001002F0(Task *task);
/* code */
/* Registers the font loading task and resets its state; D_003C9B00 holds the task until loading ends. */
void FONT_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_001002F0, 1, 0xFF);

    D_003C9B00 = (s32)task;
    *task->state = 0;
}
