#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern void MSF_MsgSetCamera(s32 id, s32 camera);
/* code */
void EVMF_SetCamera(s32 camera)
{
    MSF_MsgSetCamera(D_0063EE2C, camera);
}
