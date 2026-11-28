#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00285894;
extern Task *D_00285898;
/* code */
/* Pauses (pause != 0) or resumes the active fade task; returns 0 if no fade is active. */
s32 SWEF_FadePause(s32 pause)
{
    Task *task;

    if ((task = D_00285894) == NULL && (task = D_00285898) == NULL) {
        return 0;
    }
    if (pause) {
        *(u16 *)(task->state + 4) |= 0x8000;
    } else {
        *(u16 *)(task->state + 4) &= 0x7FFF;
    }
    return 1;
}
