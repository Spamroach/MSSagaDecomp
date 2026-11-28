#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_00693988(void);
extern Task *D_006C44A0;
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_PartsInfoWinReset(void)
{
    if (D_006C44A0 != NULL) {
        func_00693988();
        SYS_DelTask(D_006C44A0);
        D_006C44A0 = NULL;
    }
}
