#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005ED034;
/* code */
/* Returns nonzero while the config window is open. */
s32 SEC_JikkoIsEndOpeningCamera(void)
{
    return D_005ED034;
}
