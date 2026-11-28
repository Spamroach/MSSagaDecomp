#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapBunkatsu { s8 state; s8 group; s16 fileNo; s16 unk4; s8 readId; s8 msSlot; s16 msNo; s16 model; s16 index; } FmapBunkatsu;
extern FmapBunkatsu FMAP_glb_bunkatsu[64];
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[2]; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 evList; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 no);
typedef struct FmapCustomMs { u8 used; u8 pad1[0x13]; s16 group; u8 pad16[0xA]; s16 msNo; s16 model; s16 eyeModel; s16 eyeLight; f32 eyeScale; u8 pad2C[0x24]; s16 anim; u8 pad52[2]; s16 nextAnim; u8 pad56[6]; f32 animTime; u8 pad60[4]; f32 nextAnimTime; u8 pad68[4]; f32 animSpeed; f32 animScale; u8 pad74[0x10]; } FmapCustomMs;
extern FmapCustomMs FMAP_glb_customMsModel[6];
extern s8 FMAP_glb_customMsEye[6];
typedef struct FmapNpcEntry { u16 type; u16 cond; u16 flags; s16 id; s16 msNo; u8 padA[2]; f32 unkC; u8 pad10[4]; f32 radius; f32 pos[3]; u8 pad24[0xC]; f32 ofs[3]; u16 flags2; u8 pad3E[0xC]; s16 face0; u8 pad4C[4]; s16 face1; u8 pad52[0xC]; s16 obj0; s16 obj1; u8 pad62[0x20]; s8 objStart; s8 objNum; u8 pad84[0x28]; } FmapNpcEntry;
typedef struct FmapNpcBlock { u8 pad0[0x10]; u16 cond[4]; u8 pad18[0x18]; s16 entryNum; s16 gateNum; FmapNpcEntry entry[1]; } FmapNpcBlock;
extern void FMAP_NpcDelete(FmapNpcBlock *block);
typedef struct FmapGroupObj { u8 pad0[0x14]; s16 group; u8 pad16[2]; s16 encGroup; } FmapGroupObj;
extern void *func_00533FF8(s32 handle);
extern s32 func_00534038(s32 handle);
extern s32 func_00534040(s32 handle);
extern void func_005340C8(s32 *list, void *obj);
extern void func_00533CF0(s32 handle);
extern void func_0052DF90(void *mdl);
extern void func_00533320(s32 handle);
extern void FMAP_DISC_ReadCancel(s16 readId, s16 fileId);
extern void LDMS_SceneSetModel(u8 no, s8 disp);
extern void FMAP_LDMS_RemoveModel(u8 no);
extern s32 openMsModel2(s16 id, s16 msNo, s16 scene, s16 flags);
/* code */
/* Releases what split-load slot `no` holds (file, objects of its group, MS model) and sets it up for file `fileNo` / MS `msNo`. */
void func_0052F7D8(s16 no, s32 fileNo, s16 msNo, s16 arg3)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapBunkatsu *slot;
    FmapGroupObj *obj;
    FmapCustomMs *cms;
    B3dModelParam *model;
    s32 handle;
    s16 i;
    s16 flags;
    s32 ms;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    map = FMAP_maddress(work->unk68);
    slot = &FMAP_glb_bunkatsu[no];
    switch (slot->state) {
    case 2:
        if (DISC_ReadEndChk(slot->readId) != 1) {
            FMAP_DISC_ReadCancel(slot->readId, slot->fileNo);
        } else {
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        }
        slot->state = 1;
        break;
    case 3:
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        /* fallthrough */
    case 4:
        for (handle = map->hitList; !func_00534038(handle); ) {
            obj = func_00533FF8(handle);
            handle = func_00534040(handle);
            if (obj->group == slot->group) {
                func_005340C8(&map->hitList, obj);
                func_00533CF0((s32)obj);
            }
        }
        for (handle = map->evList; !func_00534038(handle); ) {
            obj = func_00533FF8(handle);
            handle = func_00534040(handle);
            if (obj->group == slot->group) {
                func_005340C8(&map->evList, obj);
                func_00533CF0((s32)obj);
            }
        }
        for (handle = map->mdlList; !func_00534038(handle); ) {
            obj = func_00533FF8(handle);
            handle = func_00534040(handle);
            if (obj->group == slot->group) {
                func_005340C8(&map->mdlList, obj);
                func_0052DF90(obj);
                func_00533CF0((s32)obj);
            }
        }
        for (handle = map->unk88; !func_00534038(handle); ) {
            obj = func_00533FF8(handle);
            handle = func_00534040(handle);
            if (obj->group == slot->group) {
                func_005340C8(&map->unk88, obj);
                FMAP_NpcDelete((FmapNpcBlock *)obj);
                func_00533CF0((s32)obj);
            }
        }
        for (handle = map->encList; !func_00534038(handle); ) {
            obj = func_00533FF8(handle);
            handle = func_00534040(handle);
            if (obj->encGroup == slot->group) {
                func_005340C8(&map->encList, obj);
                func_00533CF0((s32)obj);
            }
        }
        /* fallthrough */
    case 0:
        slot->state = 1;
        break;
    case 8:
        model = (B3dModelParam *)B3D_GetModel(slot->model);
        model->flags &= ~3;
        model->animHn[0] = -1;
        model->animHn[1] = -1;
        model->animParam[0] = 0.0f;
        model->animParam[1] = 0.0f;
        model->animParam[2] = 0.0f;
        model->animParam[3] = 0.0f;
        LDMS_SceneSetModel(slot->model, -1);
        if (slot->model != 1) {
            if (slot->model > 0) {
                if (slot->model < 4) {
                    FMAP_LDMS_RemoveModel(slot->model);
                }
            }
        }
        cms = &FMAP_glb_customMsModel[slot->msSlot];
        if (cms->eyeModel != -1) {
            func_00533320(cms->eyeModel & 0x7FFF);
            cms->eyeModel = -1;
        }
        func_005340C8(&FMAP_maddress(work->unk68)->mdlList, &FMAP_glb_customMsModel[slot->msSlot]);
        FMAP_glb_customMsModel[slot->msSlot].used = 0;
        FMAP_glb_customMsModel[slot->msSlot].msNo = -1;
        FMAP_glb_customMsEye[slot->msSlot] = -1;
        slot->state = 1;
        FMAP_glb_customMsModel[slot->msSlot].model = -1;
        break;
    }
    slot->fileNo = fileNo;
    slot->unk4 = arg3;
    if (msNo != -1) {
        for (i = 0; i < 3 && FMAP_glb_customMsModel[i].used; i++) {
        }
        if ((u16)(msNo - 0x40C) <= 10) {
            flags = 0x27;
        } else if ((u16)(msNo - 0x446) <= 5) {
            flags = 0x17;
        } else {
            flags = 7;
        }
        ms = openMsModel2(i, msNo, work->unk58[0], flags);
        slot->msNo = msNo;
        slot->msSlot = ms;
        FMAP_glb_customMsModel[(s8)ms].used = 0x4D;
    } else {
        slot->msSlot = msNo;
    }
    if (slot->fileNo == -1 && slot->msSlot == -1) {
        slot->state = 0;
    }
}
