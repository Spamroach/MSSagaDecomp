#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581698(u8 id);
/* code */
/* Resumes the weapon selection list (list slot 0). */
void SELLIST_BukiSuspendOFF(void)
{
    func_00581698(0);
}
