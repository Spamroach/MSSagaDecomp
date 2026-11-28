#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapDispatchWork { u8 pad0[0x78]; s16 state; } BmapDispatchWork;
extern s32 (*D_0059B5C0[])(BmapDispatchWork *work);
/* code */
void func_00580B48(Task *task)
{
    BmapDispatchWork *work;

    do {
        work = (BmapDispatchWork *)task->state;
    } while (D_0059B5C0[work->state](work) != 1);
}
