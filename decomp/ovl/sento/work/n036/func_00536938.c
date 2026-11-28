#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesBlurSlot { u8 flags; u8 pad1[3]; u32 startType; u32 stopType; u16 time; u16 delay; } SesBlurSlot;
extern SesBlurSlot D_005DD950[10];
/* code */
/* Queues a timed blur effect (start type, stop type, duration, delay) in the first free blur slot. */
void func_00536938(u32 startType, u32 stopType, u16 time, u16 delay)
{
    SesBlurSlot *slot = D_005DD950;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (!(slot->flags & 1)) {
            slot->flags |= 1;
            slot->startType = startType;
            slot->stopType = stopType;
            slot->time = time;
            slot->delay = delay;
            break;
        }
    }
}
