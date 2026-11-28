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
/* Sets the pan position of sound effect slot `slot`. */
s32 SND_SetPanpot(u32 slot, u8 panpot)
{
    if (slot < 12) {
        D_00442F00[slot].panpot = panpot;
        return 0;
    }
    return -1;
}
