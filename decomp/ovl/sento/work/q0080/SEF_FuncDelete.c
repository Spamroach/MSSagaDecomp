#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefWork { u8 pad0[4]; s32 unk4; u16 type; u16 kind; u16 unkC; u8 padE[2]; s32 unk10; u16 arg3; u16 arg4; u16 delay; s16 arg6; f32 scale[3]; u8 color[4]; s16 model[30]; u8 unit; u8 target; u8 pad6A[10]; } SefWork;
typedef struct SefModel { u8 state; u8 pad1[2]; u8 flags; u8 callback; u8 pad5[0x15B]; s32 handle; s32 txd; s32 anim; } SefModel;
typedef struct SefCallback { u8 used; u8 slot; u8 pad2[0x12]; } SefCallback;
typedef struct SefKindInfo { u8 modelNum; u8 pad1[0x13]; } SefKindInfo;
extern SefKindInfo D_005C5228[];
extern u16 D_005ED178[100];
extern SefCallback D_005ED248[30];
extern SefWork D_005ED4A0[100];
extern SefModel D_005F1090[100];
extern void func_00576C90(s16 handle);
extern void func_00576DE0(s16 handle);
extern void func_00576F30(s16 handle);
extern void func_00577078(s16 handle);
/* code */
/* Frees a battle effect slot: deletes its models, particles, textures and animations and their callbacks. */
void SEF_FuncDelete(u8 no)
{
    SefWork *work = &D_005ED4A0[no];
    SefKindInfo *info = &D_005C5228[work->kind];
    SefModel *model;
    SefCallback *callback;
    s32 i;
    s32 noModel = -1;

    for (i = 0; i < info->modelNum; i++) {
        if (work->model[i] != -1) {
            model = &D_005F1090[work->model[i]];
            if (model->state == 1) {
                B3D_DelModel(model->handle);
                func_00576C90(model->handle);
                if (model->txd != -1) {
                    B3D_DelTextureDictionary(model->txd);
                    func_00576F30(model->txd);
                }
                if (model->anim != -1) {
                    B3D_DelAnimation(model->anim);
                    func_00576DE0(model->anim);
                }
                if (model->flags & 8) {
                    callback = &D_005ED248[model->callback];
                    callback->used = 0;
                    SES_ClearModelCallback(work->unit, callback->slot);
                }
                model->state = 0;
                work->model[i] = -1;
            } else if (model->state == 3) {
                B3D_DelParticle(model->handle);
                func_00577078(model->handle);
                B3D_DelTextureDictionary(model->txd);
                func_00576F30(model->txd);
                if (model->flags & 8) {
                    callback = &D_005ED248[model->callback];
                    callback->used = 0;
                    if (work->type == 9) {
                        SES_ClearFunnelCallback(callback->slot);
                    } else {
                        SES_ClearModelCallback(work->unit, callback->slot);
                    }
                }
                noModel = -1;
                model->state = 0;
                work->model[i] = noModel;
            }
        }
    }
    D_005ED178[no] = 0xFFFF;
}
