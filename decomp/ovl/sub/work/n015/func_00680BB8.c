#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern void SUBGAMEN_CharaPanelGetInfo(s32 *info);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void SUBGAMEN_CharaPanelResetChangeMode(void);
extern void SUBGAMEN_CharaPanelSuspendOFF(void);
extern void SUBGAMEN_CharaPanelSelectChara(s32 chara);
/* code */
/* Sub-screen state 7 (formation change): follows the character panel in change mode and returns to the command state on cancel. */
s32 func_00680BB8(SubMainWork *work)
{
    s32 result;

    if (work->unk2 == 0) {
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(work->unk30[0] + 0xD, 0);
        if (work->unk25 != 0) {
            work->unk1C = work->unk2C;
        }
        result = work->unk28;
        if (result == 2) {
            SUBGAMEN_CharaPanelResetChangeMode();
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = result;
            work->unk2 = 0;
        }
    }
    return 1;
}
