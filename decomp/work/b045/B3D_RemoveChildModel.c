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
extern B3dModel *D_004430C4;
extern s32 D_004430F4;
extern void func_00121FE8(const char *fmt, ...);
extern B3dRwFrame *func_0011C238(B3dHAnimHierarchy *hierarchy, s32 nodeID);
extern void RwFrameRemoveChild(B3dRwFrame *child);
extern void RwFrameAddChild(B3dRwFrame *parent, B3dRwFrame *child);
/* code */
/* Detaches a model from the joint node of its parent model and re-links it to its previous parent frame. */
s32 B3D_RemoveChildModel(s32 id)
{
    B3dModel *model;
    B3dRwFrame *frame;
    u32 i;

    if (id >= D_004430F4 || id < 0 || (model = &D_004430C4[id])->clump == NULL || model->parent == -1) {
        func_00121FE8("B3D_RemoveChildModel::handle error...\n");
        return 0;
    }
    if (model->hierarchy[0] != NULL && model->jointNode != -1) {
        frame = func_0011C238(model->hierarchy[0], model->jointNode);
    } else {
        func_00121FE8("B3D_RemoveChildModel::jointNodeID error...%d\n", model->jointNode);
        return 0;
    }
    if (frame == NULL) {
        func_00121FE8("B3D_RemoveChildModel::jointNodeID error...%d\n", model->jointNode);
        return 0;
    }
    RwFrameRemoveChild(frame);
    if (model->parentFrame != NULL) {
        RwFrameAddChild(model->parentFrame, frame);
    }
    model->jointNode = model->parent = -1;
    model->parentFrame = NULL;
    if (model->hierarchy[0] != NULL) {
        for (i = 0; i < 3; i++) {
            model->hierarchy[i]->flags = model->hierarchyFlags;
        }
    }
    return 1;
}
