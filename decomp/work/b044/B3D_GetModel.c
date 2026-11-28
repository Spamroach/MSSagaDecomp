#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1C; B3dV3d at; u32 pad2C; B3dV3d pos; u32 pad3C; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[4]; struct B3dFrame *parent; u8 pad8[8]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dClump { u8 pad0[4]; B3dFrame *frame; } B3dClump;
typedef struct B3dAnimInterp { u8 pad0[0x20]; s32 maxKeyFrameSize; } B3dAnimInterp;
typedef struct B3dHAnimHierarchy { s32 flags; u8 pad4[0x1C]; B3dAnimInterp *interp; } B3dHAnimHierarchy;
typedef struct B3dModel { struct B3dModel *next; B3dClump *clump; s8 unk8; u8 pad9; s16 parent; s16 parentNode; s16 unkE; void *unk10; B3dMatrix *matrix; s32 savedFlags; B3dHAnimHierarchy *hierarchy[3]; s16 unk28; s16 unk2A; u8 pad2C[0x20]; s32 unk4C[2]; s32 unk54; s32 unk58; u8 pad5C[0x20]; } B3dModel;
extern void func_00121FE8(const char *fmt, ...);
extern B3dModel *D_004430C4;
extern s32 D_004430F4;
#define B3D_MATRIX_SET_IDENTITY(m) do { \
    (m)->right.x = (m)->up.y = (m)->at.z = 1.0f; \
    (m)->right.y = (m)->right.z = (m)->up.x = 0.0f; \
    (m)->up.z = (m)->at.x = (m)->at.y = 0.0f; \
    (m)->pos.x = (m)->pos.y = (m)->pos.z = 0.0f; \
    (m)->flags = (m)->flags | 0x20003; \
} while (0)
/* code */
/* Returns the model slot for a handle, or NULL (with a debug message) if the handle is invalid. */
B3dModel *B3D_GetModel(s32 handle)
{
    if (handle >= D_004430F4 || D_004430F4 < 0) {
        func_00121FE8("B3D_GetModel::handle error\n", handle);
        return NULL;
    }
    return &D_004430C4[handle];
}
