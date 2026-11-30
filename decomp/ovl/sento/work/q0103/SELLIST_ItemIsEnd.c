#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00581890(u8 listNo);
/* code */
/* Returns nonzero once the battle item selection list (list 1) is closed. */
s32 SELLIST_ItemIsEnd(void)
{
    return func_00581890(1);
}
