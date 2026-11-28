#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_006362EC;
/* code */
/* Returns nonzero while the config window is open. */
s32 EvList_GetPressButton(void)
{
    return D_006362EC;
}
