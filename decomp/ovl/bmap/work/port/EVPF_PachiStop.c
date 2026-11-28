#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void func_0057C2E8(void);
extern Task *D_0059AD24;
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_0059AD24 != NULL) {
        func_0057C2E8();
        SYS_DelTask(D_0059AD24);
        D_0059AD24 = NULL;
    }
}
