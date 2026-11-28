#include "common.h"
#include "game_decls.h"
/* decls */
extern u8 D_00442CD8;
/* code */
/* Sets the flag that permits (kyoka) a soft reset. */
void SYS_SetValResetKyokaFlag(u8 allow)
{
    D_00442CD8 = allow;
}
