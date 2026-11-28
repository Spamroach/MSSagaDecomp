/* NONMATCHING: scheduling / register allocation (78 differ, same size). The original puts from in
 * $s0 and to in $s1 (this build swaps them) and finishes and stores the cross product before the dot
 * product; this build interleaves them. Expression order / dot temporaries had no effect. */
#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dQuat { B3dV3d imag; f32 real; } B3dQuat;
extern f32 RwV3dNormalize(B3dV3d *out, const B3dV3d *in);
extern f64 sqrt(f64 x);
/* code */
/* The do { } while (0) blocks are RenderWare MACRO_START/MACRO_STOP macro bodies (they act as scheduling barriers). */
/* Builds the quaternion that rotates direction 'from' onto direction 'to' (both normalized in place). */
void B3D_RotationArc(B3dV3d *from, B3dV3d *to, B3dQuat *quat)
{
    B3dV3d cross;
    f32 s;
    f32 dotPlusOne;

    RwV3dNormalize(from, from);
    RwV3dNormalize(to, to);
    do {
        cross.x = from->y * to->z - from->z * to->y;
        cross.y = from->z * to->x - from->x * to->z;
        cross.z = from->x * to->y - from->y * to->x;
    } while (0);
    dotPlusOne = from->x * to->x + from->y * to->y + from->z * to->z + 1.0f;
    do {
        s = sqrt(dotPlusOne * 2.0f);
    } while (0);
    quat->real = s * 0.5f;
    quat->imag.x = cross.x / s;
    quat->imag.y = cross.y / s;
    quat->imag.z = cross.z / s;
}
