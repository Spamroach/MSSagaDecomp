#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern Task *D_00545EB0;
/* code */
/* Returns 1 once the title screen task is gone, allowing soft reset again. */
s32 TITLE_TitleIsEnd(void)
{
    if (D_00545EB0 == NULL) {
        SYS_SetValResetKyokaFlag(1);
        return 1;
    }
    return 0;
}
