#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void func_006A0298(void);
extern Task *D_006C65E4;
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_SelectTechWinReset(void)
{
    if (D_006C65E4 != NULL) {
        func_006A0298();
        SYS_DelTask(D_006C65E4);
        D_006C65E4 = NULL;
    }
}
