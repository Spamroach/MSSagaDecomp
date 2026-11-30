#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601B68[4];
/* code */
/* Returns whether selection list `id` has finished (its task is gone). */
s32 func_00581890(u8 id)
{
    return D_00601B68[id] == 0;
}
