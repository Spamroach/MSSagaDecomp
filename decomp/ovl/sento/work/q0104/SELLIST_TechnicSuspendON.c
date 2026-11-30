#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581670(u8 listId);
/* code */
/* Suspends the technic selection list (list slot 2). */
void SELLIST_TechnicSuspendON(void)
{
    func_00581670(2);
}
