#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
typedef struct SbmMapItem { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 unk7; u16 unk8; s16 unkA; } SbmMapItem;
extern SbmMapItem SBMV_mapitem;
extern s32 func_00680E48(s32 itemNo, s32 *kind, s32 *msgNo);
extern s32 func_00680F20(s32 itemNo, s32 *target);
extern void SUBGAMEN_SelectCharaWinOpen(s8 mode, u8 charaNo, u16 itemNo);
extern void SUBGAMEN_SelectItemWinSuspendOFF(void);
extern void SUBGAMEN_SelectItemWinSuspendON(void);
extern void SUBGAMEN_SelectItemWinDispOff(void);
extern void SUBGAMEN_SelectTownWinOpen(void);
/* code */
/* An item was chosen in the item list: map items are used at once (request to the map and leave), other items open the character or town target window. */
void func_0067F750(SubMainWork *work, s32 itemNo)
{
    s32 kind;
    s32 msgNo;
    s32 target;

    target = func_00680E48(itemNo, &kind, &msgNo);
    if (target == 2) {
        func_00680F20(itemNo, NULL);
        SBMV_mapitem.unk0 = 1;
        SBMV_mapitem.unk2 = itemNo;
        SBMV_mapitem.unk4 = 0xFFFF;
        SBMV_mapitem.unk6 = kind;
        SBMV_mapitem.unk8 = msgNo;
        SBMV_mapitem.unkA = -1;
        work->unk58 = 1;
        work->unk0 = 1;
        work->unk2 = 0;
    } else {
        if (target == 0) {
            SUBGAMEN_SelectCharaWinOpen(0, work->unkA, itemNo);
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOff();
            work->unk2 = 1;
        } else {
            SUBGAMEN_SelectTownWinOpen();
            work->unk2 = 2;
        }
        SUBGAMEN_SelectItemWinSuspendON();
        work->unkC = itemNo;
    }
}
