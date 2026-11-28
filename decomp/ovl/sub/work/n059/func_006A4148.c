#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct ZukanEnemyEntry { char *name; u16 id; s8 unk6; u8 pad7; } ZukanEnemyEntry;
extern ZukanEnemyEntry D_006ACD00[];
typedef struct ZukanCameraData { f32 pos[3]; f32 quat[4]; f32 angle; f32 nearPlane; f32 farPlane; } ZukanCameraData;
extern ZukanCameraData D_006ACA58[];
extern s32 func_006A45F0(s32 enemyNo);
extern s32 func_517748(s32 arg0, s16 texture, f32 arg2);
extern void func_517AB8(void);
extern s32 func_517DA8(s32 arg0, s16 file, s16 scene);
extern s32 func_517E00(s16 model);
extern void func_517EF8(s16 model);
extern s32 func_517F48(s16 model, f32 *pos, f32 *rot);
extern s32 win_texHTop;
extern s16 sys_padR3X[2];
extern u16 sys_padTrig[2];
extern f32 D_006C6730[3];
extern f32 D_006C6740[3];
extern s32 D_006C674C;
extern u32 D_006C6750;
extern s32 D_006C6754;
extern u32 D_006C6758;
extern s32 D_006C6C7C;
extern u32 D_006C6C84;
/* code */
/* Encyclopedia enemy model viewer: makes the sub raster and scene, sets the camera, loads the model and its motion, lets the right stick turn it; returns 1 once closed. */
s32 func_006A4148(u32 enemyNo)
{
    B3dCameraParam *camera;
    ZukanCameraData *data;
    f32 pos[3]; /* unused, but the original frame has room for both */
    f32 rot[3];

    if (enemyNo >= 0x10E) {
        PS2_SysError2("tekidata:enemyNo error [%d] (MsYomikomiSegyo)\n", enemyNo);
    }
    if (D_006C6758 != enemyNo && D_006C6C7C != 0) {
        camera = B3D_GetCamera(0x12);
        camera->flags |= 1;
        D_006C6C7C = 1;
        D_006C6758 = enemyNo;
    }
    switch (D_006C6C7C) {
    case 0:
        D_006C674C = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, win_texHTop + 0x52);
        if (D_006C674C == -1) {
            PS2_SysError2("MsYomikomiSegyo::Make subraster failed\n");
        }
        D_006C6758 = enemyNo;
        D_006C6754 = 0;
        D_006C6C84 = func_517748(1, win_texHTop + 0x52, 0.75f);
        D_006C6C7C = 1;
        break;
    case 1:
        camera = B3D_GetCamera(D_006C6C84);
        camera->texture = D_006C674C;
        camera->flags &= ~1;
        data = &D_006ACA58[D_006ACD00[enemyNo].unk6];
        B3D_QuatConvertToMatrix(camera->matrix, data->quat[0], data->quat[1], data->quat[2], data->quat[3]);
        camera->matrix->pos.x = data->pos[0];
        camera->matrix->pos.y = data->pos[1];
        camera->matrix->pos.z = data->pos[2];
        B3D_MatrixUpdate(camera->matrix);
        B3D_AngleToViewWindow(&camera->viewWindow.x, &camera->viewWindow.y, data->angle, 1.3333334f);
        camera->nearPlane = data->nearPlane;
        camera->farPlane = data->farPlane;
        D_006C6C7C = 3;
        break;
    case 3:
        D_006C6750 = func_517DA8(2, D_006ACD00[enemyNo].id + 0x2EE, D_006C6C84);
        D_006C6730[0] = 0.0f;
        D_006C6730[1] = 2.617994f;
        D_006C6740[0] = 0.0f;
        D_006C6730[2] = 0.0f;
        D_006C6740[1] = 0.0f;
        D_006C6740[2] = 0.0f;
        func_517F48(D_006C6750, D_006C6740, D_006C6730);
        D_006C6C7C = 4;
        break;
    case 4:
        if (func_517E00(D_006C6750) == 1) {
            D_006C6C7C = 2;
        }
        break;
    case 2:
        if (func_006A45F0(enemyNo) != 0) {
            D_006C6C7C = 5;
            camera = B3D_GetCamera(D_006C6C84);
            camera->flags |= 1;
        }
        break;
    case 5:
        if (sys_padTrig[0] & 0x10) {
            camera = B3D_GetCamera(0x12);
            if (camera->flags & 1) {
                camera->flags &= ~1;
                camera = B3D_GetCamera(D_006C6C84);
                camera->matrix->pos.x = 0.0f;
            } else {
                camera->flags |= 1;
                camera = B3D_GetCamera(D_006C6C84);
                data = &D_006ACA58[D_006ACD00[enemyNo].unk6];
                camera->matrix->pos.x = data->pos[0];
            }
            B3D_MatrixUpdate(camera->matrix);
        } else if (sys_padTrig[0] & 0x20) {
            D_006C6C7C = 7;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padR3X[0] != 0) {
            D_006C6730[1] += (f32)sys_padR3X[0] * 0.03125f * 3.1415927f / 180.0f;
            if (D_006C6730[1] < -3.1415927f) {
                D_006C6730[1] += 6.2831855f;
            }
            if (D_006C6730[1] > 3.1415927f) {
                D_006C6730[1] -= 6.2831855f;
            }
            func_517F48(D_006C6750, D_006C6740, D_006C6730);
        }
        break;
    case 7:
        func_517EF8(D_006C6750);
        func_517AB8();
        B3D_DelTexture(win_texHTop + 0x52);
        D_006C6C7C = 0;
        return 1;
    }
    return 0;
}
