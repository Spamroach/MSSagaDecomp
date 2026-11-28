#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
/* code */
/* Runs every part handler of the effect in a slot (up to 5 parts, list ends at -1), all on the same work buffer. */
void func_005669D8(s32 slot)
{
    u32 i;
    s32 *parts;
    s32 part;

    parts = D_005A3670[D_00654DD8[slot].id];
    for (i = 0; i < 5 && (part = parts[i]) != -1; i++) {
        D_00598500[part](part, D_00654DD8[slot].work);
    }
}
