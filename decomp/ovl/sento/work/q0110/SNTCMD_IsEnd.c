#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00602858[3];
/* code */
/* Returns whether the battle command menu task of a party unit has finished. */
s32 SNTCMD_IsEnd(s32 id)
{
    return D_00602858[id] == NULL;
}
