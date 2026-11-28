#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 func_00110FC0(u16 id);
/* code */
/* Returns the stream/voice handle registered for sound id. */
s32 SNDDRV_GetHandle(u16 id)
{
    return func_00110FC0(id);
}
