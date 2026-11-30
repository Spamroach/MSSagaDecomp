#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00581890(u8 id);
/* code */
/* Returns nonzero once the charge selection list (list slot 3) has finished. */
s32 SELLIST_ChargeIsEnd(void)
{
    return func_00581890(3);
}
