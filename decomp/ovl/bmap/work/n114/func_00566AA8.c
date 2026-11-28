#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
typedef struct MeffectObjWork { u8 stat; u8 prio; u8 pad2[6]; B3dV3d pos; f32 scale; } MeffectObjWork;
typedef struct MeffectUnit3Work { u8 stat; u8 pad1; u16 frame; s16 unitNo; u8 pad6[2]; MeffectObjWork part[3]; } MeffectUnit3Work;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
extern s32 FMAP_getModelHandle(s16 id);
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Effect with three parts on nodes 3/11/21 of a unit's model: each part starts and stops at its own frame and follows its node. */
void func_00566AA8(s32 slot)
{
    s32 timing[3][2] = { { 0, 125 }, { 4, 129 }, { 8, 133 } };
    s32 nodes[3] = { 3, 11, 21 };
    MeffectUnit3Work *work;
    MeffectObjWork *part;
    s32 effectNo;
    s16 unitNo;
    s32 handle;
    B3dMatrix16 *ltm;
    u16 *frame;
    s32 i;

    effectNo = D_00654DD8[slot].id;
    work = (MeffectUnit3Work *)D_00654DD8[slot].work;
    unitNo = work->unitNo;
    frame = &work->frame;
    part = work->part;
    if (work->stat == 0) {
        *frame = 0;
        for (i = 0; i < 3; i++) {
            part[i].prio = 0;
            if (unitNo >= 0x3FC) {
                part[i].scale = 1.0f;
            } else {
                part[i].scale = GLB_DATA->unk1BAE8[(s16)(unitNo - 0x2EE)].unk20 / 10.0f;
            }
            part[i].stat = 0xFF;
        }
        work->stat = 1;
    }
    if (work->stat == 1) {
        ltm = RwMatrixCreate();
        for (i = 0; i < 3; i++) {
            if (timing[i][0] == *frame) {
                part[i].stat = 0;
            } else if (timing[i][1] == *frame) {
                part[i].stat = 0xFE;
            }
            handle = FMAP_getModelHandle(unitNo);
            if (handle != -1) {
                B3D_ModelGetLTM(handle, nodes[i], (B3dAlignedMatrix *)ltm);
                part[i].pos = ltm->m.pos;
            } else {
                func_005674B8("objectID error\n");
            }
        }
        RwMatrixDestroy(ltm);
        if (*frame < 0xFFFF) {
            (*frame)++;
        }
    }
    if (work->stat == 0xFE) {
        for (i = 0; i < 3; i++) {
            if (part[i].stat != 0xFF) {
                part[i].stat = 0xFE;
            }
        }
        work->stat = 0xFF;
    }
    for (i = 0; i < 3; i++) {
        D_00598500[D_005A3670[effectNo][i]](D_005A3670[effectNo][i], &part[i]);
    }
}
