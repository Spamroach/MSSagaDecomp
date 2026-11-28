#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_005902FC;
extern void func_00561E28(void);
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_005902FC != NULL) {
        func_00561E28();
        SYS_DelTask(D_005902FC);
        D_005902FC = NULL;
    }
}
