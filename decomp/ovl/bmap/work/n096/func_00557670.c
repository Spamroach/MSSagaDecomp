#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CptPart { u8 unk0; u8 unk1; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[4]; s16 unkA; s16 unkC; s16 unkE; s16 unk10; s16 unk12; u8 pad14[2]; s16 unk16; s16 unk18; } CptPart;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2; u8 unk3; s8 unk4; u8 unk5; s16 unk6; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; f32 unk1C; CptPart part[4]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
typedef struct CptCamera { u8 pad0[0x11]; s8 raster; s16 rasterId; u8 pad14[0xC]; u16 flags; u8 pad22[0x1A]; f32 viewX; } CptCamera;
typedef struct CptQuadPrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[4]; u8 pad28[0x30]; s16 u[4]; s16 v[4]; f32 x[4]; f32 y[4]; f32 z[4]; s16 unk98; } CptQuadPrim;
typedef struct CptLinePrim { u8 pad0[8]; u16 unk8; u8 padA[2]; u8 unkC; u8 unkD; u8 unkE; u8 unkF; u8 pad10[8]; B3dRGBA colors[2]; u8 pad20[0x18]; f32 x[2]; f32 y[2]; f32 z[2]; } CptLinePrim;
typedef struct EvtSceneCockpit { s32 model; u8 pad4[0x1E4]; } EvtSceneCockpit;
extern Task *D_0063E248;
extern EvtSceneCockpit D_0063E280[];
extern s32 D_005967C0[];
extern s32 D_005967E0[8];
extern s16 D_00596790[];
extern s16 D_005967A8[];
extern void func_00557DE0(s32 id);
extern void func_00558000(s32 id);
extern void func_00558110(s32 id);
extern void func_005585B0(s32 id);
extern void func_00558868(s32 id);
extern void func_005596D8(CptPart *part);
extern void func_00558F48(s32 prim, s32 level, s32 kind);
extern void func_00558DB0(s32 camera, s32 model, s32 arg2, s32 arg3);
extern void CPT_StartEffectModelAnime(s32 anime, s32 model, EvtSceneCockpit *work);
extern void CPT_StopEffectModelAnime(s32 slot);
/* code */
/* Cockpit task: runs each camera's model shake and opens/holds/closes its monitor window (sub raster, frame quad and border lines). */
void func_00557670(Task *task)
{
    u8 lineX0[4] = { 0x01, 0xAD, 0x01, 0x01 };
    u8 lineY0[4] = { 0x01, 0x02, 0x93, 0x02 };
    u8 lineX1[4] = { 0xAE, 0xAD, 0xAE, 0x01 };
    u8 lineY1[4] = { 0x01, 0x93, 0x93, 0x93 };
    CptWork *work;
    CptCamera *camera;
    CptQuadPrim *quad;
    CptLinePrim *line;
    s32 i;
    s32 k;
    s32 kind;
    u8 id;

    work = (CptWork *)task->state;
    for (i = 0; i < 8; i++) {
        if (work->cameraOwner[i] == 0xFF) {
            continue;
        }
        id = work->cameraOwner[i];
        if ((s8)work->slot[id].unk5 != 0) {
            switch (work->slot[id].unk3) {
            case 0:
                func_00557DE0(id);
                break;
            case 1:
                func_00558000(id);
                break;
            case 2:
                func_00558110(id);
                break;
            case 3:
                func_005585B0(id);
                break;
            case 4:
                func_00558868(id);
                break;
            }
        }
        if (work->slot[id].cameraKind < 0xD || work->slot[id].cameraKind >= 0x16) {
            continue;
        }
        func_005596D8(&work->slot[id].part[0]);
        func_005596D8(&work->slot[id].part[1]);
        func_005596D8(&work->slot[id].part[2]);
        func_005596D8(&work->slot[id].part[3]);
        kind = work->slot[id].cameraKind - 0xD;
        switch (work->slot[id].state) {
        case 0:
            B3D_MakeSubRaster(D_00596790[kind] + 2, D_005967A8[kind] + 2, 0xAB, 0x91, id * 2 + 0x40);
            B3D_MakeSubRaster(D_00596790[kind], D_005967A8[kind], 0xAF, 0x95, id * 2 + 0x41);
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(id + 0x261);
            quad->unk8 = 0x4904;
            quad->unkC = D_005967C0[i];
            quad->unk98 = -1;
            quad->v[0] = quad->u[0] = 0;
            quad->v[1] = quad->u[1] = 0;
            quad->v[2] = quad->u[2] = 0;
            quad->v[3] = quad->u[3] = 0;
            quad->colors[0].r = quad->colors[1].r = quad->colors[2].r = quad->colors[3].r = 0;
            quad->colors[0].g = quad->colors[1].g = quad->colors[2].g = quad->colors[3].g = 0;
            quad->colors[0].b = quad->colors[1].b = quad->colors[2].b = quad->colors[3].b = 0;
            quad->colors[2].a = quad->colors[1].a = quad->colors[0].a = 0;
            quad->colors[3].a = 0xFF;
            quad->unkD = 3;
            quad->unkF = 3;
            quad->z[0] = 65535.0f;
            quad->z[1] = 65535.0f;
            quad->z[2] = 65535.0f;
            quad->z[3] = 65535.0f;
            quad->unkE = 0xFF;
            B3D_Link2DDrawPrim(id + 0x261);
            for (k = 0; k < 4; k++) {
                line = (CptLinePrim *)B3D_Get2DDrawPrim(id * 4 + 0x266 + k);
                line->unk8 = 0x8900;
                line->unkC = D_005967E0[i];
                line->colors[1].r = 0;
                line->colors[1].g = 0x40;
                line->colors[0].g = 0x40;
                line->colors[1].b = 0x38;
                line->colors[0].b = 0x38;
                line->colors[1].a = 0xE0;
                line->colors[0].a = 0xE0;
                line->colors[0].r = 0;
                line->unkD = 1;
                line->unkF = 3;
                line->x[0] = lineX0[k];
                line->y[0] = lineY0[k];
                line->x[1] = lineX1[k];
                line->y[1] = lineY1[k];
                line->z[0] = 65535.0f;
                line->z[1] = 65535.0f;
                line->unkE = 1;
                B3D_Link2DDrawPrim(id * 4 + 0x266 + k);
            }
            CPT_StartEffectModelAnime(id, D_0063E280[id].model, &D_0063E280[id]);
            work->slot[id].state = 1;
            if (work->slot[id].unk6 == 0) {
                SNDDRV_StartSound(0x13A);
            }
            /* fallthrough */
        case 1:
            if (work->slot[id].part[0].unk0 != 3) {
                break;
            }
            if (work->slot[id].unk6 < 8) {
                work->slot[id].unk6++;
            }
            func_00558F48(id + 0x261, work->slot[id].unk6, kind);
            camera = B3D_GetCamera(D_005967C0[i]);
            func_00558DB0(D_005967C0[i], work->slot[id].model, work->slot[id].camParam0, work->slot[id].camParam1);
            camera->raster = id + 8;
            camera->rasterId = id * 2 + 0x40;
            camera->flags = (camera->flags & ~4) | 3;
            camera->viewX = camera->viewX * 76608.0f / 74240.0f;
            camera = B3D_GetCamera(D_005967E0[i]);
            camera->raster = -1;
            camera->rasterId = id * 2 + 0x41;
            camera->flags = (camera->flags & ~4) | 3;
            for (k = 0; k < 4; k++) {
                line = (CptLinePrim *)B3D_Get2DDrawPrim(id * 4 + 0x266 + k);
                line->unk8 |= 1;
            }
            quad = (CptQuadPrim *)B3D_Get2DDrawPrim(id + 0x261);
            quad->unk8 |= 1;
            if (work->slot[id].unk6 == 8) {
                work->slot[id].state = 2;
            }
            break;
        case 2:
            break;
        case 3:
            if (work->slot[id].unk6 == 8) {
                SNDDRV_StartSound(0x13B);
            }
            for (k = 0; k < 4; k++) {
                line = (CptLinePrim *)B3D_Get2DDrawPrim(id * 4 + 0x266 + k);
                line->unk8 &= ~1;
            }
            if (work->slot[id].unk6 > 0) {
                work->slot[id].unk6--;
            }
            func_00558F48(id + 0x261, work->slot[id].unk6, kind);
            if (work->slot[id].unk6 != 0) {
                break;
            }
            for (k = 0; k < 4; k++) {
                B3D_UnLink2DDrawPrim(id * 4 + 0x266 + k);
            }
            B3D_DelTexture(id * 2 + 0x40);
            B3D_UnLink2DDrawPrim(id + 0x261);
            work->slot[id].state = 4;
            CPT_StopEffectModelAnime(id);
            /* fallthrough */
        case 4:
            if (work->slot[id].part[0].unk0 == 0) {
                B3D_DelTexture(id * 2 + 0x41);
                camera = B3D_GetCamera(D_005967E0[i]);
                camera->flags &= ~1;
                work->slot[id].state = 0;
                work->cameraOwner[i] = 0xFF;
            }
            break;
        }
    }
}
