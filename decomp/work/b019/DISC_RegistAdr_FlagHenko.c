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
/* Changes the flag of a registered address slot; -1 if the slot is empty. */
s32 DISC_RegistAdr_FlagHenko(s8 slot, s8 flag)
{
    DiscRegistAdr *entry = &D_003D78B8[slot];

    if (entry->adr == 0) {
        return -1;
    }
    entry->flag = flag;
    return 1;
}
