#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063EE2C;
extern u16 D_00597818[];
extern s32 MSF_MsgSetRegionFlag(s32 msg, u16 flag);
/* code */
void EVMF_SetWndPos(s32 pos)
{
    MSF_MsgSetRegionFlag(D_0063EE2C, D_00597818[pos]);
}
