#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct Kakunin2Work { Task *win; s32 type; s32 cursor; s32 stat; s32 button; s32 unk14; } Kakunin2Work;
extern Task *D_005984B0;
/* code */
/* Suspends (on != 0) or resumes the open confirmation window. */
s32 Kakunin2_Suspend(s32 on)
{
    Kakunin2Work *work;

    if (D_005984B0 != NULL) {
        work = (Kakunin2Work *)D_005984B0->state;
        if (work->stat != 0) {
            if (on) {
                work->stat = 2;
            } else {
                work->stat = 1;
            }
            return 0;
        }
    }
    return -1;
}
