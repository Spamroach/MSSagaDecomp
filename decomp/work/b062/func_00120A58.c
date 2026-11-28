#include "common.h"
#include "game_decls.h"
/* decls */
extern u16 func_0011FEF0(void *atomic);
extern void *func_0011FEC8(void *atomic, s32 flags);
/* code */
/* Atomic iterator callback: copies mask bits 0/1 into the atomic's B3D flag bits 3/4. */
void *func_00120A58(void *atomic, s32 *mask)
{
    s32 bits = *mask;
    u16 flags = func_0011FEF0(atomic);

    if (bits & 1) {
        flags |= 8;
    } else {
        flags &= ~8;
    }
    if (bits & 2) {
        flags |= 0x10;
    } else {
        flags &= ~0x10;
    }
    func_0011FEC8(atomic, flags);
    return atomic;
}
