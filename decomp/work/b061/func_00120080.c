#include "common.h"
#include "game_decls.h"
/* decls */
/* code */
/* Frame-object callback: stores the first atomic (rwID 1) in *data and stops the walk. */
void *func_00120080(void *object, void *data)
{
    if (*(u8 *)object == 1) {
        *(void **)data = object;
        return NULL;
    }
    return object;
}
