#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MasterChargeWinWork { u8 state; u8 chara; s8 fade; u8 pad3; s32 closing; s32 camera; } MasterChargeWinWork;
extern Task *D_006C41D8;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void WIN_TitleDrawInit(WinNormalParam *param);
extern WinNormalParam D_006C4198;
extern u8 D_006C40D8[];
extern u8 D_006C4120[];
/* code */
/* Sets up the master charge window's titled frame. */
void func_00690020(void)
{
    MasterChargeWinWork *work;

    work = (MasterChargeWinWork *)D_006C41D8->state;
    D_006C4198.unk0 = work->camera;
    D_006C4198.unk4 = 0x532;
    D_006C4198.unk8 = 5;
    D_006C4198.unkC = 0x38;
    D_006C4198.unk10 = 0x1F0;
    D_006C4198.unk14 = 0x178;
    D_006C4198.unk1C = 0xFF;
    D_006C4198.unk18 = 0xFF;
    D_006C4198.unk20 = 0x94;
    D_006C4198.unk24 = 0;
    D_006C4198.unk28 = 0;
    D_006C4198.unk2C = 0;
    D_006C4198.unk30 = 0;
    D_006C4198.unk34 = 0;
    D_006C4198.unk38 = D_006C40D8;
    D_006C4198.unk3C = D_006C4120;
    WIN_TitleDrawInit(&D_006C4198);
}
