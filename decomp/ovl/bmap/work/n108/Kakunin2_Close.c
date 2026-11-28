#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct Kakunin2Work { Task *win; s32 type; s32 cursor; s32 stat; s32 button; s32 unk14; } Kakunin2Work;
extern Task *D_005984B0;
/* code */
/* Closes the two-choice confirmation window: flags its window for closing and deletes the task. */
s32 Kakunin2_Close(void)
{
    Kakunin2Work *work;

    if (D_005984B0 != NULL) {
        work = (Kakunin2Work *)D_005984B0->state;
        *work->win->state = 1;
        work->stat = 0;
        SYS_DelTask(D_005984B0);
        D_005984B0 = NULL;
        return 0;
    }
    return -1;
}
