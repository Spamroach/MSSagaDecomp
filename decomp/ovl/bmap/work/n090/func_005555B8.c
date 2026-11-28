#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_00594DB8;
extern void FMAP_sakiyomi_open(void);
/* code */
/* Starts the map's preloading and loader tasks (battle loaders only when not in a town). */
void func_005555B8(void)
{
    FMAP_sakiyomi_open();
    SLC_InitLoadBg();
    SLC_InitLoadCamera();
    SMENU_LoadInit();
    LDMS_TaskStart(0xFF);
    if (D_00594DB8 != 1) {
        LDBA_TaskStart(0xFF);
        LDBE_TaskStart(0xFF);
    }
}
