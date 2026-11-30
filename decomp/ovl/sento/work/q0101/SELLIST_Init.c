#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601B68[4];
/* code */
/* Clears the four selection-list task slots. */
void SELLIST_Init(void)
{
    s32 i;

    for (i = 3; i >= 0; i--) {
        D_00601B68[i] = 0;
    }
}
