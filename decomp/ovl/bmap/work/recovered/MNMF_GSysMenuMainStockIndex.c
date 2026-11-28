#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_0059891C;
/* code */
s32 MNMF_GSysMenuMainStockIndex(void)
{
    if (D_0059891C == NULL) {
        return -1;
    }
    return *(s32 *)((u8 *)D_0059891C->state + 0x34);
}
