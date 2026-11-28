#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void MSF_MsgDestroy(s32 msg);
/* code */
void MNMF_MapMenuMsgExit(void)
{
    MSF_MsgDestroy(1);
}
