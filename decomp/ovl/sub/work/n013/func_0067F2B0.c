#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern s16 D_006A6600[];
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void SUBGAMEN_CharaPanelSelectChara(s32 chara);
extern void SUBGAMEN_CmdPanelSuspendOFF(void);
extern void SUBGAMEN_CmdPanelGetInfo(s32 *info);
extern void func_00680D00(SubMainWork *work);
extern void func_0067F3B8(SubMainWork *work, s32 cmd);
/* code */
/* Sub-screen state 2 (command panel): re-activates the command panel, shows the help text of the highlighted command and starts the chosen command or leaves on cancel. */
s32 func_0067F2B0(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        if (work->unk6 == 0) {
            func_00680D00(work);
        } else if (work->unk6 == 2) {
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            SUBGAMEN_CmdPanelSuspendOFF();
        }
        work->unk6 = 1;
        work->unk2++;
        break;
    case 1:
        SUBGAMEN_CmdPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[work->unk2C], NULL);
        if (work->unk25 != 0) {
            work->unk14 = work->unk2C;
        }
        if (work->unk28 == 1) {
            func_0067F3B8(work, work->unk2C);
        } else if (work->unk28 == 2) {
            work->unk0 = 1;
            work->unk58 = 0;
            work->unk2 = 0;
        }
        break;
    }
    return 1;
}
