#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscRegistAdr {
    s32 adr;
    u8 flag;
    u8 pad5[3];
} DiscRegistAdr;
extern DiscRegistAdr D_003D78B8[1];
/* code */
/* Validates a registered-address handle (0xFFFFFFF0/1): returns its slot, -2 if unregistered, -1 if not a handle. */
s32 func_0010BE78(u32 handle)
{
    s32 slot;

    if (handle + 0x10 >= 2) {
        return -1;
    }
    slot = *(u8 *)handle & 0xF;
    if (D_003D78B8[slot].adr == 0) {
        return -2;
    }
    return slot;
}
