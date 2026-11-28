#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef void (*SesModelCallback)(void);
extern SesModelCallback D_005DE788[20];
/* code */
/* Registers a funnel callback in the first free of the 20 slots; returns the slot or 0xFF when all are used. */
u8 SES_SetFunnelCallback(SesModelCallback callback)
{
    u8 i;

    for (i = 0; i < 20; i++) {
        if (D_005DE788[i] == NULL) {
            D_005DE788[i] = callback;
            return i;
        }
    }
    return 0xFF;
}
