#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefModel { u8 state; u8 unk1; u8 nodeNum; u8 flags; u8 callback; u8 step; u8 pad6[2]; f32 animEnd; f32 animTime; f32 animRate; f32 morphRate; u8 partFlag[8]; u8 nodeMode[8]; B3dV3d scale; u8 color[4]; B3dV3d nodeScale[8]; s8 sub[100]; u8 subKind[100]; s32 handle; s32 txd; s32 anim; } SefModel;
/* code */
/* Finds a free model slot in D_005F1090, resets it and returns its index; -1 when all are used. */
s16 func_00576B48(void)
{
    s16 i;
    s16 j;
    SefModel *model;

    model = D_005F1090;
    for (i = 0; i < 100; i++, model++) {
        if (model->state == 0) {
            model->unk1 = 0xFF;
            model->flags = 0;
            model->step = 0;
            for (j = 0; j < 100; j++) {
                model->sub[j] = -1;
                model->subKind[j] = 0;
            }
            for (j = 0; j < 8; j++) {
                model->partFlag[j] = 0;
                model->nodeMode[j] = 0;
            }
            model->handle = -1;
            model->txd = -1;
            model->anim = -1;
            return i;
        }
    }
    return -1;
}
