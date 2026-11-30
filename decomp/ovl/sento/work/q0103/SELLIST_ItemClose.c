#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581738(u8 listNo);
/* code */
/* Closes the battle item selection list (list 1). */
void SELLIST_ItemClose(void)
{
    func_00581738(1);
}
