#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_005816D0(u8 listId);
/* code */
/* Shows the technic selection list (list slot 2). */
void SELLIST_TechnicDispON(void)
{
    func_005816D0(2);
}
