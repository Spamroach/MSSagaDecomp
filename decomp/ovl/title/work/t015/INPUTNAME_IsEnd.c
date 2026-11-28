#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00543F40;
/* code */
/* Returns 1 when the name input task is gone. */
s32 INPUTNAME_IsEnd(void)
{
    return D_00543F40 == NULL;
}
