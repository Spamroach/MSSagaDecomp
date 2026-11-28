#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlSaveWork { s32 unk0; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; } SlSaveWork;
extern Task *D_005450C8;
/* code */
/* Enables pad input for the save screen. */
void SL_GameDataSavePadOn(void)
{
    ((SlSaveWork *)D_005450C8->state)->padOn = 1;
}
