#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_0068FE88(void);
extern Task *D_006A7EE8;
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_KakuninWinReset(void)
{
    if (D_006A7EE8 != NULL) {
        func_0068FE88();
        SYS_DelTask(D_006A7EE8);
        D_006A7EE8 = NULL;
    }
}
