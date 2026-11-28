#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632450;
extern u8 D_00632C71;
typedef struct WinNormalParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; s32 unk20; s32 unk24; s32 unk28; s32 unk2C; s32 unk30; s32 unk34; u8 *unk38; u8 *unk3C; } WinNormalParam;
extern void func_6A1AB0(WinNormalParam *param);
extern WinNormalParam D_00632DC8[];
extern B3dRGBA D_005937B8[4][4];
extern B3dRGBA D_005937A8[4];
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
/* code */
/* Makes the save-file list active again: clears its result and redraws its windows and prims at full brightness. */
void func_0054A340(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    s32 i;
    s32 j;
    s32 k;

    work->state = 1;
    work->result = -1;
    work->unk18 = 0xFF;
    for (i = 0; i < 5 && i < D_00632C71; i++) {
        D_00632DC8[i].unk18 = work->unk18;
        func_6A1AB0(&D_00632DC8[i]);
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x6F3);
        prim->color.r = work->unk18 / 51;
        prim->color.g = work->unk18 / 51;
        prim->color.b = work->unk18 / 51;
    }
    for (i = 0; i < 5; i++) {
        for (j = 0; j < 4; j++) {
            quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i * 4 + 0x6F8 + j);
            for (k = 0; k < 4; k++) {
                quad->colors[k].r = D_005937B8[j][k].r * work->unk18 / 255;
                quad->colors[k].g = D_005937B8[j][k].g * work->unk18 / 255;
                quad->colors[k].b = D_005937B8[j][k].b * work->unk18 / 255;
            }
        }
    }
    quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(0x70C);
    for (i = 0; i < 4; i++) {
        quad->colors[i].r = D_005937A8[i].r * work->unk18 / 255;
        quad->colors[i].g = D_005937A8[i].g * work->unk18 / 255;
        quad->colors[i].b = D_005937A8[i].b * work->unk18 / 255;
    }
    for (i = 0; i < 5; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x70D);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
    for (i = 0; i < 10; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x712);
        prim->color.r = work->unk18;
        prim->color.g = work->unk18;
        prim->color.b = work->unk18;
    }
}
