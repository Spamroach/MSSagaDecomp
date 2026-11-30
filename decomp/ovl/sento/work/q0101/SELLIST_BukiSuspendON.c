#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581670(u8 kind);
/* code */
/* Suspends the weapon selection list (list slot 0). */
void SELLIST_BukiSuspendON(void)
{
    func_00581670(0);
}
