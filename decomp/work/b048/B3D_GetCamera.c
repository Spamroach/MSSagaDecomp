#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[0x10]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dRwObject { u8 type; u8 subType; u8 flags; u8 privateFlags; B3dFrame *parent; } B3dRwObject;
typedef struct B3dHAnimHierarchy { s32 flags; } B3dHAnimHierarchy;
typedef struct B3dCamera { B3dRwObject *camera; B3dRwObject *clump; B3dHAnimHierarchy *hierarchy; struct B3dCamera *next; u8 unk10; s8 unk11; s16 unk12; B3dMatrix *matrix; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; u8 pad24[0x10]; f32 unk34; f32 unk38; f32 unk3C; f32 unk40; f32 unk44; f32 unk48; u8 unk4C; u8 unk4D; u8 unk4E; u8 unk4F; u8 pad50[4]; f32 unk54; f32 unk58; u8 pad5C[0x24]; } B3dCamera;
extern B3dCamera *D_004430DC;
extern s32 D_0044310C;
extern B3dCamera *D_00285E78;
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* Returns the camera slot for a handle, or NULL (with a debug message) if the handle is out of range. */
void *B3D_GetCamera(s32 camera)
{
    if (camera >= D_0044310C || camera < 0) {
        func_00121FE8("B3D_GetCamera::handle error\n");
        return NULL;
    }
    return &D_004430DC[camera];
}
