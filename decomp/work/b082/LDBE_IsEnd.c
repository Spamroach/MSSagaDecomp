#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdbLoadWork { u8 step; u8 request; s8 readId; } LdbLoadWork;
extern Task *D_00286074;
/* code */
/* Returns whether the battle-effect load task has finished (request 3). */
s32 LDBE_IsEnd(void)
{
    return ((LdbLoadWork *)D_00286074->state)->request == 3;
}
