#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefFadeWork { s16 speed; u16 count; u16 flags; s16 delay; } SwefFadeWork;
extern s32 D_002858A0;
extern void func_00104BD0(void);
extern s32 SWEF_RemoveColWnd(s32 id);
/* code */
/* Ends a fade task: removes its window, clears its slot and deletes the fade camera. */
void func_00104FB8(Task *task)
{
    SwefFadeWork *work;

    if (task != NULL) {
        work = (SwefFadeWork *)task->state;
        SWEF_RemoveColWnd(work->speed < 0 ? 0x6B4 : 0x6B5);
        if (work->speed < 0) {
            D_00285894 = NULL;
        } else {
            D_00285898 = NULL;
        }
        SYS_DelTask(task);
        D_002858A0 = 3;
        func_00104BD0();
    }
}
