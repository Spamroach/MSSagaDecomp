#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581710(u8 listId);
/* code */
/* Hides the technic selection list (list slot 2). */
void SELLIST_TechnicDispOFF(void)
{
    func_00581710(2);
}
