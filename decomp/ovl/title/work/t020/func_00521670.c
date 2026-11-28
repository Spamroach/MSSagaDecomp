#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
extern Task *D_005450D0;
/* code */
/* Deletes the save-file list task once it has finished; returns 1 when it did. */
s32 func_00521670(void)
{
    if (((SlFileListWork *)D_005450D0->state)->state == 4) {
        SYS_DelTask(D_005450D0);
        D_005450D0 = NULL;
        return 1;
    }
    return 0;
}
