#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern Task *D_00589ED4;
extern void func_00570300(void);
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_00589ED4 != NULL) {
        func_00570300();
        SYS_DelTask(D_00589ED4);
        D_00589ED4 = NULL;
    }
}
