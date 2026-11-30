#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581738(u8 listId);
/* code */
/* Closes the technic selection list (list slot 2). */
void SELLIST_TechnicClose(void)
{
    func_00581738(2);
}
