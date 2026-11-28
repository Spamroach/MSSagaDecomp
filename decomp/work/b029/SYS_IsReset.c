#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_00442CD9;
/* code */
/* Returns the soft-reset request flag. */
u8 SYS_IsReset(void)
{
    return D_00442CD9;
}
