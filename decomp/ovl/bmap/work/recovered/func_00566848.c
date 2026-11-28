#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
typedef struct MeffectObjExWork { u8 stat; u8 prio; u8 pad2[2]; s32 frame; B3dV3d pos; f32 scale; u8 pad18[8]; } MeffectObjExWork;
typedef struct MeffectModelExWork { u8 stat; u8 tex; u8 prio; u8 unk3; u8 pad4[8]; B3dV3d pos; u8 pad18[8]; } MeffectModelExWork;
typedef struct MeffectParamExWork { u8 stat; u8 prio; u8 pad2[6]; B3dV3d pos; s32 param; u8 pad18[8]; } MeffectParamExWork;
typedef union MeffectPartSlot { MeffectObjExWork obj; MeffectModelExWork model; MeffectParamExWork param; } MeffectPartSlot;
typedef struct MeffectDuoWork { u8 stat; u8 prio; u8 pad2[6]; B3dV3d pos; s32 param; MeffectPartSlot part[2]; } MeffectDuoWork;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
/* code */
/* Effect with two parts: starts both at the effect's position (second one unscaled), stops both, then runs their handlers. */
void func_00566848(s32 slot)
{
    MeffectDuoWork *work;
    MeffectParamExWork *first;
    MeffectObjExWork *second;
    s32 effectNo;
    s32 i;

    work = (MeffectDuoWork *)D_00654DD8[slot].work;
    first = &work->part[0].param;
    second = &work->part[1].obj;
    effectNo = D_00654DD8[slot].id;
    if (work->stat == 0) {
        first->stat = 0;
        first->prio = work->prio;
        first->pos = work->pos;
        first->param = work->param;
        second->stat = 0;
        second->prio = work->prio;
        work->part[1].obj.pos = work->pos;
        second->scale = 1.0f;
        work->stat = 1;
    }
    if (work->stat == 0xFE) {
        __asm__ volatile ("" : "+r"(second) : : "memory");
        first->pos = work->pos;
        work->part[1].obj.pos = work->pos;
        second->scale = 1.0f;
        for (i = 1; i >= 0; i--) {
            work->part[i].obj.stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    for (i = 0; i < 2; i++) {
        D_00598500[D_005A3670[effectNo][i]](D_005A3670[effectNo][i], &work->part[i]);
    }
}
