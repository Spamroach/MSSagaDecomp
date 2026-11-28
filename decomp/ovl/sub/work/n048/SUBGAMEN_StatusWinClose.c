#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct StatusWinWork { u8 state; u8 member; u8 page; u8 paramDisp; s32 result; } StatusWinWork;
extern Task *D_006C53E8;
extern void SUBGAMEN_PilotInfoWinClose(void);
extern void SUBGAMEN_MSInfoWinClose(void);
extern void SUBGAMEN_SobiInfoWinClose(void);
extern void SUBGAMEN_KaizoLvInfoWinClose(void);
extern void SUBGAMEN_MSWinClose(void);
extern void SUBGAMEN_PartsInfoWinClose(void);
extern void SUBGAMEN_MasterTechWinClose(void);
extern void SUBGAMEN_MasterChargeWinClose(void);
/* code */
/* Starts closing the status window and the sub-windows of its current page. */
void SUBGAMEN_StatusWinClose(void)
{
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    work->state = 4;
    switch (work->page) {
    case 0:
        SUBGAMEN_PilotInfoWinClose();
        SUBGAMEN_MSInfoWinClose();
        SUBGAMEN_SobiInfoWinClose();
        SUBGAMEN_KaizoLvInfoWinClose();
        break;
    case 1:
        SUBGAMEN_MSWinClose();
        SUBGAMEN_MSInfoWinClose();
        SUBGAMEN_PartsInfoWinClose();
        break;
    case 2:
        SUBGAMEN_MasterTechWinClose();
        break;
    case 3:
        SUBGAMEN_MasterChargeWinClose();
        break;
    }
}
