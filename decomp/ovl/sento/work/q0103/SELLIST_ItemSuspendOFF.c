#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581698(u8 listNo);
/* code */
/* Resumes the suspended battle item selection list (list 1). */
void SELLIST_ItemSuspendOFF(void)
{
    func_00581698(1);
}
