#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581670(u8 kind);
/* code */
/* Suspends the charge selection list (list slot 3). */
void SELLIST_ChargeSuspendON(void)
{
    func_00581670(3);
}
