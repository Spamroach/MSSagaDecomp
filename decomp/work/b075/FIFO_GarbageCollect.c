#include "common.h"
#include "game_decls.h"
/* decls */
extern void func_00127398(s32 a, s32 b);
/* code */
/* Compacts the FIFO memory pool. */
s32 FIFO_GarbageCollect(void)
{
    func_00127398(0, 0);
    return 0;
}
