#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbnState { u16 step; s8 bone; s8 readId; } LdbnState;
extern Task *D_00286068;
/* code */
/* Returns whether the bone model loader has finished. */
s32 LDBN_IsEnd(void)
{
    return ((LdbnState *)D_00286068->state)->bone == 2;
}
