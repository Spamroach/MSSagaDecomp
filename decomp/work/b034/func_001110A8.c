#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndStreamSlot {
    u16 id;
    u16 handle;
} SndStreamSlot;
extern s32 D_00442D44;
extern s32 SNDDRV_GetStat(u16 id);
extern s32 func_00111040(u16 id);
/* code */
/* Frees the stream slots of finished streams (status 4) in the low and high handle ranges. */
void func_001110A8(void)
{
    s32 i;

    if (D_00442D44 != 0) {
        for (i = 0; i < 17; i++) {
            if (((SndStreamSlot *)D_00442D00)[i].id != 0xFFFF) {
                u16 handle = ((SndStreamSlot *)D_00442D00)[i].handle;
                s32 id = ((SndStreamSlot *)D_00442D00)[i].id;
                if (handle < 0xFC || (u32)(handle - 0x1CA) < 0x13E) {
                    if (SNDDRV_GetStat(id) == 4) {
                        func_00111040(id);
                    }
                }
            }
        }
    }
}
