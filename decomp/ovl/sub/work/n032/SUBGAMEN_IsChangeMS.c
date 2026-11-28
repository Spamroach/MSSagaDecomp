#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSWinWork { u8 state; s8 fade; u8 pad2[2]; s32 closing; s32 scene; s32 texture; s32 model; s32 chara; u8 pad18[8]; f32 pos[3]; f32 rot[3]; } MSWinWork;
extern Task *D_006C43F0;
/* code */
/* Returns 1 when the mobile suit window is absent or is not still loading its model. */
s32 SUBGAMEN_IsChangeMS(void)
{
    if (D_006C43F0 == NULL) {
        return 1;
    }
    return ((MSWinWork *)D_006C43F0->state)->state != 2;
}
