#include "common.h"
#include "game_decls.h"
/* decls */
extern s16 D_00443208;
/* code */
/* Disables clipping. */
void FSF_EndClip(void)
{
    D_00443208 = 0;
}
