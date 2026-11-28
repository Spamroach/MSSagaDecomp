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
/* Registers an address in the first free slot; returns the slot or -1. */
s32 DISC_RegistAdr(s32 adr)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_003D78B8[i].adr == 0) {
            D_003D78B8[i].adr = adr;
            D_003D78B8[i].flag = 0;
            return i;
        }
    }
    return -1;
}
