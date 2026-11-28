#include "common.h"
#include "game_decls.h"
/* decls */
extern void *func_00120080(void *object, void *data);
extern void *RwFrameForAllObjects(void *frame, void *(*callBack)(void *, void *), void *data);
/* code */
/* Walks the objects attached to a frame and returns what the callback collected (0 if none). */
void *func_00120050(void *frame)
{
    void *found;

    found = 0;
    RwFrameForAllObjects(frame, func_00120080, &found);
    return found;
}
