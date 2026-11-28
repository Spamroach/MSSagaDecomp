#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct LFaceAnimJoint { B3dQuat rotFrom; B3dQuat rotTo; B3dV3d posFrom; B3dV3d posTo; f32 duration; f32 time; u32 flags; } LFaceAnimJoint;
typedef struct LFaceAnimBuf { s32 handle; s32 state; LFaceAnimJoint joint[21]; } LFaceAnimBuf;
extern LFaceAnimBuf D_00649658[32];
#define RtQuatInitMacro(q, qx, qy, qz, qw) do { (q)->real = (qw); (q)->imag.x = (qx); (q)->imag.y = (qy); (q)->imag.z = (qz); } while (0)
/* code */
/* Resets face animation buffer no to the rest pose: identity rotations, zero offsets, default joint flags. */
void LFaceAnimSetDefaultBuf(s32 no)
{
    LFaceAnimBuf *buf = &D_00649658[no];
    LFaceAnimJoint *joint;
    s32 i;

    buf->handle = -1;
    buf->state = 0x80000000;
    for (i = 0; i < 21; i++) {
        joint = &buf->joint[i];
        if ((i >= 14 && i <= 16) || i == 20) {
            joint->flags = 0xA0000000;
        } else {
            joint->flags = 0xC0000000;
        }
        RtQuatInitMacro(&joint->rotFrom, 0.0f, 0.0f, 0.0f, 1.0f);
        RtQuatInitMacro(&joint->rotTo, 0.0f, 0.0f, 0.0f, 1.0f);
        joint->posFrom.x = joint->posFrom.y = joint->posFrom.z = 0.0f;
        joint->posTo.x = joint->posTo.y = joint->posTo.z = 0.0f;
        joint->duration = 1.0f;
        joint->time = 0.0f;
    }
}
