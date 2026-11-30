#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581738(u8 id);
/* code */
/* Closes the charge selection list (list slot 3). */
void SELLIST_ChargeClose(void)
{
    func_00581738(3);
}
