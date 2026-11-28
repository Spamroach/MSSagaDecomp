#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x63]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern B3dV3d D_00588008[2];
/* Per-map light/fog settings (FMAP_glb_lightfog, ends with mapNo == -1). */
typedef struct FmapLightFog { s16 mapNo; u8 lightColor[4]; u8 ambientColor[4]; s8 fogType; s8 fogDensity; u16 fogStart; u8 fogColor[3]; u8 pad11; s16 unk12; s16 unk14; } FmapLightFog;
extern FmapLightFog FMAP_glb_lightfog[];
/* Per-map ambient color of the extra scene light (FMAP_glb_lightscene, ends with mapNo == -1). */
typedef struct FmapLightScene { s16 mapNo; u8 color[4]; } FmapLightScene;
extern FmapLightScene FMAP_glb_lightscene[];
/* A field map light definition. */
typedef struct FmapLightDef { s8 scene; u8 kind; u8 pad2[0xE]; f32 quat[4]; u8 pad20[0x10]; u16 flags; u8 pad32[6]; f32 unk38; f32 unk3C; } FmapLightDef;
extern FmapLightDef D_00588020[3];
/* A field map camera definition. */
typedef struct FmapCameraDef { s32 scene; s16 unk4; u8 pad6[0x1A]; B3dV3d pos; u8 pad2C[4]; u16 flags; u8 pad32[6]; f32 nearPlane; f32 farPlane; f32 fov; u8 pad44[0xC]; } FmapCameraDef;
extern FmapCameraDef D_0058DB40[1];
extern u8 D_00587F20;
extern u8 D_00587F21;
extern u8 D_00587F22;
extern u8 D_00630C70[16];
extern u8 D_00630C80[1];
extern u8 D_00630C88[5];
extern u8 D_00630C90[8];
extern s32 func_00526300(f32 m[4][4], f32 dir[4]);
#define LIGHT_MATRIX(light) ((B3dMatrix *)(light)->unk14)
/* code */
/* Builds the field map's 3D setup: scene space, lights, camera and fog (per map), and clears the model slot tables. */
s32 func_00532750(void)
{
    FmapTaskWork *work;
    FmapLightDef *def;
    FmapLightDef *ld;
    B3dLightSlot *light;
    B3dCamera *cam;
    FmapCameraDef *camDef;
    FmapCameraDef *camDefs;
    FmapMapData *map;
    B3dV3d *pos;
    f32 m[4][4];
    f32 t;
    s32 lightCount;
    s32 handle;
    s32 kind;
    s32 n;
    s16 i;
    s16 j;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    for (i = 0; i < 1; i++) {
        work->unk58[i] = B3D_MakeSceneSpace(&D_00588008[i * 2], &D_00588008[i * 2 + 1], i);
    }

    lightCount = 2;
    if (FMAP_glb_player.unk4 >= 0x298 && FMAP_glb_player.unk4 <= 0x2CC) {
        lightCount = 3;
    }
    for (i = 0; i < lightCount; i++) {
        def = &D_00588020[i];
        kind = def->kind & 0xF;
        switch (kind) {
        case 0:
            handle = B3D_MakeLight(0, i);
            work->unk5C[i] = handle;
            light = B3D_GetLight(handle);
            light->unk8 = work->unk58[def->scene];
            light->unkC = def->unk38;
            *(f32 *)light->pad10 = def->unk3C;
            for (n = 0; FMAP_glb_lightfog[n].mapNo != -1 && FMAP_glb_lightfog[n].mapNo != FMAP_glb_player.unk4; n++) {
            }
            light->unk18 = FMAP_glb_lightfog[n].ambientColor[0];
            light->unk19 = FMAP_glb_lightfog[n].ambientColor[1];
            light->unk1A = FMAP_glb_lightfog[n].ambientColor[2];
            light->unk1B = FMAP_glb_lightfog[n].ambientColor[3];
            light->unkA |= def->flags;
            break;
        case 1:
            handle = B3D_MakeLight(1, i);
            work->unk5C[i] = handle;
            light = B3D_GetLight(handle);
            light->unk8 = work->unk58[def->scene];
            light->unkC = def->unk38;
            *(f32 *)light->pad10 = def->unk3C;
            for (n = 0; FMAP_glb_lightfog[n].mapNo != -1 && FMAP_glb_lightfog[n].mapNo != FMAP_glb_player.unk4; n++) {
            }
            light->unk18 = FMAP_glb_lightfog[n].lightColor[0];
            light->unk19 = FMAP_glb_lightfog[n].lightColor[1];
            light->unk1A = FMAP_glb_lightfog[n].lightColor[2];
            light->unk1B = FMAP_glb_lightfog[n].lightColor[3];
            ld = &D_00588020[i];
            light->unkA |= ld->flags;
            if (!(ld->kind & 0x80)) {
                func_00526300(m, D_00588020[i].quat);
                LIGHT_MATRIX(light)->right.x = m[0][0];
                LIGHT_MATRIX(light)->right.y = m[0][1];
                LIGHT_MATRIX(light)->right.z = m[0][2];
                LIGHT_MATRIX(light)->up.x = m[1][0];
                LIGHT_MATRIX(light)->up.y = m[1][1];
                LIGHT_MATRIX(light)->up.z = m[1][2];
                LIGHT_MATRIX(light)->at.x = m[2][0];
                LIGHT_MATRIX(light)->at.y = m[2][1];
                LIGHT_MATRIX(light)->at.z = m[2][2];
            } else {
                B3D_QuatConvertToMatrix(LIGHT_MATRIX(light), ld->quat[0], ld->quat[1],
                                        ld->quat[2], ld->quat[3]);
            }
            B3D_MatrixUpdate(LIGHT_MATRIX(light));
            break;
        case 2:
            handle = B3D_MakeLight(0, i);
            work->unk5C[i] = handle;
            light = B3D_GetLight(handle);
            light->unk8 = work->unk58[def->scene];
            light->unkC = def->unk38;
            *(f32 *)light->pad10 = def->unk3C;
            for (j = 0; FMAP_glb_lightscene[j].mapNo != -1 && FMAP_glb_lightscene[j].mapNo != FMAP_glb_player.unk4; j++) {
            }
            light->unk18 = FMAP_glb_lightscene[j].color[0];
            light->unk19 = FMAP_glb_lightscene[j].color[1];
            light->unk1A = FMAP_glb_lightscene[j].color[2];
            light->unk1B = FMAP_glb_lightscene[j].color[3];
            light->unkA |= def->flags;
            break;
        }
    }

    camDefs = D_0058DB40;
    for (i = 0; i < 1; i++) {
        handle = B3D_CreateCamera(i + 3);
        work->camera[i] = handle;
        cam = B3D_GetCamera(handle);
        camDef = &camDefs[i];
        if (camDef->unk4 == -1) {
            cam->unk12 = -1;
        }
        cam->unk11 = work->unk58[camDef->scene];
        pos = &cam->matrix->pos;
        pos->x = camDef->pos.x;
        pos->y = camDef->pos.y;
        pos->z = camDef->pos.z;
        cam->unk4C = D_00587F20;
        cam->unk4D = D_00587F21;
        cam->unk4E = D_00587F22;
        cam->unk4F = 0;
        cam->unk20 = camDef->flags;
        cam->unk34 = camDef->nearPlane;
        cam->unk38 = camDef->farPlane;
        cam->unk22 = -1;
        ((s32 *)cam->pad24)[0] = 0;
        ((s32 *)cam->pad24)[1] = 0;
        ((s32 *)cam->pad24)[2] = 0;
        ((s32 *)cam->pad24)[3] = 0;
        cam->unk44 = 0;
        cam->unk48 = 0;
        t = tan(camDef->fov * 3.1415927f / 180.0f * 0.5f);
        cam->unk3C = t;
        cam->unk40 = t * 0.75f;
        for (j = 0; FMAP_glb_lightfog[j].mapNo != -1 && FMAP_glb_lightfog[j].mapNo != FMAP_glb_player.unk4; j++) {
        }
        switch (FMAP_glb_lightfog[j].fogType) {
        case 0:
            *(s32 *)cam->pad50 = 0;
            break;
        case 1:
            *(s32 *)cam->pad50 = 1;
            break;
        case 2:
            *(s32 *)cam->pad50 = 2;
            break;
        }
        cam->unk54 = FMAP_glb_lightfog[j].fogStart;
        if (cam->unk38 <= cam->unk54) {
            cam->unk54 = cam->unk38 - 1.0f;
        }
        cam->unk58 = (f32)FMAP_glb_lightfog[j].fogDensity / 100.0;
        cam->fogR = FMAP_glb_lightfog[j].fogColor[0];
        cam->fogG = FMAP_glb_lightfog[j].fogColor[1];
        cam->fogB = FMAP_glb_lightfog[j].fogColor[2];
        if (FMAP_glb_lightfog[j].fogStart == 0) {
            cam->unk20 &= ~0x40;
        } else {
            cam->unk20 |= 0x40;
        }
    }

    map = FMAP_maddress(work->unk68);
    for (n = 0; FMAP_glb_lightfog[n].mapNo != -1 && FMAP_glb_lightfog[n].mapNo != FMAP_glb_player.unk4; n++) {
    }
    map->unk74 = FMAP_glb_lightfog[n].unk12;
    map->unk78 = FMAP_glb_lightfog[n].unk14;
    D_00587F20 = D_00587F21 = D_00587F22 = 0;
    for (i = 0; i < 16; i++) {
        D_00630C70[i] = 0;
    }
    for (i = 0; i < 1; i++) {
        D_00630C80[i] = 0;
    }
    for (i = 0; i < 5; i++) {
        D_00630C88[i] = 0;
    }
    for (i = 0; i < 8; i++) {
        D_00630C90[i] = 0;
    }
    return 1;
}
