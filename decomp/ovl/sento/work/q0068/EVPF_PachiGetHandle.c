#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns the face-animation handle of a character, or -1. */
s32 EVPF_PachiGetHandle(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_0059E1CC == NULL) {
        return -1;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            return work->face[i].faceNo;
        }
    }
    return -1;
}
