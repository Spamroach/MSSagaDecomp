#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgReviseFlag { s16 used; u16 waza; u16 group[4]; } BlgReviseFlag;
extern BlgReviseFlag D_0058FDF0[7];
/* code */
/* Clears the "already used this turn" flag of every revise-logic charge entry. */
void BLGF_LogicReviseClearFlag(void)
{
    BlgReviseFlag *flag = D_0058FDF0;

    do {
        flag->used = 0;
        flag++;
    } while (flag < &D_0058FDF0[7]);
}
