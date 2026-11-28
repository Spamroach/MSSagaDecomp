#include "common.h"
#include "game_decls.h"
/* decls */
typedef s32 (*SwefBlurStateFunc)(u8 *state);
extern SwefBlurStateFunc D_00285BA0[];
/* code */
/* Blur task body: runs the current state handler until one returns 1. */
void func_00105038(Task *task)
{
    while (D_00285BA0[*(s16 *)task->state](task->state) != 1) {
    }
}
