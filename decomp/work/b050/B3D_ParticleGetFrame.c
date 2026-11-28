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
typedef struct B3dParticle { void *clump; } B3dParticle;
extern B3dParticle *B3D_GetParticle(s32 handle);
extern void func_00121FE8(const char *fmt, ...);
extern void *func_0011BF18(void *clump);
extern void *func_0011C238(void *hierarchy, s32 nodeID);
/* code */
/* Returns a particle's frame: the clump's root frame when nodeID is -1, else the hierarchy node's frame. */
B3dRwFrame *B3D_ParticleGetFrame(s32 handle, s32 nodeID)
{
    B3dParticle *particle;
    void *hierarchy;
    B3dRwClump *clump;
    B3dRwFrame *frame;

    frame = NULL;
    particle = B3D_GetParticle(handle);
    hierarchy = func_0011BF18(particle->clump);
    clump = particle->clump;
    if (clump != NULL) {
        if (nodeID == -1) {
            frame = clump->frame;
        } else if (hierarchy != NULL) {
            frame = func_0011C238(hierarchy, nodeID);
        } else {
            func_00121FE8("B3D_ParticleGetFrame:handle[%d] nodeID[%d] error\n", handle, nodeID);
        }
    } else {
        func_00121FE8("B3D_ParticleGetFrame:handle[%d] nodeID[%d] error2\n", handle, nodeID);
    }
    return frame;
}
