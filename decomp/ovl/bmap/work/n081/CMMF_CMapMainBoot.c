#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00594DB8;
/* code */
/* Registers the sub-screen main task with a cleared work area and remembers the boot mode. */
void CMMF_CMapMainBoot(s32 mode)
{
    Task *task;

    task = SYS_RgstTask(func_00550C78, 0x94, 0x64);
    memset(task->state, 0, 0x94);
    CMMV_taskcmain = task;
    D_00594DB8 = mode;
}
