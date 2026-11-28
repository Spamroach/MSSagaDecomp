#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
/* code */
/* Runs one frame of a single-part map effect: calls the handler of the effect's first part. */
void func_005662A8(s32 slot)
{
    s32 part = D_005A3670[D_00654DD8[slot].id][0];

    D_00598500[part](part, D_00654DD8[slot].work);
}
