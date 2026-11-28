#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct MenuPanelInfo { u8 pad0[3]; u8 kind; } MenuPanelInfo;
typedef struct MenuPanel { u8 pad0[0x38]; MenuPanelInfo *info; } MenuPanel;
/* code */
/* Removes panel slot "index"'s draw primitive for panel kinds 3 and 4; returns true when done. */
s32 func_00104B50(MenuPanel *panel, s32 index)
{
    if ((u32)(panel->info->kind - 3) >= 2) {
        return 1;
    }
    return B3D_UnLink2DDrawPrim(index + 0x6F9) == 1;
}
