#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMemWork { u8 pad0[0x14]; u16 handleNum; } FmapMemWork;
extern s32 D_005A6BB0[];
/* code */
/* Stores a block offset in the field memory handle table; handle -1 takes the first free handle from 1 on. */
u16 func_00533F18(s32 offset, s16 handle)
{
    FmapMemWork *work = (FmapMemWork *)FMAP_glb_task_info->state;
    s32 *table = D_005A6BB0;
    s16 i;

    if (handle == -1) {
        for (i = 1; i < work->handleNum; i++) {
            if (table[i] == -1) {
                break;
            }
        }
        handle = i;
    }
    table[handle] = offset;
    return handle;
}
