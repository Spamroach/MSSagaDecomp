#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_005816D0(u8 listNo);
/* code */
/* Shows the battle item selection list (list 1). */
void SELLIST_ItemDispON(void)
{
    func_005816D0(1);
}
