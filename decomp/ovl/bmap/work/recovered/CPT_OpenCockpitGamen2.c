#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptUnit { u8 pad0[5]; u8 layout; u8 pad6[0xA]; s32 model; u8 pad14[4]; s32 unk18; s32 unk1C; u8 pad20[0x68]; } CptUnit;
typedef struct CptScreen { u8 slot[3]; u8 pad3; CptUnit unit[3]; } CptScreen;
typedef struct CptCamera { u8 pad0[0x11]; s8 raster; s16 rasterId; u8 pad14[0xC]; u16 flags; u8 pad22[0x1A]; f32 viewX; } CptCamera;
typedef struct CptQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } CptQuadPrim;
typedef struct EvtSceneCockpit { s32 model; u8 pad4[0x1E4]; } EvtSceneCockpit;
extern EvtSceneCockpit D_0063E280[];
extern s32 D_005967C0[];
extern s16 D_00596800[];
extern s16 D_00596820[];
extern s16 D_00596840[][8];
extern void func_00558DB0(s32 camera, s32 model, s32 arg2, s32 arg3);
extern void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work);
/* code */
/* Opens a three-way split cockpit view: each of the three units gets its own raster, camera and frame quad. */
void CPT_OpenCockpitGamen2(s32 id0, s32 id1, s32 id2, s32 layout)
{
    s32 ids[3];
    u8 splitTbl[6] = { 8, 7, 9, 11, 10, 12 };
    CptCamera *camera;
    CptScreen *screen;
    CptQuadPrim *prim;
    s32 i;
    s32 j;
    s32 index;
    register s32 opacity __asm__("$12");

    camera = B3D_GetCamera(3);
    camera->flags &= ~4;
    screen = (CptScreen *)D_0063E248->state;
    ids[0] = id1;
    ids[1] = id0;
    ids[2] = id2;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 3; j++) {
            if (screen->slot[j] == 0xFF) {
                screen->slot[j] = ids[i];
                break;
            }
        }
        index = (layout - 3) * 3 + i;
        screen->unit[ids[i]].layout = splitTbl[index];
        B3D_MakeSubRaster(D_00596800[screen->unit[ids[i]].layout], 0, D_00596820[screen->unit[ids[i]].layout], 0x1C0, ids[i] * 2 + 0x40);
        camera = B3D_GetCamera(D_005967C0[j]);
        func_00558DB0(D_005967C0[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
        camera->viewX = camera->viewX * D_00596820[screen->unit[ids[i]].layout] * (1.0f / 512.0f);
        camera->raster = ids[i] + 8;
        camera->rasterId = ids[i] * 2 + 0x40;
        if (i == 0) {
            camera->flags |= 7;
        } else {
            camera->flags = (camera->flags & ~4) | 3;
        }
        index = screen->unit[ids[i]].layout - 1;
        prim = (CptQuadPrim *)B3D_Get2DDrawPrim(ids[i] + 0x261);
        opacity = 255;
        __asm__ ("" : "+r"(opacity));
        prim->unk8 = 0x4901;
        prim->unkC = D_005967C0[j];
        prim->unk98 = -1;
        prim->unkD = 3;
        prim->v[0] = prim->u[0] = 0;
        prim->v[1] = prim->u[1] = 0;
        prim->v[2] = prim->u[2] = 0;
        prim->v[3] = prim->u[3] = 0;
        prim->colors[0].r = prim->colors[1].r = prim->colors[2].r = prim->colors[3].r = 0;
        prim->colors[0].g = prim->colors[1].g = prim->colors[2].g = prim->colors[3].g = 0;
        prim->colors[0].b = prim->colors[1].b = prim->colors[2].b = prim->colors[3].b = 0;
        prim->colors[0].a = prim->colors[1].a = prim->colors[2].a = prim->colors[3].a = 0;
        prim->unkF = 0;
        prim->x[0] = D_00596840[index][0];
        prim->y[0] = D_00596840[index][1];
        prim->z[0] = 65535.0f;
        prim->x[1] = D_00596840[index][2];
        prim->y[1] = D_00596840[index][3];
        prim->z[1] = 65535.0f;
        prim->x[2] = D_00596840[index][4];
        prim->y[2] = D_00596840[index][5];
        prim->z[2] = 65535.0f;
        prim->x[3] = D_00596840[index][6];
        prim->y[3] = D_00596840[index][7];
        prim->z[3] = 65535.0f;
        prim->unkE = opacity;
        B3D_Link2DDrawPrim(ids[i] + 0x261);
        CPT_StartEffectModelAnime(ids[i], D_0063E280[ids[i]].model, &D_0063E280[ids[i]]);
    }
}
