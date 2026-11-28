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
typedef struct B3dTexUV {
    f32 u;
    f32 v;
} B3dTexUV;
extern void *func_00120100(void *atomic, void *data);
extern B3dRwClump *RpClumpForAllAtomics(B3dRwClump *clump, void *(*callback)(void *atomic, void *data), void *data);
/* code */
/* Offsets the texture UVs of every atomic of model id by (u, v). */
s32 B3D_TransformModelTextureUV(s32 id, f32 u, f32 v)
{
    B3dModel *model;
    B3dTexUV uv;

    if (id >= 0 && id < D_004430F4 && (model = &D_004430C4[id])->clump != NULL) {
        uv.u = u;
        uv.v = v;
        RpClumpForAllAtomics(model->clump, func_00120100, &uv);
        return 1;
    }
    func_00121FE8("B3D_TransformModelTextureUV::handle error\n");
    return -1;
}
