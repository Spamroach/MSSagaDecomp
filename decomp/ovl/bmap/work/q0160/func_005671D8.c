#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapScaleAnimNode { u16 nodeId; u16 keyStart; u16 keyNum; } BmapScaleAnimNode;
typedef struct BmapScaleAnimKey { u16 frame; u8 pad2[2]; f32 value; } BmapScaleAnimKey;
typedef struct BmapScaleAnimAxis { u32 nodeNum; s32 nodeOfs; s32 keyOfs; } BmapScaleAnimAxis;
typedef struct BmapScaleAnimFile { u8 pad0[0x30]; BmapScaleAnimAxis axis[3]; } BmapScaleAnimFile;
/* code */
/* Applies a keyframed per-axis node scale animation (from the model's sozai file) to a model at its current frame. */
void func_005671D8(s32 handle)
{
    B3dModel *model;
    s32 frame;
    u16 part;
    BmapScaleAnimFile *file;
    u32 nodeNum[3];
    s32 nodeOfs[3];
    s32 keyOfs[3];
    s32 axis;
    u32 j;
    s32 k;
    s32 idx;
    s32 hi;
    s32 lo;
    BmapScaleAnimNode *node;
    BmapScaleAnimKey *keys;
    f32 value;
    s16 dt;
    s16 span;
    B3dV3d scale;
    B3dRwFrame *rwFrame;

    model = B3D_GetModel(handle);
    part = *(u16 *)((u8 *)model + 0x5E);
    frame = *(u16 *)((u8 *)model + 0x5C);
    file = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][2]])));
    nodeNum[0] = file->axis[0].nodeNum;
    nodeNum[1] = file->axis[1].nodeNum;
    nodeNum[2] = file->axis[2].nodeNum;
    nodeOfs[0] = file->axis[0].nodeOfs;
    nodeOfs[1] = file->axis[1].nodeOfs;
    nodeOfs[2] = file->axis[2].nodeOfs;
    keyOfs[0] = file->axis[0].keyOfs;
    keyOfs[1] = file->axis[1].keyOfs;
    keyOfs[2] = file->axis[2].keyOfs;
    for (axis = 0; axis < 3; axis++) {
        for (j = 0; j < nodeNum[axis]; j++) {
            scale.x = scale.y = scale.z = 1.0f;
            node = (BmapScaleAnimNode *)((u8 *)file + nodeOfs[axis]) + j;
            keys = (BmapScaleAnimKey *)((u8 *)file + keyOfs[axis]);
            hi = -1;
            lo = -1;
            for (k = 0; k < node->keyNum; k++) {
                idx = node->keyStart + k;
                if (keys[idx].frame < frame) {
                    lo = idx;
                    continue;
                }
                hi = idx;
                break;
            }
            if (hi == 0) {
                value = keys[0].value;
            } else if (hi == -1) {
                idx = node->keyStart + node->keyNum - 1;
                value = keys[idx].value;
            } else if (lo != -1) {
                dt = frame - keys[lo].frame;
                span = keys[hi].frame - keys[lo].frame;
                value = (keys[hi].value - keys[lo].value) * dt / span + keys[lo].value;
            }
            if (lo != -1) {
                scale.x = scale.y = scale.z = 1.0f;
                if (axis == 0) {
                    scale.x = value;
                } else if (axis == 1) {
                    scale.y = value;
                } else {
                    scale.z = value;
                }
                rwFrame = B3D_ModelGetFrame(handle, node->nodeId);
                if (rwFrame != NULL) {
                    RwFrameScale((B3dFrame *)rwFrame, &scale, 1);
                } else {
                    /* "NODEID ga ijou %d\n" (bad node id) */
                    func_005674B8("NODEID \202\252\210\331\217\355 %d\n", node->nodeId);
                }
            }
        }
    }
}
