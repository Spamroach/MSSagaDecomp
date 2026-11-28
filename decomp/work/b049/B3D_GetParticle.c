#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1C; B3dV3d at; u32 pad2C; B3dV3d pos; u32 pad3C; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[4]; struct B3dFrame *parent; u8 pad8[8]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dClump { u8 pad0[4]; B3dFrame *frame; } B3dClump;
typedef struct B3dAnimInterp { u8 pad0[0x20]; s32 maxKeyFrameSize; } B3dAnimInterp;
typedef struct B3dHAnimHierarchy { s32 flags; u8 pad4[0x1C]; B3dAnimInterp *interp; } B3dHAnimHierarchy;
typedef struct B3dParticle { B3dClump *clump; struct B3dParticle *next; u8 pad8[2]; s16 unkA; u8 padC[4]; B3dHAnimHierarchy *hierarchy[3]; s16 unk1C; s16 unk1E; u8 pad20[0x10]; } B3dParticle;
extern void func_00121FE8(const char *fmt, ...);
extern B3dParticle *D_004430E4;
extern s32 D_00443114;
/* code */
/* Returns the particle slot for a handle, or NULL (with a log message) if the handle is out of range. */
B3dParticle *B3D_GetParticle(s32 handle)
{
    if (handle >= D_00443114 || handle < 0) {
        func_00121FE8("B3D_GetParticle::handle error...\n", handle);
        return NULL;
    }
    return &D_004430E4[handle];
}
