#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 unk4; s16 unk8; s16 unkA; s32 unkC; s32 unk10; s32 unk14; u32 lastVsync; } SntanalysewWork;
extern Task *D_00601700;
/* code */
/* Starts closing the all-units window (state 3 fades it out) and clears the info message. */
void SNTALLW_Close(void)
{
    if (D_00601700 != NULL) {
        ((SntanalysewWork *)D_00601700->state)->state = 3;
        INFOW_ChangeMessage(-1, NULL);
    }
}
