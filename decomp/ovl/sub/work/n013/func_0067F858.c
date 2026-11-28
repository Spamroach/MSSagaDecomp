#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
typedef struct SbmMapItem { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 unk7; u16 unk8; s16 unkA; } SbmMapItem;
extern SbmMapItem SBMV_mapitem;
extern s32 func_00680E48(s32 itemNo, s32 *kind, s32 *msgNo);
extern s32 func_00680F20(s32 itemNo, s32 *target);
/* code */
/* A town was chosen for the pending item: for a town-target item, uses it, files the request for the map and leaves the sub-screen. */
void func_0067F858(SubMainWork *work, s32 town)
{
    s32 kind;
    s32 msgNo;
    s32 target;

    target = func_00680E48(work->unkC, &kind, &msgNo);
    if (target == 1) {
        func_00680F20(work->unkC, NULL);
        SBMV_mapitem.unk0 = 1;
        SBMV_mapitem.unk2 = work->unkC;
        SBMV_mapitem.unk4 = town;
        SBMV_mapitem.unk6 = kind;
        SBMV_mapitem.unk8 = msgNo;
        SBMV_mapitem.unkA = -1;
        work->unk58 = 2;
        work->unk0 = 1;
        work->unk2 = 0;
    }
}
