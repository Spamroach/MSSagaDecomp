#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581738(u8 id);
/* code */
/* Closes the weapon selection list (list slot 0). */
void SELLIST_BukiClose(void)
{
    func_00581738(0);
}
