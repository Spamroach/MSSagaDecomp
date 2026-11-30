#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581710(u8 id);
/* code */
/* Hides the charge selection list (list slot 3). */
void SELLIST_ChargeDispOFF(void)
{
    func_00581710(3);
}
