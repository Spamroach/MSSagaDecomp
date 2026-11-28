#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern s16 D_006A6600[];
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void SUBGAMEN_CharaPanelGetInfo(s32 *info);
extern void SUBGAMEN_CharaPanelSuspendOFF(void);
extern void SUBGAMEN_CharaPanelSelectChara(s32 chara);
extern void SUBGAMEN_SelectTechWinOpen(u8 chara);
extern void SUBGAMEN_SelectTechWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectTechWinClose(void);
extern void SUBGAMEN_SelectTechWinChangeChara(u8 chara);
extern void SUBGAMEN_SelectTechWinSuspendOFF(void);
extern void SUBGAMEN_SelectCharaWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectCharaWinSuspendOFF(void);
extern void SUBGAMEN_SelectCharaWinClose(void);
extern void SUBGAMEN_SelectTownWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectTownWinClose(void);
extern void func_00680D00(SubMainWork *work);
extern void func_00680D30(SubMainWork *work);
extern void func_00680D78(SubMainWork *work);
extern void func_0067FB60(SubMainWork *work, s32 itemNo);
extern void func_0067FC40(SubMainWork *work, s32 target);
extern void func_0067FC68(SubMainWork *work, s32 townNo);
/* code */
/* Sub-screen state 4 (technique command): picks a character on the character panel, then runs the technique list and its target (character / town) windows. */
s32 func_0067F8F8(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[(s16)work->unk8], NULL);
        if (work->unk25 != 0) {
            work->unk16 = work->unk2C;
        }
        if (work->unk28 == 1) {
            work->unkA = work->unk2C;
            func_00680D30(work);
            SUBGAMEN_SelectTechWinOpen(work->unkA);
            work->unk2 = 1;
        } else if (work->unk28 == 2) {
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = 2;
            work->unk2 = 0;
        }
        break;
    case 1:
        SUBGAMEN_SelectTechWinGetInfo(&work->unk28);
        INFOW_ChangeMessage((work->unk2C == 0xFFFF) ? -1 : work->unk2C + 0x2E5, NULL);
        if (work->unk28 == 1) {
            work->unk24 = (work->unk30[0] + 2) ^ 1;
            func_0067FB60(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectTechWinClose();
            func_00680D00(work);
            func_00680D78(work);
            work->unk2 = 0;
        } else if (work->unk28 == 5 || work->unk28 == 6) {
            if (work->unk28 == 5) {
                work->unkA += work->unk4 - 1;
            } else {
                work->unkA++;
            }
            work->unkA %= work->unk4;
            SUBGAMEN_SelectTechWinChangeChara(work->unkA);
            SUBGAMEN_SelectTechWinSuspendOFF();
        }
        break;
    case 2:
        SUBGAMEN_SelectCharaWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067FC40(work, (s32)&work->unk2C);
            SUBGAMEN_SelectCharaWinSuspendOFF();
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectCharaWinClose();
            SUBGAMEN_SelectTechWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    case 3:
        SUBGAMEN_SelectTownWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067FC68(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectTownWinClose();
            SUBGAMEN_SelectTechWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    }
    return 1;
}
