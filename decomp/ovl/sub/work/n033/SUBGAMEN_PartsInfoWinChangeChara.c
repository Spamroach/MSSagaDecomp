#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct PartsInfoWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; s8 cursor; s8 suspend; u8 unk6; u8 redraw; s32 chara; s32 x; s32 y; s32 camera; s32 unk18; u16 item[10]; s32 result; u8 unk34; u8 pad35[3]; } PartsInfoWinWork;
extern Task *D_006C44A0;
/* code */
/* Switches the parts info window to another unit (cursor back to the top when it changes) and requests a redraw. */
void SUBGAMEN_PartsInfoWinChangeChara(s32 chara)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    if (work->chara != chara) {
        work->cursor = 0;
    }
    work->chara = chara;
    work->redraw = 1;
}
