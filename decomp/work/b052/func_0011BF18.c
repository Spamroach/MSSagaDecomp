#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[0x10]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dRwObject { u8 type; u8 subType; u8 flags; u8 privateFlags; B3dFrame *parent; } B3dRwObject;
extern void *RwFrameForAllChildren(void *frame, void *(*callBack)(void *frame, void *data), void *data);
extern void *func_0011BF48(void *frame, void *data);
/* code */
/* Returns the first HAnim hierarchy attached below an object's frame (NULL if none). */
void *func_0011BF18(void *object)
{
    void *hierarchy;

    hierarchy = NULL;
    RwFrameForAllChildren(((B3dRwObject *)object)->parent, func_0011BF48, &hierarchy);
    return hierarchy;
}
