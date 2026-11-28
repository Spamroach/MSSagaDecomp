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
extern void func_00121FE8(const char *fmt, ...);
extern void *RpAtomicSetFrame(void *atomic, B3dRwFrame *frame);
extern void *RpClumpRemoveAtomic(B3dRwClump *clump, void *atomic);
extern s32 RpAtomicDestroy(void *atomic);
/* code */
/* Clump-atomic callback: detaches the atomic from its frame and clump (data) and destroys it. */
void *func_001200A0(void *atomic, void *data)
{
    RpAtomicSetFrame(atomic, NULL);
    RpClumpRemoveAtomic((B3dRwClump *)data, atomic);
    if (RpAtomicDestroy(atomic) == 0) {
        func_00121FE8("B3D_RemoveGeometry::RpAtomicDestroy error \n");
    }
    return atomic;
}
