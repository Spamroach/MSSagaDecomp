#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct TokushuInfoWinWork { u8 state; u8 unk1; u8 slot; u8 item; u16 part; u8 pad6[2]; s32 unk8; s32 unkC; } TokushuInfoWinWork;
extern Task *D_006C66D8;
/* code */
/* Shows the given part in the special-ability info window without selecting an equipment slot. */
void SUBGAMEN_TokushuInfoWinChangeItem2(u16 part)
{
    TokushuInfoWinWork *work;

    work = (TokushuInfoWinWork *)D_006C66D8->state;
    work->part = part;
    work->item = 0xFF;
}
