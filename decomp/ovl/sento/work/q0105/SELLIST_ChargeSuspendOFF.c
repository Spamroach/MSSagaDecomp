#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581698(u8 id);
/* code */
/* Resumes the charge selection list (list slot 3). */
void SELLIST_ChargeSuspendOFF(void)
{
    func_00581698(3);
}
