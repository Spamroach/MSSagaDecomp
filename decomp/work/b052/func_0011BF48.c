#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RpHAnimFrameGetHierarchy(void *frame);
extern void *RwFrameForAllChildren(void *frame, void *(*callBack)(void *frame, void *data), void *data);
extern void *func_0011BF48(void *frame, void *data);
/* code */
/* Frame callback: stores the first HAnim hierarchy found in the frame tree into *data and stops. */
void *func_0011BF48(void *frame, void *data)
{
    void *hierarchy;

    hierarchy = RpHAnimFrameGetHierarchy(frame);
    if (hierarchy == NULL) {
        RwFrameForAllChildren(frame, func_0011BF48, data);
        return frame;
    }
    *(void **)data = hierarchy;
    return NULL;
}
