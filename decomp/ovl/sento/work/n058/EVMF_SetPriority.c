#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005E1C94;
extern void MSF_MsgSetPriority(s32 id, u16 priority);
/* code */
/* Sets the draw priority of the event message window. */
void EVMF_SetPriority(s32 priority)
{
    MSF_MsgSetPriority(D_005E1C94, priority);
}
