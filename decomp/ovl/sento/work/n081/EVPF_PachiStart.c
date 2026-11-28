#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
extern void func_0056C820(void);
extern void func_0056CC08(Task *task);
/* code */
/* Creates the character face animation ("pachi") task if it is not running yet. */
void EVPF_PachiStart(void)
{
    Task *task;

    if (D_0059E1CC == NULL) {
        task = SYS_RgstTask(func_0056CC08, 0x6B4, 1);
        memset(task->state, 0, 0x6B4);
        D_0059E1CC = task;
        func_0056C820();
    }
}
