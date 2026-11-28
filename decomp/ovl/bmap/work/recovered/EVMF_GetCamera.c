#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern s32 MSF_MsgGetCamera(s32 id);
/* code */
s32 EVMF_GetCamera(void)
{
    return MSF_MsgGetCamera(D_0063EE2C);
}
