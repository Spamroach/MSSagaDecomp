#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct StatusWinWork { u8 state; u8 member; u8 page; u8 paramDisp; s32 result; } StatusWinWork;
extern Task *D_006C53E8;
extern void SUBGAMEN_PilotInfoWinReset(void);
extern void SUBGAMEN_MSInfoWinReset(void);
extern void SUBGAMEN_SobiInfoWinReset(void);
extern void SUBGAMEN_KaizoLvInfoWinReset(void);
extern void SUBGAMEN_MasterTechWinReset(void);
extern void SUBGAMEN_MasterChargeWinReset(void);
/* code */
/* Kills the status window task and all of its sub-windows at once. */
void SUBGAMEN_StatusWinReset(void)
{
    if (D_006C53E8 != NULL) {
        SUBGAMEN_PilotInfoWinReset();
        SUBGAMEN_MSInfoWinReset();
        SUBGAMEN_SobiInfoWinReset();
        SUBGAMEN_KaizoLvInfoWinReset();
        SUBGAMEN_MasterTechWinReset();
        SUBGAMEN_MasterChargeWinReset();
        SYS_DelTask(D_006C53E8);
        D_006C53E8 = NULL;
    }
}
