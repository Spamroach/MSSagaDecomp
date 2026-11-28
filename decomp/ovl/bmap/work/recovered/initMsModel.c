#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MsModelLightDef { u8 unk0; u8 kind; u8 pad2[0xE]; f32 rot[4]; u8 pad20[0x10]; s16 unk30; B3dRGBA color; u8 pad36[2]; f32 unk38; f32 unk3C; } MsModelLightDef;
extern s8 D_00586614;
extern MsModelLightDef D_00586620[4];
extern B3dV3d D_00586720;
extern B3dV3d D_00586730;
extern void sceVu0RotMatrixX(f32 m0[4][4], f32 m1[4][4], f32 rx);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
/* code */
/* Creates the cameras, scenes and the four lights of each MS model view; returns the first camera handle. */
s32 initMsModel(s16 count, s16 texture, f32 aspect)
{
    B3dV3d up;
    f32 rot[4][4];
    B3dCameraParam *camera;
    B3dLightEntry *light;
    MsModelLightDef *def;
    register s32 minusOne __asm__("$2");
    register B3dV3d *pos __asm__("$3");
    register B3dMatrix *matrix __asm__("$4");
    register u32 flags __asm__("$3");
    B3dV3d *axis;
    s32 lightHandle;
    s16 i;
    s16 j;
    f32 farPlane;

    D_00586614 = count;
    for (i = 0; i < count; i++) {
        B3D_CreateCamera(i + 0x11);
        camera = B3D_GetCamera(i + 0x11);
        minusOne = -1;
        __asm__ ("" : "+r"(minusOne));
        if (texture != minusOne) {
            camera->texture = texture + i;
        } else {
            camera->texture = texture;
        }
        camera->world = B3D_MakeSceneSpace(&D_00586720, &D_00586730, i + 2);
        flags = camera->flags | 3;
        matrix = camera->matrix;
        camera->flags = flags;
        matrix->pos.x = 0.0f;
        /* Keep the position base calculation after the first component store. */
        __asm__ ("addiu %0, %1, %2" : "=r"(pos)
                 : "r"(matrix), "i"((s32)&((B3dMatrix *)0)->pos), "m"(matrix->pos.x));
        pos->y = 0.0f;
        pos->z = 0.0f;
        up.x = 0.0f;
        up.y = 0.0f;
        up.z = 1.0f;
        __asm__ ("li.s %0, 100.0" : "=f"(farPlane) : "m"(up));
        camera->clearColor[0] = 0;
        camera->clearColor[1] = 0;
        camera->clearColor[2] = 0;
        camera->clearColor[3] = 0;
        camera->nearPlane = 1.0f;
        camera->animParam[0] = 0.0f;
        camera->animParam[1] = 0.0f;
        camera->animParam[2] = 0.0f;
        camera->animParam[3] = 0.0f;
        camera->viewOffset.x = 0.0f;
        camera->viewOffset.y = 0.0f;
        camera->farPlane = farPlane;
        camera->animHn = -1;
        camera->viewWindow.x = tan(0.34555775f);
        camera->viewWindow.y = camera->viewWindow.x * aspect;
        lightHandle = i * 2 + 2;
        def = D_00586620;
        for (j = 0; j < 4; j++) {
            B3D_MakeLight(def->kind & 0xF, lightHandle);
            light = (B3dLightEntry *)B3D_GetLight(lightHandle);
            light->unk8 = camera->world;
            switch (def->kind & 0xF) {
            case 0:
                *(B3dRGBA *)&light->r = def->color;
                light->unkA = def->unk30;
                light->unkC = def->unk38;
                *(f32 *)light->pad10 = def->unk3C;
                break;
            case 1:
                *(B3dRGBA *)&light->r = def->color;
                light->unkA = def->unk30;
                light->unkC = def->unk38;
                *(f32 *)light->pad10 = def->unk3C;
                if (def->kind & 0x80) {
                    B3D_QuatConvertToMatrix(light->matrix, def->rot[0], def->rot[1], def->rot[2], def->rot[3]);
                } else {
                    sceVu0UnitMatrix(rot);
                    sceVu0RotMatrixZ(rot, rot, def->rot[2]);
                    sceVu0RotMatrixX(rot, rot, def->rot[0]);
                    sceVu0RotMatrixY(rot, rot, def->rot[1]);
                    axis = &light->matrix->right;
                    axis->x = rot[0][0];
                    axis->y = rot[0][1];
                    axis->z = rot[0][2];
                    axis = &light->matrix->up;
                    axis->x = rot[1][0];
                    axis->y = rot[1][1];
                    axis->z = rot[1][2];
                    axis = &light->matrix->at;
                    axis->x = rot[2][0];
                    axis->y = rot[2][1];
                    axis->z = rot[2][2];
                }
                B3D_MatrixUpdate(light->matrix);
                break;
            }
            lightHandle++;
            def++;
        }
    }
    return 0x11;
}
