#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SefModel {
    u8 state;
    u8 unk1;
    u8 pad2[1];
    u8 flags;
    u8 callback;
    u8 unk5;
    u8 pad6[0x12];
    u8 unk18[8];
    u8 unk20[8];
    u8 pad28[0x70];
    s8 unk98[100];
    u8 unkFC[100];
    s32 handle;
    s32 txd;
    s32 anim;
} SefModel;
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
            model->unk5 = 0;
            for (j = 0; j < 100; j++) {
                model->unk98[j] = -1;
                model->unkFC[j] = 0;
            }
            for (j = 0; j < 8; j++) {
                model->unk18[j] = 0;
                model->unk20[j] = 0;
            }
            model->handle = -1;
            model->txd = -1;
            model->anim = -1;
            return i;
        }
    }
    return -1;
}
