#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581670(u8 listNo);
/* code */
/* Suspends the battle item selection list (list 1). */
void SELLIST_ItemSuspendON(void)
{
    func_00581670(1);
}
