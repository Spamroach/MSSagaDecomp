#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_00581890(u8 id);
/* code */
/* Returns nonzero once the technique selection list (list slot 2) has finished. */
s32 SELLIST_TechnicIsEnd(void)
{
    return func_00581890(2);
}
