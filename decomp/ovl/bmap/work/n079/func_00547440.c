#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern char D_005915B0[][30];
/* code */
/* Prints the dungeon floor's name centred at the bottom of the map screen. */
void func_00547440(s16 floor)
{
    s32 oldCamera;
    char *name;

    oldCamera = FSF_ChangeCamera(21);
    FSF_SetFont(1);
    FSF_SetDispArea(0, 0, 512, 448, 0);
    FSF_SetPriority(200);
    FSF_SetFontColor(255, 255, 255, 255);
    name = D_005915B0[floor];
    FSF_MoveFocus(1, 130 - strlen(name) / 2 * 8, 409.0f);
    FSF_Print(name);
    FSF_ChangeCamera(oldCamera);
}
