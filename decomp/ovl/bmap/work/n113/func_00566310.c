#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
typedef struct MeffectPairPartWork { u8 stat; u8 prio; u8 pad2[6]; B3dV3d pos; f32 scale; u8 pad18[8]; } MeffectPairPartWork;
typedef struct MeffectPairWork { u8 stat; u8 prio; u8 pad2[2]; s32 x; s32 y; s32 z; MeffectPairPartWork part[2]; s32 frame; } MeffectPairWork;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
/* code */
/* Runs one frame of a two-part map effect: starts/stops both parts at the effect's position and calls their handlers. */
void func_00566310(s32 slot)
{
    MeffectPairWork *work = (MeffectPairWork *)D_00654DD8[slot].work;
    s32 id = D_00654DD8[slot].id;
    MeffectPairPartWork *sub;
    s32 i;
    s32 part;

    if (work->stat == 0) {
        for (i = 0; i < sizeof(work->part) / sizeof(work->part[0]); i++) {
            sub = &work->part[i];
            sub->stat = 0;
            sub->prio = work->prio;
            sub->pos.x = work->x;
            sub->pos.y = work->y;
            sub->pos.z = work->z;
            sub->scale = 1.0f;
        }
        work->stat = 1;
        work->frame = 0;
    } else if (work->stat == 0xFE) {
        for (i = 0; i < sizeof(work->part) / sizeof(work->part[0]); i++) {
            sub = &work->part[i];
            sub->stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    if (work->stat == 1) {
        work->frame++;
    }
    for (i = 0; i < 2; i++) {
        part = D_005A3670[id][i];
        D_00598500[part](part, &work->part[i]);
    }
}
