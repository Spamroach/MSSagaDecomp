#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00581890(u8 id);
/* code */
/* Returns nonzero once the weapon selection list (list slot 0) has finished. */
s32 SELLIST_BukiIsEnd(void)
{
    return func_00581890(0);
}
