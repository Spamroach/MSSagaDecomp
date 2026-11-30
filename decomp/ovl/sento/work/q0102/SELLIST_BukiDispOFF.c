#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581710(u8 id);
/* code */
/* Hides the weapon selection list (list slot 0). */
void SELLIST_BukiDispOFF(void)
{
    func_00581710(0);
}
