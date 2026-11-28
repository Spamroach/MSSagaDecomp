#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void SUBGAMEN_KakuninWinIsEnd(void);
/* code */
/* Removes the fade task and its resources. */
void SUBGAMEN_DelSobiSelectWinIsEnd(void)
{
    SUBGAMEN_KakuninWinIsEnd();
}
