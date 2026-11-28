#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006A6F60;
/* code */
/* Returns 1 when the info window task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_006A6F60 == NULL;
}
