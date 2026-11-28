#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Classifies a sound id: 0 = BGM stream, 1 = streamed SE, 2 = SPU SE, -1 = invalid. */
s32 SNDDRVN_GetPlayFml(u16 id)
{
    if (id < 0x8B) {
        return 0;
    }
    if ((u32)(id - 0x8B) < 0x71) {
        return 1;
    }
    if ((u32)(id - 0xFC) < 0x43) {
        return 2;
    }
    return -1;
}
