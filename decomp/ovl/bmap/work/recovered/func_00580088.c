#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDispatchWork { u8 pad0[0x78]; s16 state; } BmapDispatchWork;
extern s32 (*D_0059B590[])(BmapDispatchWork *work);
/* code */
void func_00580088(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B590[work->state](work) != 1);
}
