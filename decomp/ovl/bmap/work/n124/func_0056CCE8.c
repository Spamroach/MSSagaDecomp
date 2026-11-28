#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfMapMenuWork { union { s32 active; struct { s16 mode; s16 step; }; }; s16 map; s16 menu; s16 unk8; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[8]; s16 unk1C; s16 unk1E; s32 unk20; s32 unk24; s32 unk28; u8 pad2C[0x14]; u16 unk40; u16 unk42; s32 unk44; s32 unk48; u8 pad4C[2]; s16 unk4E; s16 unk50; u8 pad52[2]; s16 unk54; s16 unk56; u16 unk58; u8 pad5A[2]; } MnmfMapMenuWork;
extern s32 PilotList_GetCharNo(void);
extern s32 PilotList_Suspend(s32 suspend);
extern s32 PilotList_IsSelect(void);
/* code */
/* Pilot list step: triangle (3) or ok (1, with character number and whether it can be chosen) or cancel; returns 1 once decided. */
s32 func_0056CCE8(MnmfMapMenuWork *work)
{
    s32 stat;
    s32 button;

    if (sys_padTrig[0] & 0x10) {
        work->unk20 = 3;
        work->unk24 = PilotList_GetCharNo();
        PilotList_Suspend(1);
        SNDDRV_StartSound(0xFD);
        return 1;
    }
    stat = PilotList_GetSata();
    if (stat != 2) {
        return 0;
    }
    button = PilotList_GetPressButton();
    if (button == 1) {
        work->unk20 = button;
        work->unk24 = PilotList_GetCharNo();
        if (PilotList_IsSelect()) {
            work->unk28 = 0;
        } else {
            work->unk28 = -1;
        }
    } else if (button == 0) {
        work->unk20 = stat;
    } else {
        work->unk20 = -1;
    }
    return 1;
}
