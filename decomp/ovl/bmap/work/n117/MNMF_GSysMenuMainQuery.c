#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MnmfGSysMenuWork { s16 mode; s16 step; s16 menu; u8 pad6[4]; u16 flags; u8 padC[0x24]; s32 param; u8 pad34[4]; } MnmfGSysMenuWork;
extern Task *D_0059891C;
/* code */
/* System menu state: 0 = not running, 2 = waiting (flag 0x8000 set), 1 = running. */
s32 MNMF_GSysMenuMainQuery(void)
{
    if (D_0059891C != NULL) {
        if (((MnmfGSysMenuWork *)D_0059891C->state)->flags & 0x8000) {
            return 2;
        }
        return 1;
    }
    return 0;
}
