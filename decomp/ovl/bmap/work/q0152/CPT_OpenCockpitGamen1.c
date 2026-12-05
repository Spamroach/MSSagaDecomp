#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Opens the cockpit view of one or two units: full screen for one, a split screen with a frame quad for two. */
void CPT_OpenCockpitGamen1(s32 id0, s32 id1, s32 layout)
{
    s32 ids[2];
    u8 splitTbl[6] = { 1, 2, 3, 4, 5, 6 };
    CptCamera *camera;
    CptScreen *screen;
    CptQuadPrim *prim;
    s32 i;
    s32 j;
    s32 quad;
    s32 none = -1;    /* "no unit" id */
    s32 empty = 0xFF; /* free screen slot marker */

    camera = B3D_GetCamera(3);
    camera->flags &= ~4;
    screen = (CptScreen *)D_0063E248->state;
    ids[0] = id0;
    ids[1] = id1;
    for (i = 0; i < 2; i++) {
        if (ids[i] == none) {
            continue;
        }
        for (j = 0; j < 3; j++) {
            if (screen->slot[j] == empty) {
                screen->slot[j] = ids[i];
                break;
            }
        }
        if (ids[1 - i] == none) {
            screen->unit[ids[i]].layout = 0;
            B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, ids[i] * 2 + 0x40);
            camera = B3D_GetCamera(D_005967C0[j]);
            func_00558DB0(D_005967C0[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
            camera->raster = ids[i] + 8;
            camera->rasterId = ids[i] * 2 + 0x40;
            camera->flags |= 7;
            CPT_StartEffectModelAnime(ids[i], D_0063E280[ids[i]].model, &D_0063E280[ids[i]]);
        } else {
            screen->unit[ids[i]].layout = splitTbl[layout * 2 + i];
            quad = screen->unit[ids[i]].layout - 1;
            B3D_MakeSubRaster(D_00596800[screen->unit[ids[i]].layout], 0, D_00596820[screen->unit[ids[i]].layout], 0x1C0, ids[i] * 2 + 0x40);
            camera = B3D_GetCamera(D_005967C0[j]);
            func_00558DB0(D_005967C0[j], screen->unit[ids[i]].model, screen->unit[ids[i]].unk18, screen->unit[ids[i]].unk1C);
            camera->raster = ids[i] + 8;
            camera->rasterId = ids[i] * 2 + 0x40;
            camera->viewX = camera->viewX * D_00596820[screen->unit[ids[i]].layout] * (1.0f / 512.0f);
            if (i == 0) {
                camera->flags |= 7;
            } else {
                camera->flags = (camera->flags & ~4) | 3;
            }
            prim = (CptQuadPrim *)B3D_Get2DDrawPrim(ids[i] + 0x261);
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
            prim->x[0] = D_00596840[quad][0];
            prim->y[0] = D_00596840[quad][1];
            prim->z[0] = 65535.0f;
            prim->x[1] = D_00596840[quad][2];
            prim->y[1] = D_00596840[quad][3];
            prim->z[1] = 65535.0f;
            prim->x[2] = D_00596840[quad][4];
            prim->y[2] = D_00596840[quad][5];
            prim->z[2] = 65535.0f;
            prim->x[3] = D_00596840[quad][6];
            prim->y[3] = D_00596840[quad][7];
            prim->z[3] = 65535.0f;
            prim->unkE = 0xFF;
            B3D_Link2DDrawPrim(ids[i] + 0x261);
            CPT_StartEffectModelAnime(ids[i], D_0063E280[ids[i]].model, &D_0063E280[ids[i]]);
        }
    }
}
