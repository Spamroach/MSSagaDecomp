#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_0052ED80;
extern void func_0051D968(void);
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_KakuninWinReset(void)
{
    if (D_0052ED80 != NULL) {
        func_0051D968();
        SYS_DelTask(D_0052ED80);
        D_0052ED80 = NULL;
    }
}
