#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
typedef struct MeffectModel { u8 pad0[8]; s8 prio; u8 pad9[5]; u16 flags; u8 pad10[4]; B3dRwMatrix *matrix; u8 pad18[0x10]; s16 anim; s16 nextAnim; s32 unk2C; f32 duration; f32 time; f32 speed; u8 pad3C[0x18]; void *callback; s32 unk58; s32 frame; } MeffectModel;
typedef struct MeffectLoopModelWork { u8 stat; s8 tex; u8 prio; u8 pad3[3]; s16 model; s32 frame; B3dV3d pos; } MeffectLoopModelWork;
extern MeffectSozai D_006562C0[0x1B2];
extern u8 D_00656260[60];
extern const s32 D_005A2A58[][6];
extern const u16 D_005A2538[];
extern void func_005674B8(const char *fmt, ...);
extern void func_00566F48(s32 handle);
/* code */
/* Effect part: a looping animated model (60-frame cycle) with a scrolling texture and node 8 shown in frames 16..57. */
void func_00564B30(s32 part, MeffectLoopModelWork *work)
{
    s32 i;
    MeffectModel *model;
    u16 anim;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_00656260[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00656260[i] = 1;
            work->model = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]))),
                         D_006562C0[D_005A2A58[part][work->tex + 2]].handle, work->model);
            model = (MeffectModel *)B3D_GetModel(work->model);
            model->flags &= 0xFFFE;
            model->prio = work->prio;
            anim = D_006562C0[D_005A2A58[part][1]].handle;
            model->unk58 = 0;
            model->unk2C = 0;
            model->nextAnim = -1;
            model->callback = func_00566F48;
            model->anim = anim;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->time = 0;
            model->matrix->pos = work->pos;
            work->stat = 2;
            work->frame = 0;
        } else {
            func_005674B8("model over \n");
        }
    }
    if (work->stat == 1) {
        work->frame = 0;
    }
    if (work->stat == 2) {
        model = (MeffectModel *)B3D_GetModel(work->model);
        model->flags |= 7;
        model->matrix->pos.x = work->pos.x;
        model->matrix->pos.y = work->pos.y;
        model->matrix->pos.z = work->pos.z;
        model->frame = work->frame;
        if (work->frame == 0x10) {
            B3D_ModelSetNodeDisp(work->model, 8, 0);
        }
        if (work->frame == 0x3A) {
            B3D_ModelSetNodeDisp(work->model, 8, 1);
        }
        B3D_TransformGeometryTextureUV(work->model, 4, 0.0f, -0.016383333f);
        model->time = work->frame * (1.0f / 30.0f);
        work->frame++;
        work->frame %= 60;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->model);
        D_00656260[work->model - 0xDC] = 0;
        work->stat = 0xFF;
    }
}
