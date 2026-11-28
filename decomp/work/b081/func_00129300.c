#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 g_oddeven;
/* code */
/* Returns 0 when the vsync value is 1 on an odd field, otherwise a nonzero value (1). */
s32 func_00129300(void)
{
    s32 vsync = SYS_GetVsyncVal();

    if (vsync == 1) {
        /* The original restores $ra twice: once in the delay slot of the "vsync != 1" branch and again
           after this block. gcc's delay-slot pass always merges the two (try_merge_delay_insns) unless
           something it cannot look through sits in this block; an empty asm statement is the only such
           thing that emits no code (about 125 plain C shapes were tried and all lose the second restore). */
        __asm__("");
        return g_oddeven == 0 ? vsync : 0;
    }
    return 1;
}
