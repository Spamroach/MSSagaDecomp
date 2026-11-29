#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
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
                    if (work->face[i].flags & 0x4000) {
                        return;
                    }
                    work->face[i].wait = time;
                    work->face[i].flags |= 0x8000;
                } else {
                    work->face[i].state = 5;
                    work->face[i].flags &= 0x3FFF;
                }
                return;
            }
        }
    }
}
