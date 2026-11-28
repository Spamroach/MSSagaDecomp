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
extern void *func_00120050(B3dRwFrame *frame);
extern void *RpAtomicClone(void *atomic);
extern void *RpClumpAddAtomic(B3dRwClump *clump, void *atomic);
extern void *RpAtomicSetFrame(void *atomic, B3dRwFrame *frame);
/* code */
/* Clones the atomic on node srcNode of model srcId and attaches the copy to node node of model id. */
s32 B3D_AddGeometry(s32 id, s32 node, s32 srcId, s32 srcNode)
{
    B3dModel *model;
    B3dModel *src;
    B3dRwFrame *frame;
    B3dRwFrame *srcFrame;
    void *atomic;
    void *clone;

    if (id >= D_004430F4 || id < 0 || srcId >= D_004430F4 || srcId < 0) {
        func_00121FE8("B3D_AddGeometry::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[id];
    src = &D_004430C4[srcId];
    if (node == -1 || model->hierarchy[0] == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID1 error %d\n", node);
        return 0;
    }
    frame = func_0011C238(model->hierarchy[0], node);
    if (frame == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID1 error %d\n", node);
        return 0;
    }
    if (func_00120050(frame) != NULL) {
        func_00121FE8("B3D_AddGeometry::atomic already attach %d %d\n", id, node);
    }
    if (srcNode == -1 || src->hierarchy[0] == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID2 error %d\n", srcNode);
        return 0;
    }
    srcFrame = func_0011C238(src->hierarchy[0], srcNode);
    if (srcFrame == NULL) {
        func_00121FE8("B3D_AddGeometry::nodeID2 error %d\n", srcNode);
        return 0;
    }
    atomic = func_00120050(srcFrame);
    if (atomic != NULL) {
        clone = RpAtomicClone(atomic);
        if (clone != NULL) {
            RpClumpAddAtomic(model->clump, clone);
            if (RpAtomicSetFrame(clone, frame) == NULL) {
                func_00121FE8("B3D_AddGeometry::RpAtomicSetFrame error %d %d \n", id, node);
                return 0;
            }
        } else {
            func_00121FE8("B3D_AddGeometry::cloneAtomic == NULL\n");
            return 0;
        }
    } else {
        func_00121FE8("B3D_AddGeometry::atomic null error %d\n", srcNode);
        return 0;
    }
    return 1;
}
