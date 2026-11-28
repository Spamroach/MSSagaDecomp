#include "common.h"
#include "game_decls.h"
/* decls */
extern void FSF_RemoveFont(s32 font);
/* code */
/* Unloads both game fonts. */
void FONT_Remove(void)
{
    FSF_RemoveFont(0);
    FSF_RemoveFont(1);
}
