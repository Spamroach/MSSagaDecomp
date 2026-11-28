#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern void INFOW_ChangeMessage(s32 msgNo, s32 *args);
extern void SUBGAMEN_SelectItemWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectCharaWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectTownWinGetInfo(s32 *info);
extern void SUBGAMEN_ItemSortWinGetInfo(s32 *info);
extern void SUBGAMEN_SelectItemWinClose(void);
extern void SUBGAMEN_SelectItemWinSuspendON(void);
extern void SUBGAMEN_SelectItemWinSuspendOFF(void);
extern void SUBGAMEN_SelectItemWinDispOff(void);
extern void SUBGAMEN_SelectItemWinDispOn(void);
extern void SUBGAMEN_SelectItemWinRefreshForSort(void);
extern void SUBGAMEN_ItemSortWinOpen(void);
extern void SUBGAMEN_ItemSortWinSuspendOFF(void);
extern void SUBGAMEN_ItemSortWinClose(void);
extern void SUBGAMEN_SelectCharaWinSuspendOFF(void);
extern void SUBGAMEN_SelectCharaWinClose(void);
extern void SUBGAMEN_SelectTownWinClose(void);
extern s32 func_0067F6C8(s32 itemNo);
extern void func_0067F750(SubMainWork *work, s32 itemNo);
extern void func_0067F838(SubMainWork *work, s32 *chara);
extern void func_0067F858(SubMainWork *work, s32 town);
/* code */
/* Sub-screen state 3 (item command): runs the item list and its target (character / town) and sort windows; returns 0 when the item list is cancelled. */
s32 func_0067F4B0(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        SUBGAMEN_SelectItemWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(func_0067F6C8(work->unk2C), NULL);
        if (work->unk28 == 1) {
            work->unk24 = work->unk30[0] ^ 1;
            func_0067F750(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectItemWinClose();
            work->unk0 = 2;
            work->unk2 = 0;
            return 0;
        } else if (work->unk28 == 3) {
            SUBGAMEN_SelectItemWinSuspendON();
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOff();
            SUBGAMEN_ItemSortWinOpen();
            work->unk2 = 3;
        }
        break;
    case 1:
        SUBGAMEN_SelectItemWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(func_0067F6C8(work->unk2C), NULL);
        SUBGAMEN_SelectCharaWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067F838(work, &work->unk2C);
            SUBGAMEN_SelectCharaWinSuspendOFF();
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectCharaWinClose();
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOn();
            work->unk2 = 0;
        }
        break;
    case 2:
        SUBGAMEN_SelectTownWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067F858(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectTownWinClose();
            SUBGAMEN_SelectItemWinSuspendOFF();
            work->unk2 = 0;
        }
        break;
    case 3:
        SUBGAMEN_ItemSortWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(0x58, &work->unk2C);
        if (work->unk28 == 1) {
            SUBGAMEN_SelectItemWinRefreshForSort();
            SUBGAMEN_ItemSortWinSuspendOFF();
        } else if (work->unk28 == 2) {
            SUBGAMEN_ItemSortWinClose();
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOn();
            work->unk2 = 0;
        }
        break;
    }
    return 1;
}
