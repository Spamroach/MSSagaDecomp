#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581938(u8 id, s32 *info);
/* code */
/* Copies the technique selection list's (list slot 2) result into info. */
void SELLIST_TechnicGetInfo(s32 *info)
{
    func_00581938(2, info);
}
