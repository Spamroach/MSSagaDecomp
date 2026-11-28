#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct KakuninWinWork { u8 state; u8 type; u8 pad2[2]; s32 msg[9]; s32 unk28; s32 choice[3]; s32 width; s32 choiceCount; s32 result; s32 unk44; } KakuninWinWork;
extern Task *D_0052ED80;
/* code */
/* Starts closing the confirmation window. */
void SUBGAMEN_KakuninWinClose(void)
{
    ((KakuninWinWork *)D_0052ED80->state)->state = 4;
}
