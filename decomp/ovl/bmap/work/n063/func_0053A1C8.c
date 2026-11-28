#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
extern s32 D_0058ECEC;
extern f32 D_00630D40[4];
extern f32 D_00630D50[4];
extern f32 D_00630D60[4];
/* code */
/* Steps the town-event camera shake spring and adds the shake offset to the field camera position. */
void func_0053A1C8(void)
{
    FmapTaskWork *work;
    B3dCamera *camera;
    B3dV3d *pos;
    s16 i;

    if (D_0058ECEC == 0) {
        return;
    }
    if (D_0058ECEC < 0) {
        return;
    }
    if (D_0058ECEC >= 5) {
        return;
    }
    for (i = 0; i < 3; i++) {
        D_00630D60[i] += D_00630D40[i];
        D_00630D40[i] += (D_00630D50[i] - D_00630D60[i]) * 0.5f;
        D_00630D40[i] *= 0.75;
    }
    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work->camera[0] != -1) {
        camera = B3D_GetCamera(work->camera[0]);
        pos = &camera->matrix->pos;
        pos->x += D_00630D60[0];
        pos->y += D_00630D60[1];
        pos->z += D_00630D60[2];
        B3D_MatrixUpdate(camera->matrix);
    }
}
