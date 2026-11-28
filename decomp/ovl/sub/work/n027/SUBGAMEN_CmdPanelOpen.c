#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct CmdPanelWork { u8 state; u8 unk1; u8 unk2; s8 selCmd; s8 cmdChk[7]; u8 padB; s16 unkC[7]; u8 pad1A[2]; s32 unk1C; s32 result; s32 camera; } CmdPanelWork;
extern Task *D_006C3ABC;
extern u8 D_006C3AC0;
extern u8 D_006C3AC1;
extern void func_0068CB08(Task *task);
extern s32 Naibu_GetItemKosu(u16 item);
extern s32 SubWinNaibu_ItemCmdChk(void);
extern s32 SubWinNaibu_TechCmdChk(void);
extern s32 SubWinNaibu_SobiCmdChk(void);
extern s32 SubWinNaibu_ChangeCmdChk(void);
/* code */
/* Starts the command panel task (or reopens the existing one) with the given command selected and works out which commands are usable. */
void SUBGAMEN_CmdPanelOpen(s32 selCmd)
{
    CmdPanelWork *work;
    s32 i;
    s32 extraChk;

    if (D_006C3ABC != NULL) {
        work = (CmdPanelWork *)D_006C3ABC->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    D_006C3ABC = SYS_RgstTask(func_0068CB08, sizeof(CmdPanelWork), 0);
    if (D_006C3ABC == NULL) {
        PS2_SysError2("SUBGAMEN_CMDPANLEOPEN::RGST TASK FAILED\n");
    }
    work = (CmdPanelWork *)D_006C3ABC->state;
    work->state = 0;
    work->unk1C = 0;
    work->unk2 = 0;
    work->unk1 = 4;
    work->result = -1;
    if (Naibu_GetItemKosu(0x3A6) > 0) {
        D_006C3AC1 = 7;
        extraChk = 0;
    } else {
        extraChk = -1;
    }
    work->cmdChk[0] = SubWinNaibu_ItemCmdChk();
    work->cmdChk[1] = SubWinNaibu_TechCmdChk();
    work->cmdChk[2] = SubWinNaibu_SobiCmdChk();
    work->cmdChk[3] = 0;
    work->cmdChk[4] = SubWinNaibu_ChangeCmdChk();
    work->cmdChk[6] = extraChk;
    work->selCmd = selCmd;
    work->camera = 3;
    work->cmdChk[5] = 0;
    if (D_006C3AC0 == 0) {
        for (i = 0; i < D_006C3AC1; i++) {
            work->unkC[i] = D_006C3AC1 - i;
        }
    } else {
        for (i = 0; i < D_006C3AC1; i++) {
            work->unkC[i] = 7;
        }
    }
    D_006C3AC0 = 1;
}
