#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1; B3dV3d at; u32 pad2; B3dV3d pos; u32 pad3; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[0x10]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dRwObject { u8 type; u8 subType; u8 flags; u8 privateFlags; B3dFrame *parent; } B3dRwObject;
extern s32 strcmp(const char *s1, const char *s2);
extern s32 RwFrameGetUserDataArrayCount(void *frame);
extern void *RwFrameGetUserDataArray(void *frame, s32 index);
extern char *RpUserDataArrayGetName(void *userData);
extern s32 RpUserDataArrayGetInt(void *userData, s32 index);
extern f32 RpUserDataArrayGetReal(void *userData, s32 index);
extern s32 func_0011FEF0(void *atomic);
extern void *func_0011FEC8(void *atomic, s32 flags);
extern s32 func_0011FF10(void *atomic, s32 blend);
extern s32 func_0011FFA0(void *atomic, f32 radius);
/* code */
/* Reads the Alpha/Blend/zmask/ztest/radius user data of an atomic's frame into its render settings. */
void *func_0011C020(void *atomic, void *data)
{
    B3dFrame *frame;
    void *userData;
    s32 count;
    s32 i;
    s32 alpha;
    s32 blend;
    s32 zmask;
    s32 ztest;
    s32 hasRadius;
    f32 radius;
    u16 flags;

    blend = 1;
    alpha = 0;
    frame = ((B3dRwObject *)atomic)->parent;
    hasRadius = 0;
    radius = 0.0f;
    ztest = 0;
    zmask = 0;
    if (frame != NULL) {
        i = 0;
        count = RwFrameGetUserDataArrayCount(frame);
        for (; i < count; i++) {
            userData = RwFrameGetUserDataArray(frame, i);
            if (strcmp(RpUserDataArrayGetName(userData), "Alpha") == 0) {
                alpha = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "Blend") == 0) {
                blend = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "zmask") == 0) {
                zmask = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "ztest") == 0) {
                ztest = RpUserDataArrayGetInt(userData, 0);
            } else if (strcmp(RpUserDataArrayGetName(userData), "radius") == 0) {
                hasRadius = 1;
                radius = RpUserDataArrayGetReal(userData, 0);
            }
        }
    }
    flags = func_0011FEF0(atomic) | (zmask << 3);
    flags |= ztest << 4;
    flags |= alpha << 2;
    func_0011FEC8(atomic, (hasRadius << 5) | flags);
    func_0011FF10(atomic, (u8)blend);
    func_0011FFA0(atomic, radius);
    return atomic;
}
