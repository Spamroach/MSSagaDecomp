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
/* Clears a registered address slot. */
void DISC_FreeRegistAdr(s8 slot)
{
    D_003D78B8[slot].adr = 0;
    D_003D78B8[slot].flag = 0;
}
