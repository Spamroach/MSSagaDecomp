#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00286074;
extern u8 D_00286078;
/* code */
/* Clears the battle-effect loader state. */
s32 LDBE_Init(void)
{
    D_00286074 = 0;
    D_00286078 = 0;
    return 1;
}
