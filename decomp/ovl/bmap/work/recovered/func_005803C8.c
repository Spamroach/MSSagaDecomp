#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDispatchWork { u8 pad0[0x78]; s16 state; } BmapDispatchWork;
extern s32 (*D_0059B598[])(BmapDispatchWork *work);
/* code */
void func_005803C8(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B598[work->state](work) != 1);
}
