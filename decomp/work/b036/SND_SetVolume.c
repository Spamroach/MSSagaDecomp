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
/* Sets the volume of sound effect slot `slot`. */
s32 SND_SetVolume(u32 slot, s32 volume)
{
    if (slot < 12) {
        D_00442F00[slot].volume = volume;
        return 0;
    }
    return -1;
}
