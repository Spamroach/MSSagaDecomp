#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfGSysMenuWork { s16 mode; s16 step; s16 menu; u8 pad6[4]; u16 flags; u8 padC[0x24]; s32 param; u8 pad34[4]; } MnmfGSysMenuWork;
extern Task *D_0059891C;
extern void func_0056F4F8(Task *task);
/* code */
/* Starts the system menu task (once) with the menu to open and its parameter. */
void MNMF_GSysMenuMainBoot(s32 menu, s32 param)
{
    Task *task;
    MnmfGSysMenuWork *work;

    if (D_0059891C == NULL) {
        task = SYS_RgstTask(func_0056F4F8, sizeof(MnmfGSysMenuWork), 100);
        memset(task->state, 0, sizeof(MnmfGSysMenuWork));
        work = (MnmfGSysMenuWork *)task->state;
        D_0059891C = task;
        work->menu = menu;
        work->param = param;
    }
}
