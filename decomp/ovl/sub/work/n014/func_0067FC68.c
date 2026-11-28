#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
typedef struct SbmMapItem { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 unk7; u16 unk8; s16 unkA; } SbmMapItem;
extern SbmMapItem SBMV_mapitem;
extern s32 func_00680FD8(s32 itemNo, s32 *target, s32 *param);
extern s32 func_006810B0(s32 userNo, s32 techNo, s32 *target);
/* code */
/* Confirms a town-target technique/item: consumes it and hands the request (with the chosen town) to the map through SBMV_mapitem. */
void func_0067FC68(SubMainWork *work, s32 townNo)
{
    s32 target;
    s32 param;

    func_00680FD8(work->unkE, &target, &param);
    func_006810B0(work->unkA, work->unkE, NULL);
    SBMV_mapitem.unk0 = 2;
    SBMV_mapitem.unk2 = work->unkE;
    SBMV_mapitem.unk4 = townNo;
    SBMV_mapitem.unk6 = target;
    SBMV_mapitem.unk8 = param;
    SBMV_mapitem.unkA = work->unkA;
    work->unk58 = 4;
    work->unk0 = 1;
    work->unk2 = 0;
}
