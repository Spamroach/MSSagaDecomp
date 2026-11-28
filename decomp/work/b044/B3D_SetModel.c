#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dModel { struct B3dModel *next; B3dRwClump *clump; s8 unk8; u8 pad9; s16 parent; s16 jointNode; s16 unkE; B3dRwFrame *parentFrame; B3dRwMatrix *matrix; s32 hierarchyFlags; B3dHAnimHierarchy *hierarchy[3]; s16 unk28; s16 unk2A; u8 pad2C[0x18]; f32 dmorphTime; u8 pad48[4]; f32 unk4C; s16 dmorphAnim; s16 unk52; s32 unk54; s32 unk58; u8 pad5C[0x20]; } B3dModel;
typedef struct B3dStreamMemory { void *start; u32 length; } B3dStreamMemory;
extern void *RwTexDictionaryCreate(void);
extern void *RwTexDictionarySetCurrent(void *dict);
extern s32 RwTexDictionaryDestroy(void *dict);
extern void *RpClumpStreamRead(void *stream);
extern B3dAnimInterpolator *RtAnimInterpolatorSetKeyFrameCallBacks(B3dAnimInterpolator *interp, s32 keyFrameTypeID);
extern B3dHAnimHierarchy *RpHAnimHierarchyAttach(B3dHAnimHierarchy *hierarchy);
extern B3dHAnimHierarchy *RpHAnimHierarchyCreateFromHierarchy(B3dHAnimHierarchy *hierarchy, s32 flags, s32 maxKeyFrameSize);
extern void *RwFrameOrthoNormalize(void *frame);
extern B3dModel *D_00285E74;
/* code */
/* Loads a clump from an in-memory RenderWare stream into a model slot (a free one when handle < 0) and sets up its hierarchies. */
s32 B3D_SetModel(B3dChunkHeader *data, s32 texDicHandle, s32 handle)
{
    B3dModel *model;
    B3dHAnimHierarchy *hierarchy;
    B3dStreamMemory memory;
    void *stream;
    s32 flags;
    s32 maxKeyFrameSize;
    s32 i;

    if (handle >= D_004430F4) {
        func_00121FE8("B3D_SetModel::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F4; i++) {
            if (((B3dModel *)D_004430C4)[i].clump == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_SetModel::No Space modelData\n");
            return -1;
        }
    }
    model = &((B3dModel *)D_004430C4)[handle];
    if (model->clump != NULL) {
        func_00121FE8("B3D_SetModel::modelData[%d] Used\n", handle);
        return -1;
    }
    model->unk8 = -1;
    model->next = NULL;
    model->parent = -1;
    model->jointNode = -1;
    model->parentFrame = NULL;
    model->unkE = 0;
    model->hierarchy[0] = NULL;
    model->hierarchy[1] = NULL;
    model->hierarchy[2] = NULL;
    model->unk28 = -1;
    model->unk54 = 0;
    model->unk58 = 0;
    model->unk2A = -1;
    if (texDicHandle < 0) {
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else if (texDicHandle >= D_00443104) {
        func_00121FE8("B3D_SetModel::texdicHn invalid. [%d]\n", handle);
    } else if (D_004430D4[texDicHandle].unk0 != NULL) {
        RwTexDictionarySetCurrent(D_004430D4[texDicHandle].unk0);
    } else {
        func_00121FE8("B3D_SetModel::texdicHn invalid. [%d]\n", handle);
    }
    memory.start = data;
    memory.length = data->length + sizeof(B3dChunkHeader);
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetModel::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x10, NULL, NULL) == 0) {
        func_00121FE8("B3D_SetModel::RwStreamFindChunk error\n");
        return -1;
    }
    model->clump = RpClumpStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (((B3dModel *)D_004430C4)[handle].clump == NULL) {
        func_00121FE8("B3D_SetModel:: RpClumpStreamRead error\n");
        return -1;
    }
    hierarchy = func_0011BF18(model->clump);
    model->hierarchy[0] = hierarchy;
    if (hierarchy != NULL) {
        flags = hierarchy->flags | 0x3000;
        hierarchy->flags = flags;
        RtAnimInterpolatorSetKeyFrameCallBacks(model->hierarchy[0]->interpolator, 1);
        RpHAnimHierarchyAttach(model->hierarchy[0]);
        maxKeyFrameSize = model->hierarchy[0]->interpolator->unk20;
        model->hierarchy[1] = RpHAnimHierarchyCreateFromHierarchy(model->hierarchy[0], flags, maxKeyFrameSize);
        if (model->hierarchy[1] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(model->hierarchy[1]->interpolator, 1);
        } else {
            func_00121FE8("B3D_SetModel::RpHAnimHierarchyCreateFromHierarchy error\n");
        }
        model->hierarchy[2] = RpHAnimHierarchyCreateFromHierarchy(model->hierarchy[0], flags, maxKeyFrameSize);
        if (model->hierarchy[2] != NULL) {
            RtAnimInterpolatorSetKeyFrameCallBacks(model->hierarchy[2]->interpolator, 1);
        } else {
            func_00121FE8("B3D_SetModel::RpHAnimHierarchyCreateFromHierarchy error\n");
        }
    }
    RwFrameUpdateObjects(model->clump->frame);
    RpClumpForAllAtomics(model->clump, func_0011C020, NULL);
    RpClumpForAllAtomics(model->clump, func_00120D08, &model->unk4C);
    RpClumpForAllAtomics(model->clump, func_0011FB90, NULL);
    model->matrix = &model->clump->frame->modelling;
    B3D_MATRIX_SET_IDENTITY(&model->clump->frame->modelling);
    RwFrameOrthoNormalize(model->clump->frame);
    if (handle == 0) {
        model->next = D_00285E74;
        D_00285E74 = model;
    } else {
        for (i = handle - 1; i >= 0; i--) {
            if (((B3dModel *)D_004430C4)[i].clump != NULL) {
                model->next = ((B3dModel *)D_004430C4)[i].next;
                ((B3dModel *)D_004430C4)[i].next = model;
                break;
            }
        }
        if (i < 0) {
            model->next = D_00285E74;
            D_00285E74 = model;
        }
    }
    if (texDicHandle < 0) {
        RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
    }
    return handle;
}
