#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Turns alpha drawing on/off for one hierarchy node's atomic of a model (nodeID -1: every atomic). */
s32 B3D_ModelSetNodeAlpha(s32 handle, s32 nodeID, s32 alpha)
{
    B3dModel *model;
    void *frame;
    void *atomic;
    u16 flags;

    if (handle >= D_004430F4) {
        func_00121FE8("B3D_ModelSetAlpha::modelHandle assrat\n");
        return -1;
    }
    model = &D_004430C4[handle];
    if (nodeID == -1) {
        RpClumpForAllAtomics(model->clump, (void *(*)(void *, void *))func_00120AF8, &alpha);
    } else if (nodeID >= 0) {
        if (model->hierarchy[0] != NULL) {
            frame = func_0011C238(model->hierarchy[0], nodeID);
            if (frame != NULL) {
                atomic = func_00120050(frame);
                if (atomic != NULL) {
                    flags = func_0011FEF0(atomic);
                    if (alpha) {
                        flags |= 4;
                    } else {
                        flags &= ~4;
                    }
                    func_0011FEC8(atomic, flags);
                    return 0;
                } else {
                    func_00121FE8("B3D_ModelSetNodeAlpha::atomic == NULL %d %d\n", handle, nodeID);
                }
            } else {
                func_00121FE8("B3D_ModelSetNodeAlpha::nodeID error %d %d \n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ModelSetNodeAlpha::mp->hierarchy[0] == NULL\n");
        }
    } else {
        func_00121FE8("B3D_ModelSetNodeAlpha::handle error \n");
    }
    return -1;
}
