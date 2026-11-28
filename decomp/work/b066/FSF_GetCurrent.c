#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct FsfCurrentWork { FsfImage *image; FsfCurrent cur; } FsfCurrentWork;
extern FsfCurrentWork D_004431E0;
/* code */
/* Returns the current font drawing state. */
FsfCurrent *FSF_GetCurrent(void)
{
    return &D_004431E0.cur;
}
