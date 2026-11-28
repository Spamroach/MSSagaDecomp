#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndSeSlot {
    s32 volume;
    s16 seNo;
    u8 unk6;
    u8 unk7;
    u8 key;
    u8 state;
    u8 panpot;
    u8 padB;
} SndSeSlot;
extern SndSeSlot D_00442F00[];
/* code */
/* Returns 1 when every sound effect slot is idle, else 0. */
s32 SND_AllStopChk(void)
{
    s32 i;

    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].state != 0) {
            return 0;
        }
    }
    return 1;
}
