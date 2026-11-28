#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_0059E1CC;
typedef struct EvpfPachiChara { s32 charaNo; u8 pad4[0x64]; } EvpfPachiChara;
typedef struct EvpfPachiSlot { s32 handle; s16 state; u8 pad6[2]; u16 flags; u16 sleepTime; u8 padC[6]; s16 unk12; u8 pad14[8]; } EvpfPachiSlot;
typedef struct EvpfPachiWork { EvpfPachiChara chara[12]; u8 pad4E0[0x68]; EvpfPachiSlot slot[12]; } EvpfPachiWork;
/* code */
/* Puts a character's blink/face animation to sleep (sleep != 0, for `time`) or wakes it up. */
void EVPF_PachiCharaSleep(s32 charaNo, s32 time, s32 sleep)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_0059E1CC != NULL) {
        work = (EvpfPachiWork *)D_0059E1CC->state;
        for (i = 0; i < 12; i++) {
            if (charaNo == work->chara[i].charaNo) {
                if (sleep != 0) {
                    if (work->slot[i].flags & 0x4000) {
                        return;
                    }
                    work->slot[i].sleepTime = time;
                    work->slot[i].flags |= 0x8000;
                } else {
                    work->slot[i].state = 5;
                    work->slot[i].flags &= 0x3FFF;
                }
                return;
            }
        }
    }
}
