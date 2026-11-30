#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_00581938(u8 id, s32 *info);
/* code */
/* Copies the charge selection list's (list slot 3) result into info. */
void SELLIST_ChargeGetInfo(s32 *info)
{
    func_00581938(3, info);
}
