#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

extern u8 D_006C6760[];
extern u8 D_006C67E0[];

/* code */
void func_006A3A08(void)
{
    WinDrawInitParam init;
    ZukanListWinWork *work;

    work = (ZukanListWinWork *)D_006C6C30->state;
    D_006C6C38.unk0 = work->camera;
    D_006C6C38.unk4 = 0x41B;
    D_006C6C38.unk8 = 8;
    D_006C6C38.unkC = 0x38;
    D_006C6C38.unk10 = 0x1F0;
    D_006C6C38.unk14 = 0x178 - (0xD - work->pad.unk0) * 0x18;
    D_006C6C38.unk1C = 0xFF;
    D_006C6C38.unk18 = 0xFF;
    D_006C6C38.unk20 = 0x94;
    D_006C6C38.unk24 = 0x27;
    D_006C6C38.unk28 = 0x142;
    D_006C6C38.unk2C = work->pad.unk0;
    D_006C6C38.unk30 = work->pad.unk2;
    D_006C6C38.unk34 = 0;
    D_006C6C38.unk38 = D_006C6760;
    D_006C6C38.unk3C = D_006C67E0;
    WIN_TitleScrollDrawInit(&D_006C6C38);
    init.unk0 = work->camera;
    init.unk4 = 0x426;
    init.unk8 = 0x1F0;
    init.unkC = 0x178;
    init.unk10 = 0x1B;
    init.unk14 = D_006AD688;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006AD848;
    init.unk24 = (s32)D_006AD6A8;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
