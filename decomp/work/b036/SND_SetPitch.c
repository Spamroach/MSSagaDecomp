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
/* Sets the two pitch bytes of sound effect slot `slot`. */
s32 SND_SetPitch(u32 slot, u8 pitch6, u8 pitch7)
{
    if (slot < 12) {
        D_00442F00[slot].unk6 = pitch6;
        D_00442F00[slot].unk7 = pitch7;
        return 0;
    }
    return -1;
}
