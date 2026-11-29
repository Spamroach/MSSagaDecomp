#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
/* code */
/* Returns whether a character's face animation is busy (1 also when the character is not found). */
s32 EVPF_PachiCharaGetStat(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;
    s32 busy;

    if (D_0059E1CC == NULL) {
        return 1;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            busy = work->face[i].flags & 0x4000;
            return busy != 0;
        }
    }
    return 1;
}
