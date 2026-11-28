#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00594DB8;
/* code */
/* Closes the loader tasks started by func_005555B8. */
void func_00555618(void)
{
    LDMS_TaskClose();
    if (D_00594DB8 != 1) {
        LDBA_TaskClose();
        LDBE_TaskClose();
    }
}
