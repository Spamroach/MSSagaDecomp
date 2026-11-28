#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndStreamSlot {
    u16 id;
    u16 handle;
} SndStreamSlot;
extern s32 D_00442D44;
/* code */
/* Removes sound id from the stream slot table (0 on success, -1 if it was not there). */
s32 func_00111040(u16 id)
{
    s32 i;

    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == id) {
            ((SndStreamSlot *)D_00442D00)[i].id = 0xFFFF;
            ((SndStreamSlot *)D_00442D00)[i].handle = 0xFFFF;
            D_00442D44--;
            return 0;
        }
    }
    return -1;
}
