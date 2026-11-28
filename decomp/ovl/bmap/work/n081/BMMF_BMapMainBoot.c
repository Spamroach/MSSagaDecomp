#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void CMMF_CMapMainBoot(s32 mode);
/* code */
/* Starts the sub-screen main task in battle-map mode unless it is already running. */
void BMMF_BMapMainBoot(void)
{
    if (CMMV_taskcmain == NULL) {
        CMMF_CMapMainBoot(2);
    }
}
