#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
typedef struct ConfigWindowWork { s8 unk0; s8 cursor; s8 values[9]; s8 saved[9]; s8 unk14; s8 blinkDir[2]; s8 blink[2]; s8 unk19; s8 unk1A; s8 unk1B; s32 mode; s32 unk20; Task *unk24; } ConfigWindowWork;
extern Task *D_0061EDB0;
/* code */
/* Returns the config window's current cursor row. */
s32 GM_GetJotaiBigFGMap(void)
{
    return ((ConfigWindowWork *)D_0061EDB0->state)->cursor;
}
