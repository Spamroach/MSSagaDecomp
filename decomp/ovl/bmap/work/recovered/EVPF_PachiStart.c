#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059AD24;
extern void func_0057C0F8(void);
extern void func_0057C4E0(Task *task);
/* code */
void EVPF_PachiStart(void)
{
    Task *task;

    if (D_0059AD24 == NULL) {
        task = SYS_RgstTask(func_0057C4E0, 0x6B4, 1);
        memset(task->state, 0, 0x6B4);
        D_0059AD24 = task;
        func_0057C0F8();
    }
}
