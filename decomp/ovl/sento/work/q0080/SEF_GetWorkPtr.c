#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern u16 D_005ED178[100];
/* code */
/* Returns the work area of a registered battle effect handle. */
void *SEF_GetWorkPtr(u8 no)
{
    if (D_005ED178[no] == 0xFFFF) {
        PS2_SysError3("SEF_GETWORKPTR: NOT REGIST HANDLE ERROR", no, 0, 0, 0);
    }
    return FIFO_GetAddress(no + 1);
}
