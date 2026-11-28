#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void SUBGAMEN_KakuninWinInit(void);
/* code */
/* Initialises the yes/no message window (the shared confirmation window). */
void YESNOMESW_Init(void)
{
    SUBGAMEN_KakuninWinInit();
}
