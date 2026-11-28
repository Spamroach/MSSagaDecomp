#include "common.h"
#include "game_decls.h"
/* decls */
extern u16 func_0011FEF0(void *atomic);
extern void *func_0011FEC8(void *atomic, s32 flags);
/* code */
/* Atomic iterator callback: sets or clears flag bit 2 of the atomic's B3D flags. */
void *func_00120AF8(void *atomic, s32 *enable)
{
    s32 on = *enable;
    u16 flags = func_0011FEF0(atomic);

    if (on) {
        flags |= 4;
    } else {
        flags &= ~4;
    }
    func_0011FEC8(atomic, flags);
    return atomic;
}
