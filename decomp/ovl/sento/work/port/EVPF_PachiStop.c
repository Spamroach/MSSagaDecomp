#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
extern void func_0056CA10(void);
/* code */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_0059E1CC != NULL) {
        func_0056CA10();
        SYS_DelTask(D_0059E1CC);
        D_0059E1CC = NULL;
    }
}
