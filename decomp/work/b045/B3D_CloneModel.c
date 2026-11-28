#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d {
    f32 x;
    f32 y;
    f32 z;
} B3dV3d;
typedef struct B3dRwMatrix {
    B3dV3d right;
    u32 flags;
    B3dV3d up;
    u32 pad1;
    B3dV3d at;
    u32 pad2;
    B3dV3d pos;
    u32 pad3;
} B3dRwMatrix;
typedef struct B3dRwFrame {
    u8 pad0[0x10];
    B3dRwMatrix modelling;
} B3dRwFrame;
typedef struct B3dRwClump {
    u8 pad0[4];
    B3dRwFrame *frame;
} B3dRwClump;
typedef struct B3dHAnimHierarchy {
    s32 flags;
    s32 numNodes;
    u8 pad8[0x18];
    struct B3dAnimInterpolator *interpolator;
} B3dHAnimHierarchy;
typedef struct B3dAnimInterpolator {
    u8 pad0[0x20];
    s32 unk20;
} B3dAnimInterpolator;
typedef struct B3dModel {
    struct B3dModel *next;
    B3dRwClump *clump;
    s8 unk8;
    u8 pad9;
    s16 parent;
    s16 jointNode;
    s16 unkE;
    B3dRwFrame *parentFrame;
    B3dRwMatrix *matrix;
    s32 hierarchyFlags;
    B3dHAnimHierarchy *hierarchy[3];
    u8 pad28[0x24];
    f32 unk4C;
    u8 pad50[4];
    s32 unk54;
    s32 unk58;
    u8 pad5C[0x20];
} B3dModel;
extern s32 D_004430F4;
extern void func_00121FE8(const char *fmt, ...);
extern B3dRwFrame *func_0011C238(B3dHAnimHierarchy *hierarchy, s32 nodeID);
extern B3dRwClump *RpClumpClone(B3dRwClump *clump);
extern B3dHAnimHierarchy *func_0011BF18(B3dRwClump *clump);
extern B3dHAnimHierarchy *RpHAnimHierarchyAttach(B3dHAnimHierarchy *hierarchy);
extern B3dAnimInterpolator *RtAnimInterpolatorSetKeyFrameCallBacks(B3dAnimInterpolator *interpolator, s32 keyFrameTypeID);
extern B3dHAnimHierarchy *RpHAnimHierarchyCreateFromHierarchy(B3dHAnimHierarchy *hierarchy, s32 flags, s32 maxInterpKeyFrameSize);
extern B3dRwFrame *RwFrameOrthoNormalize(B3dRwFrame *frame);
/* the model slot array, seen through the full model layout */
#define B3D_MODELS ((B3dModel *)D_004430C4)
/* code */
/* Clones model id into slot newId (newId < 0: first free slot) and links it into the model list; returns the new slot. */
s32 B3D_CloneModel(s32 id, s32 newId)
{
    B3dModel *model;
    B3dModel *clone;
    B3dModel *child;
    s32 i;

    if (id >= D_004430F4 || id < 0) {
        func_00121FE8("B3D_CloneModel::handle error...\n");
        return 0;
    }
    model = &B3D_MODELS[id];
    if (model->clump == NULL) {
        func_00121FE8("B3D_CloneModel::handle error...\n");
        return 0;
    }
    if (model->parent != -1) {
        func_00121FE8("B3D_CloneModel::parentsModel\n");
        return 0;
    }
    for (child = (B3dModel *)D_00285E74; child != NULL; child = child->next) {
        if (child->parent == id) {
            func_00121FE8("B3D_CloneModel::parentsModel \n");
            return 0;
        }
    }
    if (newId >= D_004430F4) {
        func_00121FE8("B3D_CloneModel::origibalModel error...\n");
        return 0;
    }
    if (newId < 0) {
        for (i = 0; i < D_004430F4; i++) {
            if (B3D_MODELS[i].clump == NULL) {
                newId = i;
                break;
            }
        }
        if (newId < 0) {
            func_00121FE8("B3D_CloneModel::handle error...\n");
        }
    }
    clone = &B3D_MODELS[newId];
    if (clone->clump != NULL) {
            func_00121FE8("B3D_CloneModel::cloneModel error...\n");
        }
        clone->clump = RpClumpClone(model->clump);
        if (clone->clump != NULL) {
        clone->hierarchy[0] = func_0011BF18(clone->clump);
        if (clone->hierarchy[0] != NULL) {
            clone->hierarchy[0]->flags |= 0x3000;
            RpHAnimHierarchyAttach(clone->hierarchy[0]);
            RtAnimInterpolatorSetKeyFrameCallBacks(clone->hierarchy[0]->interpolator, 1);
            clone->hierarchy[1] = RpHAnimHierarchyCreateFromHierarchy(clone->hierarchy[0], clone->hierarchy[0]->flags,
                                                                      clone->hierarchy[0]->interpolator->unk20);
            if (clone->hierarchy[1] != NULL) {
                RtAnimInterpolatorSetKeyFrameCallBacks(clone->hierarchy[1]->interpolator, 1);
            } else {
                func_00121FE8("B3D_CloneModel::RpHAnimHierarchyCreateFromHierarchy error!!\n");
            }
            clone->hierarchy[2] = RpHAnimHierarchyCreateFromHierarchy(clone->hierarchy[0], clone->hierarchy[0]->flags,
                                                                      clone->hierarchy[0]->interpolator->unk20);
            if (clone->hierarchy[2] != NULL) {
                RtAnimInterpolatorSetKeyFrameCallBacks(clone->hierarchy[2]->interpolator, 1);
            } else {
                func_00121FE8("B3D_CloneModel::RpHAnimHierarchyCreateFromHierarchy error!!\n");
            }
        }
        clone->unk8 = -1;
        clone->unkE = 0;
        clone->parent = -1;
        clone->jointNode = -1;
        clone->parentFrame = NULL;
        clone->unk4C = model->unk4C;
        clone->unk54 = 0;
        clone->unk58 = 0;
        clone->matrix = &clone->clump->frame->modelling;
        /* RwMatrixSetIdentity macro (its do/while (0) wrapper matters for the instruction order) */
        do {
        (&clone->clump->frame->modelling)->right.x = (&clone->clump->frame->modelling)->up.y = (&clone->clump->frame->modelling)->at.z = 1.0f;
        (&clone->clump->frame->modelling)->right.y = (&clone->clump->frame->modelling)->right.z = (&clone->clump->frame->modelling)->up.x = 0.0f;
        (&clone->clump->frame->modelling)->up.z = (&clone->clump->frame->modelling)->at.x = (&clone->clump->frame->modelling)->at.y = 0.0f;
        (&clone->clump->frame->modelling)->pos.x = (&clone->clump->frame->modelling)->pos.y = (&clone->clump->frame->modelling)->pos.z = 0.0f;
        (&clone->clump->frame->modelling)->flags |= 0x20003;
        } while (0);
        RwFrameOrthoNormalize(clone->clump->frame);
        if (newId == 0) {
            B3D_MODELS[0].next = (B3dModel *)D_00285E74;
            D_00285E74 = (s32)&B3D_MODELS[0];
        } else {
            for (i = newId - 1; i >= 0; i--) {
                if (B3D_MODELS[i].clump != NULL) {
                    B3D_MODELS[newId].next = B3D_MODELS[i].next;
                    B3D_MODELS[i].next = &B3D_MODELS[newId];
                    break;
                }
            }
            if (i < 0) {
                B3D_MODELS[newId].next = (B3dModel *)D_00285E74;
                D_00285E74 = (s32)&B3D_MODELS[newId];
            }
        }
    } else {
        func_00121FE8("B3D_CloneModel:: error ");
        return -1;
    }
    return newId;
}
