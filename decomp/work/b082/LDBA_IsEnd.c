#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbLoadWork { u8 step; u8 request; s8 readId; } LdbLoadWork;
extern Task *D_0028606C;
/* code */
/* Returns whether the battle-animation load task has finished (request 3). */
s32 LDBA_IsEnd(void)
{
    return ((LdbLoadWork *)D_0028606C->state)->request == 3;
}
