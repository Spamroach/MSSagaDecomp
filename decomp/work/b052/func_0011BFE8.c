#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 func_0011FEF0(void *atomic);
extern void *func_0011FEC8(void *atomic, s32 flags);
/* code */
/* Atomic callback: sets bit 1 of the atomic's render flags. */
void *func_0011BFE8(void *atomic, void *data)
{
    func_0011FEC8(atomic, (u16)(func_0011FEF0(atomic) | 2));
    return atomic;
}
