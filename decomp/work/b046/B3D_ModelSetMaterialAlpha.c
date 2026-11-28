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
typedef struct B3dMaterialAlphaArg {
    s32 alpha;
    s32 material;
} B3dMaterialAlphaArg;
extern B3dModel *D_004430C4;
extern s32 D_004430F4;
extern char D_003B54C0[];
extern void func_00121FE8(const char *fmt, ...);
extern void *RpClumpForAllAtomics(void *clump, void *(*callback)(void *atomic, void *data), void *data);
extern void *func_001202D8(void *atomic, void *data);
extern void *func_001204E8(void *atomic, void *data);
/* code */
/* Sets the alpha of one material (or of all materials when material is -1) on every atomic of a model. */
s32 B3D_ModelSetMaterialAlpha(u8 alpha, s32 handle, s32 material)
{
    B3dModel *model;
    B3dMaterialAlphaArg arg;

    if (handle < 0 || handle >= D_004430F4) {
        func_00121FE8(D_003B54C0);
        return -1;
    }
    model = &D_004430C4[handle];
    if (model->clump != NULL) {
        if (material != -1) {
            arg.alpha = alpha;
            arg.material = material;
            RpClumpForAllAtomics(model->clump, func_001202D8, &arg);
        } else {
            RpClumpForAllAtomics(model->clump, func_001204E8, &alpha);
        }
        return 1;
    }
    return -1;
}
