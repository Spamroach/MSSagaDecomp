#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSlot { s32 id; u8 work[0x100]; } MeffectSlot;
typedef struct MeffectObjWork { u8 stat; u8 prio; u8 pad2[6]; B3dV3d pos; f32 scale; } MeffectObjWork;
typedef struct MeffectUnitWork { u8 stat; u8 pad1[3]; s16 unitNo; u8 pad6[2]; MeffectObjWork part; } MeffectUnitWork;
extern MeffectSlot D_00654DD8[20];
extern s32 D_005A3670[][5];
extern void (*D_00598500[])(s32 part, void *work);
extern s32 FMAP_getModelHandle(s16 id);
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Effect on a unit's map model: scales it by the unit's size (units below 0x3FC), follows the model's node 3, then runs its part. */
void func_00566D98(s32 slot)
{
    MeffectUnitWork *work;
    MeffectObjWork *part;
    s32 effectNo;
    s16 unitNo;
    s32 handle;
    B3dMatrix16 *ltm;

    effectNo = D_00654DD8[slot].id;
    work = (MeffectUnitWork *)D_00654DD8[slot].work;
    part = &work->part;
    unitNo = work->unitNo;
    if (work->stat == 0) {
        part->stat = 0;
        part->prio = 0;
        if (unitNo >= 0x3FC) {
            part->scale = 1.0f;
        } else {
            part->scale = GLB_DATA->unk1BAE8[(s16)(unitNo - 0x2EE)].unk20 / 10.0f;
        }
        work->stat = 1;
    }
    if (work->stat == 1) {
        handle = FMAP_getModelHandle(unitNo);
        if (handle != -1) {
            ltm = RwMatrixCreate();
            B3D_ModelGetLTM(handle, 3, (B3dAlignedMatrix *)ltm);
            part->pos = ltm->m.pos;
            RwMatrixDestroy(ltm);
        } else {
            func_005674B8("objectID error\n");
        }
    }
    if (work->stat == 0xFE) {
        if (part->stat != 0xFF) {
            part->stat = 0xFE;
        }
        work->stat = 0xFF;
    }
    D_00598500[D_005A3670[effectNo][0]](D_005A3670[effectNo][0], part);
}
