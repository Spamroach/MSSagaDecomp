#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0056CA10(void);
/* code */
/* Detaches the face animation callback from every registered character model. */
void func_0056CA10(void)
{
    EvpfPachiWork *work = (EvpfPachiWork *)D_0059E1CC->state;
    s32 i;

    for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
        LFaceAnimBuf *face = (LFaceAnimBuf *)func_0(work->face[i].faceNo);
        s32 model = face->handle;

        func_0(work->face[i].faceNo);
        face->handle = model;
        B3D_GetModel(model)->unk54 = 0;
    }
}
