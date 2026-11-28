#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubBgWork { u8 state; u8 pad1[3]; s32 camera; } SubBgWork;
extern Task *D_006C53EC;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
extern void WIN_Draw(WinDrawParam *param);
extern void SUBGAMEN_BGReset(void);
extern u8 D_006A9BA8[];
extern u8 D_006A9BB8[];
extern u8 D_006A9BD0[];
extern u8 D_006A9BF0[];
/* code */
/* Background task of the sub screen: sets up and draws the full-screen background panel once, and frees it on close. */
void func_0069DE88(Task *task)
{
    WinDrawInitParam init;
    WinDrawParam param;
    SubBgWork *work;

    work = (SubBgWork *)task->state;
    switch (work->state) {
    case 0:
        init.unk0 = work->camera;
        init.unk4 = 0x2E7;
        init.unk8 = 0x200;
        init.unkC = 0x1C0;
        init.unk10 = 2;
        init.unk14 = D_006A9BF0;
        init.unk18 = (s32)D_006A9BA8;
        init.unk1C = D_006A9BB8;
        init.unk20 = 0;
        init.unk24 = 0;
        init.unk28 = (s32)D_006A9BD0;
        WIN_DrawInit(&init);
        param.unk0 = 0x2E7;
        param.unk4 = 2;
        param.unk8 = 0;
        param.unkC = 0;
        param.unk10 = 0x200;
        param.unk14 = 0x1C0;
        param.unk18 = 0xFF;
        param.unk1C = 0xFF;
        param.unk20 = 0x80;
        param.unk24 = D_006A9BB8;
        param.unk28 = 0;
        param.unk2C = 0;
        param.unk30 = (s32)D_006A9BD0;
        param.unk38 = D_006A9BF0;
        param.unk34 = (s32)D_006A9BA8;
        WIN_Draw(&param);
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        SUBGAMEN_BGReset();
        break;
    }
}
