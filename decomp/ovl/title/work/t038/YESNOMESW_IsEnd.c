#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern s32 SUBGAMEN_KakuninWinIsEnd(void);
/* code */
/* Returns 1 when the yes/no message window has finished closing. */
s32 YESNOMESW_IsEnd(void)
{
    return SUBGAMEN_KakuninWinIsEnd();
}
