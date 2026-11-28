#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 func_0();
typedef struct EvpfPakMorph { u8 pad0[0x40]; s32 flags; } EvpfPakMorph;
typedef struct EvpfPakModel { u8 pad0[0x448]; EvpfPakMorph morph[4]; } EvpfPakModel;
extern void func_0056BBE8(s32 handle);
/* code */
/* Clears the four lip-sync morph channels of a model. */
void func_0056BBE8(s32 handle)
{
    EvpfPakModel *model;
    s32 i;

    model = (EvpfPakModel *)func_0(handle);
    for (i = 3; i >= 0; i--) {
        model->morph[i].flags = 0;
    }
}
