#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct KakuninWinInfo { s32 result; s32 type; } KakuninWinInfo;
extern void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info);
extern s32 D_006C6720[2];
extern s32 D_006C6728;
/* code */
/* Gets the remove-equipment window's result: info[0] = 1 chosen / 2 cancelled / -1 none, info[1] = the chosen slot. */
void SUBGAMEN_DelSobiSelectWinGetInfo(s32 *info)
{
    KakuninWinInfo win;

    SUBGAMEN_KakuninWinGetInfo(&win);
    if (win.result == 1) {
        if (win.type == D_006C6728 - 1) {
            info[0] = 2;
            info[1] = -1;
        } else {
            info[0] = win.result;
            info[1] = D_006C6720[win.type];
        }
    } else if (win.result == 2) {
        info[0] = win.result;
        info[1] = -1;
    } else {
        info[0] = -1;
        info[1] = -1;
    }
}
