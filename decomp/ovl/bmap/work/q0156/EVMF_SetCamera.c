#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern s32 MSF_MsgSetCamera(s32 msg, s32 camera);
/* code */
/* Sets the camera used by the event message window; returns the previous one. */
s32 EVMF_SetCamera(s32 camera)
{
    return MSF_MsgSetCamera(D_0063EE2C, camera);
}
