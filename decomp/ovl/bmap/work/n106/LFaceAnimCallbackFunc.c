#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct LFaceAnimJoint { B3dQuat rotFrom; B3dQuat rotTo; B3dV3d posFrom; B3dV3d posTo; f32 duration; f32 time; u32 flags; } LFaceAnimJoint;
typedef struct LFaceAnimBuf { s32 handle; s32 state; LFaceAnimJoint joint[21]; } LFaceAnimBuf;
extern LFaceAnimBuf D_00649658[32];
typedef struct RtQuatSlerpCache { B3dQuat raFrom; B3dQuat raTo; f32 omega; s32 nearlyZeroOm; } RtQuatSlerpCache;
typedef struct LFaceRwFrame { u8 pad0[0x50]; B3dAlignedMatrix ltm; } LFaceRwFrame;
extern s32 D_005A2358[21];
extern B3dRwFrame *RwFrameTranslate(B3dRwFrame *frame, const B3dV3d *v, s32 combineOp);
extern B3dRwFrame *RwFrameRotate(B3dRwFrame *frame, const B3dV3d *axis, f32 angle, s32 combineOp);
extern void RtQuatSetupSlerpCache(B3dQuat *qpFrom, B3dQuat *qpTo, RtQuatSlerpCache *cache);
extern void RtQuatQueryRotate(const B3dQuat *quat, B3dV3d *axis, f32 *angle);
extern B3dAlignedMatrix *func_00562BD0(B3dHAnimHierarchy *hierarchy, s32 nodeID);
/* RenderWare's inline vector/quaternion macros (rwplcore.h / rtquat.h) */
#define RwV3dSubMacro(o, a, b) do { (o)->x = (a)->x - (b)->x; (o)->y = (a)->y - (b)->y; (o)->z = (a)->z - (b)->z; } while (0)
#define RwV3dAddMacro(o, a, b) do { (o)->x = (a)->x + (b)->x; (o)->y = (a)->y + (b)->y; (o)->z = (a)->z + (b)->z; } while (0)
#define RwV3dScaleMacro(o, a, s) do { (o)->x = (a)->x * (s); (o)->y = (a)->y * (s); (o)->z = (a)->z * (s); } while (0)
#define RwV3dIncrementScaledMacro(o, a, s) do { (o)->x += (a)->x * (s); (o)->y += (a)->y * (s); (o)->z += (a)->z * (s); } while (0)
#define RwSinMinusPiToPiMacro(result, x) do { const f32 _x = (x); const f32 _x2 = _x * _x; \
    (result) = _x + _x2 * _x * (-0.16666667f + _x2 * (0.008333334f + _x2 * (-0.0001984127f + _x2 * (0.0000027557314f + _x2 * (-2.505076e-8f + _x2 * 1.589691e-10f))))); } while (0)
#define RtQuatSlerpMacro(qpResult, qpFrom, qpTo, rT, sCache) do { \
    if ((rT) <= 0.0f) { \
        *(qpResult) = *(qpFrom); \
    } else if (1.0f <= (rT)) { \
        *(qpResult) = *(qpTo); \
    } else { \
        f32 rSclFrom = 1.0f - (rT); \
        f32 rSclTo = (rT); \
        if (!(sCache)->nearlyZeroOm) { \
            rSclFrom *= (sCache)->omega; \
            RwSinMinusPiToPiMacro(rSclFrom, rSclFrom); \
            rSclTo *= (sCache)->omega; \
            RwSinMinusPiToPiMacro(rSclTo, rSclTo); \
        } \
        RwV3dScaleMacro(&(qpResult)->imag, &(sCache)->raFrom.imag, rSclFrom); \
        RwV3dIncrementScaledMacro(&(qpResult)->imag, &(sCache)->raTo.imag, rSclTo); \
        (qpResult)->real = (sCache)->raFrom.real * rSclFrom + (sCache)->raTo.real * rSclTo; \
    } } while (0)
/* code */
/* Model render callback: applies the lip/face joint animation of the model's buffer to its frames, then copies the frame LTMs into the HAnim matrices. */
void LFaceAnimCallbackFunc(s32 handle)
{
    B3dV3d v;
    RtQuatSlerpCache cache;
    B3dQuat q;
    f32 angle;
    B3dModel *model;
    LFaceAnimBuf *buf;
    LFaceAnimJoint *joint;
    B3dRwFrame *frame;
    B3dHAnimNodeInfo *node;
    f32 t;
    u32 i;

    buf = NULL;
    model = B3D_GetModel(handle);
    for (i = 0; i < 32; i++) {
        if (D_00649658[i].handle == handle) {
            buf = &D_00649658[i];
            break;
        }
    }
    if (buf->state < 0) {
        for (i = 0; i < 21; i++) {
            joint = &buf->joint[i];
            frame = B3D_ModelGetFrame(handle, D_005A2358[i]);
            if (joint->flags & 0x40000000) {
                t = joint->time / joint->duration;
                RwV3dSubMacro(&v, &joint->posTo, &joint->posFrom);
                v.x = v.x * t + joint->posFrom.x;
                v.y = v.y * t + joint->posFrom.y;
                v.z = v.z * t + joint->posFrom.z;
                RwFrameTranslate(frame, &v, 1);
            }
            if (joint->flags & 0x20000000) {
                t = joint->time / joint->duration;
                RtQuatSetupSlerpCache(&joint->rotFrom, &joint->rotTo, &cache);
                RtQuatSlerpMacro(&q, &joint->rotFrom, &joint->rotTo, t, &cache);
                RtQuatQueryRotate(&q, &v, &angle);
                RwFrameRotate(frame, &v, angle, 1);
            }
        }
        RwFrameGetLTM(model->clump->frame);
        node = ((B3dHAnimNodeTable *)model->hierarchy[0])->nodeInfo;
        for (i = 0; (s32)i < model->hierarchy[0]->numNodes; i++, node++) {
            frame = node->frame;
            *func_00562BD0(model->hierarchy[0], node->nodeID) = ((LFaceRwFrame *)frame)->ltm;
        }
    }
    model->unk54 = 0;
}
