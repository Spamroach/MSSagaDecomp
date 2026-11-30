#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntanalysewWork { u8 state; u8 zeneiNum; u8 koeiNum; u8 pad3; s32 unk4; s16 unk8; s16 unkA; s32 unkC; s32 unk10; s32 unk14; u32 lastVsync; } SntanalysewWork;
extern Task *D_00601700;
/* code */
/* Returns the all-units window's pad result (-1 while open, 2 cancel, 3 confirm). */
s32 SNTALLW_GetPaddata(void)
{
    return ((SntanalysewWork *)D_00601700->state)->unk10;
}
