#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Returns nonzero once the font loading task has finished. */
s32 FONT_IsEndLoad(void)
{
    return D_003C9B00 == 0;
}
