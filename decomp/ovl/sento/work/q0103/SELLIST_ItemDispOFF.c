#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581710(u8 listNo);
/* code */
/* Hides the battle item selection list (list 1). */
void SELLIST_ItemDispOFF(void)
{
    func_00581710(1);
}
