#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C53E8;
extern void SUBGAMEN_PilotInfoWinInit(void);
extern void SUBGAMEN_MSInfoWinInit(void);
extern void SUBGAMEN_SobiInfoWinInit(void);
extern void SUBGAMEN_KaizoLvInfoWinInit(void);
extern void SUBGAMEN_PartsInfoWinInit(void);
extern void SUBGAMEN_MSWinInit(void);
extern void SUBGAMEN_MasterTechWinInit(void);
extern void SUBGAMEN_MasterChargeWinInit(void);
/* code */
/* Initialises the status screen and all the info windows it uses. */
void SUBGAMEN_StatusWinInit(void)
{
    D_006C53E8 = NULL;
    SUBGAMEN_PilotInfoWinInit();
    SUBGAMEN_MSInfoWinInit();
    SUBGAMEN_SobiInfoWinInit();
    SUBGAMEN_KaizoLvInfoWinInit();
    SUBGAMEN_PartsInfoWinInit();
    SUBGAMEN_MSWinInit();
    SUBGAMEN_MasterTechWinInit();
    SUBGAMEN_MasterChargeWinInit();
}
