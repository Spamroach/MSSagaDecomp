#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlSaveWork { s32 unk0; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; } SlSaveWork;
extern Task *D_005450C8;
/* code */
/* Returns the save screen's current status. */
s32 SL_GetGameDataSaveStat(void)
{
    return ((SlSaveWork *)D_005450C8->state)->stat;
}
