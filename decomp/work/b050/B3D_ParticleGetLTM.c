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
typedef struct B3dAlignedMatrix {
    B3dRwMatrix m;
} __attribute__((aligned(16))) B3dAlignedMatrix;
extern B3dRwFrame *B3D_ParticleGetFrame(s32 handle, s32 nodeID);
extern B3dAlignedMatrix *RwFrameGetLTM(B3dRwFrame *frame);
/* code */
/* Copies the world (LTM) matrix of a particle node's frame into out; 1 on success, 0 on error. */
s32 B3D_ParticleGetLTM(s32 handle, s32 nodeID, B3dAlignedMatrix *out)
{
    B3dRwFrame *frame;

    frame = B3D_ParticleGetFrame(handle, nodeID);
    if (frame != NULL) {
        *out = *RwFrameGetLTM(frame);
        return 1;
    }
    func_00121FE8("B3D_ParticleGetLTM::handle[%d] nodeID[%d] err\n", handle, nodeID);
    return 0;
}
