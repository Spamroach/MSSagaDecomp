#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581698(u8 listId);
/* code */
/* Resumes the technic selection list (list slot 2). */
void SELLIST_TechnicSuspendOFF(void)
{
    func_00581698(2);
}
