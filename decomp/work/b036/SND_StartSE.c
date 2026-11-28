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
extern s32 D_00443090;
extern s8 D_00285E20[];
/* code */
/* Starts sound effect `seNo` on key `key`: reuses the slot already holding it, else takes a free slot. */
s32 SND_StartSE(s16 seNo, u8 key)
{
    s32 i;

    seNo += D_00443090;
    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].seNo == seNo && D_00442F00[i].key == key) {
            D_00442F00[i].volume = D_00285E20[seNo - D_00443090];
            D_00442F00[i].unk6 = 0x40;
            D_00442F00[i].panpot = 0x40;
            D_00442F00[i].unk7 = 1;
            D_00442F00[i].state = 1;
            return i;
        }
    }
    for (i = 0; i < 12; i++) {
        if (D_00442F00[i].state == 0) {
            D_00442F00[i].volume = D_00285E20[seNo - D_00443090];
            D_00442F00[i].seNo = seNo;
            D_00442F00[i].key = key;
            D_00442F00[i].unk6 = 0x40;
            D_00442F00[i].panpot = 0x40;
            D_00442F00[i].unk7 = 1;
            D_00442F00[i].state = 1;
            return i;
        }
    }
    return -1;
}
