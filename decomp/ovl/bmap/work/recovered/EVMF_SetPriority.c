#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern void MSF_MsgSetPriority(s32 id, u16 priority);
/* code */
void EVMF_SetPriority(s32 priority)
{
    MSF_MsgSetPriority(D_0063EE2C, priority);
}
