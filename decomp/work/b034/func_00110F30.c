#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndStreamSlot {
    u16 id;
    u16 handle;
} SndStreamSlot;
extern s32 D_00442D44;
/* code */
/* Registers a stream handle for sound id in the stream slot table (0 if registered or already there, -1 if full). */
s32 func_00110F30(u16 id, u16 handle)
{
    s32 i;

    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == id) {
            return 0;
        }
    }
    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == 0xFFFF) {
            ((SndStreamSlot *)D_00442D00)[i].id = id;
            ((SndStreamSlot *)D_00442D00)[i].handle = handle;
            D_00442D44++;
            return 0;
        }
    }
    return -1;
}
