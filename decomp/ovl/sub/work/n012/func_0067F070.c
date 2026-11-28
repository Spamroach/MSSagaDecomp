#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; u8 padA[0xA]; u16 unk14; u8 pad16[0x10]; u8 unk26; u8 pad27[0x31]; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern void SUBGAMEN_CmdPanelInit(void);
extern void SUBGAMEN_CharaPanelInit(void);
extern void SUBGAMEN_TimePanelInit(void);
extern void SUBGAMEN_SelectItemWinInit(void);
extern void SUBGAMEN_SelectTechWinInit(void);
extern void SUBGAMEN_SelectCharaWinInit(void);
extern void SUBGAMEN_ItemSortWinInit(void);
extern void SUBGAMEN_StatusWinInit(void);
extern void SUBGAMEN_SobiSetUpWinInit(void);
extern void SUBGAMEN_MSInfoWinInit(void);
extern void SUBGAMEN_SobiInfoWinInit(void);
extern void SUBGAMEN_TokushuInfoWinInit(void);
extern void SUBGAMEN_SelectBusoWinInit(void);
extern void SUBGAMEN_SelectArmWinInit(void);
extern void SUBGAMEN_WarningWinInit(void);
extern void SUBGAMEN_SelectTownWinInit(void);
extern void SUBGAMEN_BGInit(void);
extern void INFOW_Init(void);
extern void SUBGAMEN_BGOpen(void);
extern void INFOW_Open(s32 msgNo, s32 *args);
extern s16 func_00680E10(void);
extern void func_00682B50(SubMainWork *work);
/* code */
/* Sub-screen state 0: initialises every panel and window, opens the background and the info window and goes on to the command state. */
s32 func_0067F070(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        SUBGAMEN_CmdPanelInit();
        SUBGAMEN_CharaPanelInit();
        SUBGAMEN_TimePanelInit();
        SUBGAMEN_SelectItemWinInit();
        SUBGAMEN_SelectTechWinInit();
        SUBGAMEN_SelectCharaWinInit();
        SUBGAMEN_ItemSortWinInit();
        SUBGAMEN_StatusWinInit();
        SUBGAMEN_SobiSetUpWinInit();
        SUBGAMEN_MSInfoWinInit();
        SUBGAMEN_SobiInfoWinInit();
        SUBGAMEN_TokushuInfoWinInit();
        SUBGAMEN_SelectBusoWinInit();
        SUBGAMEN_SelectArmWinInit();
        SUBGAMEN_WarningWinInit();
        SUBGAMEN_SelectTownWinInit();
        SUBGAMEN_BGInit();
        INFOW_Init();
        work->unk2++;
    case 1:
        SUBGAMEN_BGOpen();
        INFOW_Open(-1, NULL);
        work->unk6 = 0;
        work->unk4 = func_00680E10();
        func_00682B50(work);
        work->unk0 = 2;
        work->unk8 = work->unk14;
        work->unk2 = 0;
        return 0;
    }
}
