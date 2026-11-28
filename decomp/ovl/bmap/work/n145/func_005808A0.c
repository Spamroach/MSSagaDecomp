#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EsefScreenWork { u8 *fade; s32 camera; s32 prevCamera; s32 priority; u8 wnd[0x2C]; B3dRGBA *colors; u8 pad40[0x3A]; s16 step; s16 id; u16 timer; u16 flags; } EsefScreenWork;
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; u8 pad14[0xC]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0xA0]; f32 moveMatrix[4][4]; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
extern B3dV3d D_0059B5B0;
extern s32 ESEF_ScreenEffectStop(s32 id);
extern s32 SWEF_BlurStop(u32 type);
/* code */
/* Camera-shake screen effects 24, 26 and 30: jolts camera 3 by a random offset every frame (30 also blurs and ends by itself). */
s32 func_005808A0(EsefScreenWork *work)
{
    B3dCamera *camera;
    B3dV3d *pos;
    B3dV3d target;
    s16 shake[3];
    f32 scale;
    s32 i;

    switch (work->step) {
    case 0:
        work->camera = 3;
        if (work->id == 30) {
            SWEF_BlurStart(1);
        }
        work->step++;
    case 1:
        camera = B3D_GetCamera(work->camera);
        if (camera->camera == NULL) {
            break;
        }
        for (i = 0; i < 3; i++) {
            shake[i] = (RND_Godo0() >> 1) % 101 - 50;
        }
        switch (work->id) {
        case 24:
            scale = 1.0f;
            break;
        case 26:
            scale = 10.0f;
            break;
        case 30:
            scale = 1.0f;
            if (work->timer % 20 < 10) {
                scale = 10.0f;
            }
            shake[1] += 30;
            break;
        }
        if (work->id == 30) {
            target.x = FMAP_glb_camera.unk30[0];
            target.y = FMAP_glb_camera.unk30[1] + shake[1] * 0.0005f * scale;
            target.z = FMAP_glb_camera.unk30[2];
            B3D_SetMatrixLookAt(camera->matrix, &target, &D_0059B5B0);
            if (work->timer == 10) {
                SWEF_BlurStop(2);
            }
            if (++work->timer >= 20) {
                ESEF_ScreenEffectStop(work->id);
            }
        } else {
            pos = &camera->matrix->pos;
            pos->x += shake[0] * 0.0001f * scale;
            pos->y += shake[1] * 0.0005f * scale;
            pos->z += shake[2] * 0.0001f * scale;
        }
        break;
    }
    return 1;
}
