#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E1C94;
extern void MSF_MsgSetCamera(s32 id, s32 camera);
/* code */
/* Sets the camera used by the event message window. */
void EVMF_SetCamera(s32 camera)
{
    MSF_MsgSetCamera(D_005E1C94, camera);
}
