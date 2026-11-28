#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern f32 EVMA_msg_speed[];
extern void MSF_MsgSetSpeed(s32 id, f32 speed);
/* code */
/* Sets the map menu's message speed from the message-speed option of the save data. */
void MNMF_MapMenuMsgSpeed(void)
{
    MSF_MsgSetSpeed(1, EVMA_msg_speed[*(u8 *)0x01FFF573]);
}
