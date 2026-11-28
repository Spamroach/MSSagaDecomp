#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 LFaceAnimGetBuf();
typedef struct EvpfPakMorph { u8 pad0[0x40]; s32 flags; } EvpfPakMorph;
typedef struct EvpfPakModel { u8 pad0[0x448]; EvpfPakMorph morph[4]; } EvpfPakModel;
extern void func_0057B4C0(s32 handle);
/* code */
void func_0057B4C0(s32 handle)
{
    EvpfPakModel *model;
    s32 i;

    model = (EvpfPakModel *)LFaceAnimGetBuf(handle);
    for (i = 3; i >= 0; i--) {
        model->morph[i].flags = 0;
    }
}
