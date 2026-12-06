#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; union { s16 unk40[4]; struct { s16 pad40[2]; s16 unk44[2]; }; }; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; f32 unk6C; f32 unk70; f32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; u8 unkF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; s16 unk106; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapCustomMs { u8 used; u8 pad1[0x13]; s16 group; u8 pad16[0xA]; s16 msNo; s16 model; s16 eyeModel; s16 eyeLight; f32 eyeScale; u8 pad2C[0x24]; s16 anim; u8 pad52[2]; s16 nextAnim; u8 pad56[6]; f32 animTime; u8 pad60[4]; f32 nextAnimTime; u8 pad68[4]; f32 animSpeed; f32 animScale; u8 pad74[0x10]; } FmapCustomMs;
typedef struct FmapBunkatsuFile { u8 pad0[4]; s32 size; s32 count; s32 ofs[1]; } FmapBunkatsuFile;
extern FmapCustomMs FMAP_glb_gBornModel;
/* code */
/* Steps split-load slot `slot`: reads its file into memory and hands the pieces over, then sets up its MS model and eye model. */
void func_0052F200(FmapBunkatsu *slot)
{
    FmapTaskWork *work;
    FmapBunkatsuFile *file;
    FmapCustomMs *cms;
    B3dModel *model;
    B3dModelParam *param;
    s32 readId;
    s32 count;
    s32 i;
    s32 start;
    s32 size;
    s16 eye;
    s32 handle;
    u8 *data;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
next:
    switch (slot->state) {
    case 0:
    case 4:
        return;
    case 1:
        if (slot->fileNo == -1) {
            if (slot->msSlot == slot->fileNo) {
                slot->state = 0;
                return;
            }
            slot->state = 6;
            goto next;
        }
        if (func_00534C68(slot->fileNo)) {
            return;
        }
        if (FIFO_CheckID(DISC_GetFifoId(slot->fileNo), 0) != 1) {
            readId = FMAP_DISC_RegistReadFile(slot->fileNo, 4, 0xFFFFFFFF);
            if (readId < 0) {
                if (readId >= -2) {
                    return;
                }
            }
            slot->readId = readId;
            slot->state = 2;
            goto next;
        }
        FIFO_CloseMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        slot->index = 0;
        slot->state = 3;
        goto next;
    case 2:
        if (DISC_ReadEndChk(slot->readId) != 1) {
            return;
        }
        FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        slot->index = 0;
        slot->state = 3;
        /* fallthrough */
    case 3:
        file = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        count = file->count;
        FMAP_maddress(work->unk68);
        for (i = slot->index; i < count; i++) {
            start = *(file->ofs + i);
            data = (u8 *)file + start;
            if (i != count - 1) {
                size = *(file->ofs + 1 + i) - start;
            } else {
                size = file->size - start;
            }
            if (work->state == 9 && work->unk108 != 0 && work->unk108 + size > 0x20000) {
                slot->index = i;
                i = -1;
                break;
            }
            func_0052EA70(data, size, slot->group, slot->unk4);
            work->unk108 += size;
        }
        if (i == -1) {
            return;
        }
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        slot->state = 4;
        return;
    case 6:
        if (!waitMsModel(slot->msSlot)) {
            return;
        }
        slot->model = cutMsModel(slot->msSlot);
        ((B3dModelParam *)B3D_GetModel(slot->model))->flags &= ~1;
        FMAP_glb_customMsModel[slot->msSlot] = FMAP_glb_gBornModel;
        cms = &FMAP_glb_customMsModel[slot->msSlot];
        cms->group = slot->group;
        cms->msNo = slot->msNo;
        cms->model = slot->model;
        cms->eyeModel = -1;
        cms->anim = -1;
        cms->nextAnim = -1;
        func_00534060(&FMAP_maddress(work->unk68)->mdlList, (s32)cms);
        if (cms->msNo >= 0x446 && cms->msNo <= 0x44B) {
            FMAP_setEyeLightModel(cms->msNo, 0);
        } else {
            FMAP_setEyeLightModel(cms->msNo, 1);
        }
        slot->state = 8;
        /* fallthrough */
    case 8:
        cms = &FMAP_glb_customMsModel[slot->msSlot];
        eye = cms->eyeModel;
        if (eye != -1) {
            return;
        }
        handle = FMAP_MlHandleSerch(0x3015);
        if (handle == eye) {
            return;
        }
        cms->eyeModel = func_005331F0(handle, -1);
        if (cms->msNo >= 0x2EE && cms->msNo <= 0x3FC) {
            cms->eyeLight = eye;
            cms->eyeScale = 0.1f;
        } else {
            cms->eyeLight = -0x7FFF;
            cms->eyeScale = 0.1f;
        }
        model = B3D_GetModel(cms->eyeModel & 0x7FFF);
        param = (B3dModelParam *)model;
        param->world = work->unk58[0];
        param->flags = 0;
        param->animHn[0] = -1;
        param->animHn[1] = -1;
        param->animParam[0] = 0.0f;
        param->animParam[1] = 0.0f;
        param->animParam[2] = 0.0f;
        param->animParam[3] = 1.0f;
        model->matrix->pos.y = -999999.0f;
        return;
    default:
        return;
    }
}
