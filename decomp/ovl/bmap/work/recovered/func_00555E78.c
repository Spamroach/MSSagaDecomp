#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapEventFlagWork { s32 *words; u8 pad4[10]; s16 state; } BmapEventFlagWork;
/* code */
s32 func_00555E78(BmapEventFlagWork *work)
{
    if (work->state == 1) {
        work->words[1] |= 0x01000000;
    }
    return 0;
}
