#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndStreamSlot {
    u16 id;
    u16 handle;
} SndStreamSlot;
extern s32 D_00442D44;
/* code */
/* Returns the stream handle registered for sound id, mapped to its channel range (-1 if none). */
s32 func_00110FC0(u16 id)
{
    s32 i;
    s32 handle;

    for (i = 0; i < 17; i++) {
        if (((SndStreamSlot *)D_00442D00)[i].id == id) {
            handle = ((SndStreamSlot *)D_00442D00)[i].handle;
            if (handle < 0x8B) {
                return handle;
            }
            if (handle < 0xFC) {
                return handle - 0x8B;
            }
            if (handle == 0x13E) {
                return 0;
            }
            if (handle < 0x1CA) {
                return handle - 0x13F;
            }
            return handle - 0x1CA;
        }
    }
    return -1;
}
