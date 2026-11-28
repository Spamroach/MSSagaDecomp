#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; u8 pad4[0x64]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u8 pad6[2]; u16 flags; u16 sleepTime; u8 padC[6]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
/* code */
/* Returns the model handle of a character's face animation, or -1. */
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
            return work->slot[i].handle;
        }
    }
    return -1;
}
