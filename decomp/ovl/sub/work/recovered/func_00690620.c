#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern WinNormalParam D_006C42A0;
extern u8 D_006C41E0[];
extern u8 D_006C4228[];
/* code */
void func_00690620(void)
{
    MasterTechWinWork *work;

    work = (MasterTechWinWork *)D_006C42E0->state;
    D_006C42A0.unk0 = work->camera;
    D_006C42A0.unk4 = 0x52A;
    D_006C42A0.unk8 = 5;
    D_006C42A0.unkC = 0x38;
    D_006C42A0.unk10 = 0x1F0;
    D_006C42A0.unk14 = 0x178;
    D_006C42A0.unk1C = 0xFF;
    D_006C42A0.unk18 = 0xFF;
    D_006C42A0.unk20 = 0x94;
    D_006C42A0.unk24 = 0;
    D_006C42A0.unk28 = 0;
    D_006C42A0.unk2C = 0;
    D_006C42A0.unk30 = 0;
    D_006C42A0.unk34 = 0;
    D_006C42A0.unk38 = D_006C41E0;
    D_006C42A0.unk3C = D_006C4228;
    WIN_TitleDrawInit(&D_006C42A0);
}
