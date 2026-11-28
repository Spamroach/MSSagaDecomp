#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_0028606C;
extern u8 D_00286070;
/* code */
/* Clears the battle animation loader task pointer and flag. */
s32 LDBA_Init(void)
{
    D_0028606C = 0;
    D_00286070 = 0;
    return 1;
}
