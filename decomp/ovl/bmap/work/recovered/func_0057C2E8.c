#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
void func_0057C2E8(void)
{
    EvpfPachiWork *work = (EvpfPachiWork *)D_0059AD24->state;
    s32 i;
    for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
        LFaceAnimBuf *face = LFaceAnimGetBuf(work->slot[i].handle);
        s32 model = face->handle;
        LFaceAnimSetDefaultBuf(work->slot[i].handle);
        face->handle = model;
        B3D_GetModel(model)->unk54 = 0;
    }
}
