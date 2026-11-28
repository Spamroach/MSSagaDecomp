#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dAnimInterpolator { void *currentAnim; } B3dAnimInterpolator;
typedef struct B3dHAnimHierarchy { s32 flags; s32 numNodes; u8 pad8[0x18]; B3dAnimInterpolator *currentAnim; } B3dHAnimHierarchy;
typedef struct B3dModel { struct B3dModel *next; void *clump; u8 pad8[0x14]; B3dHAnimHierarchy *hierarchy[3]; u8 pad28[0x54]; } B3dModel;
extern B3dModel *D_004430C4;
extern s32 D_004430F4;
extern void func_00121FE8(const char *fmt, ...);
extern void *func_0011C238(B3dHAnimHierarchy *hierarchy, s32 nodeID);
extern void *func_00120050(void *frame);
extern s32 func_0011FEF0(void *atomic);
/* code */
/* Returns whether the atomic attached to a model's hierarchy node is drawn with alpha. */
s32 B3D_ModelGetNodeAlpha(s32 handle, s32 nodeID)
{
    B3dModel *model;
    void *frame;
    void *atomic;
    s32 flags;

    if (handle >= D_004430F4 || handle < 0) {
        func_00121FE8("B3D_ModelGetAlpha::modelHandle assrat\n");
        return 0;
    }
    model = &D_004430C4[handle];
    if (model->hierarchy[0] != NULL) {
        frame = func_0011C238(model->hierarchy[0], nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                flags = func_0011FEF0(atomic) & 4;
                return flags != 0;
            } else {
                func_00121FE8("B3D_ModelGetNodeAlpha::atomic == NULL %d %d\n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ModelGetNodeAlpha::nodeID error %d %d\n", handle, nodeID);
        }
    } else {
        func_00121FE8("B3D_ModelGetAlpha::mp->hierarchy[0] == NULL %d %d\n", handle, nodeID);
    }
    return 0;
}
