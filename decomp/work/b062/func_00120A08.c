#include "common.h"
#include "game_decls.h"
/* decls */
extern u16 func_0011FEF0(void *atomic);
extern void *func_0011FEC8(void *atomic, s32 flags);
/* code */
/* Atomic iterator callback: sets or clears flag bit 0 of the atomic's B3D flags. */
void *func_00120A08(void *atomic, s32 *enable)
{
    s32 on = *enable;
    u16 flags = func_0011FEF0(atomic);

    if (on) {
        flags |= 1;
    } else {
        flags &= ~1;
    }
    func_0011FEC8(atomic, flags);
    return atomic;
}
