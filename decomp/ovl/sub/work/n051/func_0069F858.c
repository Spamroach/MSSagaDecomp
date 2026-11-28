#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct WinPadWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 cursor; } WinPadWork;
typedef struct SelectTechWinWork { u8 state; s8 fade; u8 unk2; u8 unk3; u8 chara; u8 unk5; u8 unk6; u8 charaNum; WinPadWork pad; s32 result; s32 techNum; s32 camera; } SelectTechWinWork;
extern Task *D_006C65E4;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_TitleScrollDrawInit(WinNormalParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern void SUBGAMEN_CharaPanelDrawInit(s32 unused, u16 prim, u8 type, u8 no);
extern WinNormalParam D_006C65E8;
extern u8 D_006C6498[];
extern u8 D_006C6518[];
extern u8 D_006A9DE8[];
extern u8 D_006A9E08[];
extern u8 D_006A9E20[];
extern u8 D_006A9E60[];
extern u8 D_006A9E80[];
extern u8 D_006A9E88[];
/* code */
/* Sets up the technique select window's scrolling list panel, the character panel, the screen frame and the list frame. */
void func_0069F858(void)
{
    WinDrawInitParam init;
    SelectTechWinWork *work;

    work = (SelectTechWinWork *)D_006C65E4->state;
    D_006C65E8.unk0 = work->camera;
    D_006C65E8.unk4 = 0x441;
    D_006C65E8.unk8 = 8;
    D_006C65E8.unkC = 0x7B;
    D_006C65E8.unk10 = 0x1F0;
    D_006C65E8.unk14 = 0x130 - (10 - work->pad.unk0) * 0x18;
    D_006C65E8.unk1C = 0xFF;
    D_006C65E8.unk18 = 0xFF;
    D_006C65E8.unk20 = 0x94;
    D_006C65E8.unk24 = 0x27;
    D_006C65E8.unk28 = 0xF0;
    D_006C65E8.unk2C = work->pad.unk0;
    D_006C65E8.unk30 = work->pad.unk2;
    D_006C65E8.unk34 = 0;
    D_006C65E8.unk38 = D_006C6498;
    D_006C65E8.unk3C = D_006C6518;
    WIN_TitleScrollDrawInit(&D_006C65E8);
    SUBGAMEN_CharaPanelDrawInit(work->camera, 0x44C, 0, work->chara);
    init.unk0 = work->camera;
    init.unk4 = 0x479;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 5;
    init.unk14 = D_006A9E80;
    init.unk18 = (s32)D_006A9DE8;
    init.unk1C = D_006A9E08;
    init.unk20 = 0;
    init.unk24 = (s32)D_006A9E20;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = work->camera;
    init.unk4 = 0x47E;
    init.unk8 = 0x1F0;
    init.unkC = 0x130;
    init.unk10 = 1;
    init.unk14 = D_006A9E88;
    init.unk18 = 0;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A9E60;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}
