#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; u8 pad4[0x64]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u8 pad6[2]; u16 flags; u16 sleepTime; u8 padC[6]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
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
            busy = work->slot[i].flags & 0x4000;
            return busy != 0;
        }
    }
    return 1;
}
