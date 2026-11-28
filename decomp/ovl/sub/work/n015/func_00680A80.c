#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern void SUBGAMEN_CharaPanelGetInfo(s32 *info);
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern s16 D_006A6600[];
extern void func_00680D30(SubMainWork *work);
extern void SUBGAMEN_StatusWinOpen(s32 chara);
extern void SUBGAMEN_CharaPanelSuspendOFF(void);
extern void SUBGAMEN_CharaPanelSelectChara(s32 chara);
extern void SUBGAMEN_StatusWinGetInfo(s32 *info);
extern void SUBGAMEN_StatusWinClose(void);
extern void func_00680D00(SubMainWork *work);
extern void func_00680D78(SubMainWork *work);
/* code */
/* Sub-screen state 6 (status): picks a character on the character panel, then shows the status window until it is closed. */
s32 func_00680A80(SubMainWork *work)
{
    s32 result;
    s32 cursor;

    switch (work->unk2) {
    case 0:
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[(s16)work->unk8], 0);
        if (work->unk25 != 0) {
            work->unk1A = work->unk2C;
        }
        result = work->unk28;
        if (result == 1) {
            work->unkA = work->unk2C;
            work->unk20 = 4;
            work->unk22 = 0;
            func_00680D30(work);
            SUBGAMEN_StatusWinOpen((u8)work->unkA);
            work->unk2 = result;
        } else if (result == 2) {
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = result;
            work->unk2 = 0;
        }
        break;
    case 1:
        SUBGAMEN_StatusWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(work->unk2C + 8, 0);
        cursor = work->unk2C;
        work->unkA = work->unk30[0];
        if (cursor == 1) {
            work->unk26 = cursor;
        }
        if (work->unk28 == 2) {
            SUBGAMEN_StatusWinClose();
            func_00680D00(work);
            func_00680D78(work);
            work->unk2 = 0;
        }
        break;
    }
    return 1;
}
