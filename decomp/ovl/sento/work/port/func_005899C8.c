#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u8 D_005C9FD0[];
typedef struct WinDrawParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; u8 *unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; } WinDrawParam;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_Draw(WinDrawParam *param);
extern void WIN_DrawInit(WinDrawInitParam *param);
extern Task *D_00602878;
extern u8 D_005C9FB8[];
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
/* code */
/* Sets up the fade work: camera, sub raster, and the full-screen panel primitive. */
void func_005899C8(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames)
{
    WinDrawInitParam init;
    WinDrawParam param;
    TitleFadeWork *work;
    B3dCamera *camera;

    work = (TitleFadeWork *)D_00602878->state;
    work->flag = 1;
    work->unk2 = prim;
    work->unk0 = 0;
    work->unk14 = 0;
    work->unkC = frames;
    work->camera = B3D_CreateCamera(cameraHandle);
    work->texture = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, textureHandle);
    camera = B3D_GetCamera(work->camera);
    camera->unk20 = 3;
    camera->unk4C = 0;
    camera->unk4D = 0;
    camera->unk4E = 0;
    camera->unk12 = work->texture;
    init.unk0 = cameraHandle;
    init.unk4 = prim;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 1;
    init.unk14 = D_005C9FD0;
    init.unk18 = 0;
    init.unk1C = D_005C9FB8;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    param.unk0 = prim;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = alpha;
    param.unk20 = 0xFF;
    param.unk24 = D_005C9FB8;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_005C9FD0;
    WIN_Draw(&param);
}
