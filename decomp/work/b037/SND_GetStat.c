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
typedef struct SndRpcClient {
    u8 pad0[0x40];
    s32 unk40;
} SndRpcClient;
extern SndSeSlot D_00442F00[];
extern SndRpcClient D_00442FC0;
extern s32 SND_ExecRPC(SndRpcClient *client, u32 cmd, s32 arg);
/* code */
/* Returns the playback state of a sound slot, asking the IOP driver while the slot is playing. */
s32 SND_GetStat(s32 slot)
{
    SndSeSlot *s;

    if ((u32)slot >= 12) {
        return -1;
    }
    s = &D_00442F00[slot];
    if (s->state == 2) {
        u8 id = s->key;

        for (;;) {
            D_00442FC0.unk40 = -2;
            SND_ExecRPC(&D_00442FC0, 0x80000012, id);
            if (D_00442FC0.unk40 < -1) {
                continue;
            }
            switch (D_00442FC0.unk40) {
            case -1:
                return 5;
            case 0:
                return 0;
            case 16:
                return 1;
            case 32:
                return 2;
            case 48:
                return 4;
            }
        }
    }
    switch ((D_00442F00 + slot)->state) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 3:
        return 4;
    case 4:
        return 5;
    }
    return -1;
}
