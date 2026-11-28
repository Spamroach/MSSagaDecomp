#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_00534810(Task *task);
extern void func_005341D8(void);
extern void func_00534568(void);
/* code */
/* Starts the preload ("sakiyomi") task and clears its request tables. */
void FMAP_sakiyomi_open(void)
{
    Task *task;

    task = SYS_RgstTask(func_00534810, 0x90, 0x18);
    task->state[0] = 0;
    FMAP_glb_task_saki_info = (s32)task;
    func_005341D8();
    func_00534568();
}
