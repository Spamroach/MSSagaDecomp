#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
s32 func_0057CDF0(LFaceAnimBuf *face, LFaceAnimJoint *joint, s32 node, s32 scaleFrom, s32 scaleTo)
{
    B3dRwFrame *frame = B3D_ModelGetFrame(face->handle, node);
    s32 count;
    s32 i;
    if (frame == NULL) return 0;
    count = RwFrameGetUserDataArrayCount(frame);
    for (i = 0; i < count; i++) {
        void *data = RwFrameGetUserDataArray(frame, i);
        if (strcmp(RpUserDataArrayGetName(data), "eyescale") == 0) {
            f32 x = RpUserDataArrayGetReal(data, 0);
            f32 y = RpUserDataArrayGetReal(data, 1);
            f32 z = RpUserDataArrayGetReal(data, 2);
            if (scaleFrom && joint->posFrom.x < 0.0f) {
                joint->posFrom.x *= x;
                joint->posFrom.y *= y;
                joint->posFrom.z *= z;
            }
            if (scaleTo && joint->posTo.x < 0.0f) {
                joint->posTo.x *= x;
                joint->posTo.y *= y;
                joint->posTo.z *= z;
            }
        }
    }
    return 1;
}
