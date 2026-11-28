#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndStreamSlot {
    u16 id;
    u16 handle;
} SndStreamSlot;
extern SndStreamSlot D_00442D00[17];
extern s32 D_00442D44;
/* code */
/* Returns whether the stream slot count is within the table size. */
s32 func_00111098(void)
{
    return (u32)D_00442D44 < 17;
}
