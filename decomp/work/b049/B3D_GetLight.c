#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1C; B3dV3d at; u32 pad2C; B3dV3d pos; u32 pad3C; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[4]; struct B3dFrame *parent; u8 pad8[8]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dLight { u8 pad0[4]; B3dFrame *frame; } B3dLight;
typedef struct B3dLightSlot { B3dLight *light; struct B3dLightSlot *next; u8 pad8[0x38]; } B3dLightSlot;
extern void func_00121FE8(const char *fmt, ...);
extern B3dLightSlot *D_004430D8;
extern s32 D_00443108;
/* code */
/* Returns the light slot for a handle, or NULL (with a log message) if the handle is out of range. */
B3dLightSlot *B3D_GetLight(s32 handle)
{
    if (handle >= D_00443108 || handle < 0) {
        func_00121FE8("B3D_GetLight::handle error\n");
        return NULL;
    }
    return &D_004430D8[handle];
}
