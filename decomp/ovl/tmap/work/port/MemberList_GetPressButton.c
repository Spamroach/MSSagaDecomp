#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern s32 D_00651BDC;
/* code */
/* Returns nonzero while the config window is open. */
s32 MemberList_GetPressButton(void)
{
    return D_00651BDC;
}
