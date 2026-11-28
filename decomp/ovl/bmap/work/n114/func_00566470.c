#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
typedef struct MeffectObjExWork { u8 stat; u8 prio; u8 pad2[2]; s32 frame; B3dV3d pos; f32 scale; u8 pad18[8]; } MeffectObjExWork;
typedef struct MeffectModelExWork { u8 stat; u8 tex; u8 prio; u8 unk3; u8 pad4[8]; B3dV3d pos; u8 pad18[8]; } MeffectModelExWork;
typedef struct MeffectParamExWork { u8 stat; u8 prio; u8 pad2[6]; B3dV3d pos; s32 param; u8 pad18[8]; } MeffectParamExWork;
typedef union MeffectPartSlot { MeffectObjExWork obj; MeffectModelExWork model; MeffectParamExWork param; } MeffectPartSlot;
typedef struct MeffectSevenWork { u8 stat; u8 prio; u8 unk2; u8 unk3; s32 frame; B3dV3d pos; MeffectPartSlot part[7]; } MeffectSevenWork;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
extern u8 D_005A49B0[];
/* code */
/* Effect with seven parts at one position: parts 1-4 restart at frames 13/28/42/1 of a 60-frame cycle. */
void func_00566470(s32 slot)
{
    u8 kind[7] = { 0, 1, 1, 1, 1, 2, 3 };
    MeffectSevenWork *work;
    MeffectModelExWork *ring;
    MeffectObjExWork *flash;
    s32 effectNo;
    s32 handler;
    s32 i;

    effectNo = D_00654DD8[slot].id;
    work = (MeffectSevenWork *)D_00654DD8[slot].work;
    if (work->stat == 0) {
        MeffectModelExWork *first = &work->part[0].model;

        first->stat = 0;
        first->tex = work->prio;
        first->prio = work->unk2;
        first->pos = work->pos;
        for (i = 1; i < 5; i++) {
            MeffectObjExWork *obj = &work->part[i].obj;
            obj->stat = 0;
            first->prio = work->unk2; /* the original rewrites part 0 here, not part i */
            obj->pos = work->pos;
        }
        ring = &work->part[5].model;
        flash = &work->part[6].obj;
        ring->stat = 0;
        ring->tex = work->unk2;
        ring->prio = work->unk3;
        ring->unk3 = work->prio;
        ring->pos = work->pos;
        flash->stat = 0;
        flash->prio = work->unk2;
        flash->pos = work->pos;
        flash->scale = 1.0f;
        for (i = 0; i < sizeof(kind); i++) {
            handler = D_005A3670[effectNo][kind[i]];
            D_00598500[handler](handler, &work->part[i]);
        }
        work->frame = 0;
        work->stat = 1;
    }
    if (work->stat == 1) {
        flash = &work->part[6].obj;
        work->part[0].model.pos = work->pos;
        for (i = 1; i < 5; i++) {
            work->part[i].obj.pos = work->pos;
        }
        work->part[5].model.pos = work->pos;
        work->part[6].obj.pos = work->pos;
        flash->scale = 1.0f;
        for (i = 0; i < 4; i++) {
            if (work->frame == D_005A49B0[i]) {
                MeffectObjExWork *obj = &work->part[1 + i].obj;
                obj->stat = 2;
                obj->frame = 0;
            }
        }
        for (i = 0; i < sizeof(kind); i++) {
            handler = D_005A3670[effectNo][kind[i]];
            D_00598500[handler](handler, &work->part[i]);
        }
        work->frame++;
        work->frame = work->frame % 60;
    }
    if (work->stat == 0xFE) {
        for (i = 0; i < sizeof(kind); i++) {
            work->part[i].obj.stat = 0xFE;
            handler = D_005A3670[effectNo][kind[i]];
            D_00598500[handler](handler, &work->part[i]);
        }
        work->stat = 0xFF;
    }
}
