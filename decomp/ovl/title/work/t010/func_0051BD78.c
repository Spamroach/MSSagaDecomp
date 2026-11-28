#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern void GLB_SetCharaUnitExSobi(LdmsUnitModel *unit);
/* code */
/* Sets up the extra equipment of all eleven character units of the fixed game data. */
void func_0051BD78(void)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        GLB_SetCharaUnitExSobi((LdmsUnitModel *)0x01FDEDA8 + i);
    }
}
