#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef void (*SesModelCallback)(void);
extern SesModelCallback D_005DE418[][20];
/* code */
/* Registers `callback` in the first free callback slot of battle model `slot`; returns its index or 0xFF. */
u8 SES_SetModelCallback(u8 slot, SesModelCallback callback)
{
    u8 i;

    for (i = 0; i < 20; i++) {
        if (D_005DE418[slot][i] == 0) {
            D_005DE418[slot][i] = callback;
            return i;
        }
    }
    return 0xFF;
}
