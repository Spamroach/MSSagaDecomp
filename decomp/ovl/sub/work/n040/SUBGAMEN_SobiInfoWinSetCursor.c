#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SobiInfoWinWork { u8 state; u8 unk1; s8 fade; s8 closing; s32 charaNo; s32 camera; } SobiInfoWinWork;
extern Task *D_006C5330;
/* code */
/* Sets the cursor row of the equipment info window (unk1; ignored while no character is set). */
void SUBGAMEN_SobiInfoWinSetCursor(u8 cursor)
{
    SobiInfoWinWork *work;

    work = (SobiInfoWinWork *)D_006C5330->state;
    if (work->charaNo >= 0) {
        work->unk1 = cursor;
    }
}
