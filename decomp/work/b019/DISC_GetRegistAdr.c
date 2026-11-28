#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscRegistAdr {
    s32 adr;
    s8 flag;
    u8 pad5[3];
} DiscRegistAdr;
extern DiscRegistAdr D_003D78B8[1];
/* code */
/* Returns the address registered in a slot. */
s32 DISC_GetRegistAdr(s8 slot)
{
    return D_003D78B8[slot].adr;
}
