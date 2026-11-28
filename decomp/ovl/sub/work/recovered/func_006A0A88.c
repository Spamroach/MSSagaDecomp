#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern u8 D_006AA070[];
extern void WIN_DrawInit(WinDrawInitParam *param);
extern u8 D_006C6678[];
extern Task *D_006C66D8;
extern u8 D_006C6630[];
extern WinNormalParam D_006C6698;
extern void WIN_NormalDrawInit(WinNormalParam *param);
extern u8 D_006AA090[];

/* code */
void func_006A0A88(void)
{
    WinDrawInitParam init;
    TokushuInfoWinWork *work;

    work = (TokushuInfoWinWork *)D_006C66D8->state;
    D_006C6698.unk0 = work->unkC;
    D_006C6698.unk4 = 0x47F;
    D_006C6698.unk8 = 0x101;
    D_006C6698.unkC = 0x15D;
    D_006C6698.unk10 = 0xF7;
    D_006C6698.unk14 = 0x4B;
    D_006C6698.unk1C = 0xFF;
    D_006C6698.unk18 = 0xFF;
    D_006C6698.unk20 = 0x94;
    D_006C6698.unk24 = 0;
    D_006C6698.unk28 = 0;
    D_006C6698.unk2C = 6;
    D_006C6698.unk30 = 6;
    D_006C6698.unk34 = 0;
    D_006C6698.unk38 = D_006C6630;
    D_006C6698.unk3C = D_006C6678;
    WIN_NormalDrawInit(&D_006C6698);
    init.unk0 = work->unkC;
    init.unk4 = 0x484;
    init.unk8 = 0xF7;
    init.unkC = 0x4B;
    init.unk10 = 1;
    init.unk14 = D_006AA090;
    init.unk18 = 0;
    init.unk1C = 0;
    init.unk20 = (s32)D_006AA070;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
