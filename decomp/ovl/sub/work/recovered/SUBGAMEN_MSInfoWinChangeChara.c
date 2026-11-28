#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void SUBGAMEN_MSInfoWinChangeChara(s32 charaNo);
/* code */
void SUBGAMEN_MSInfoWinChangeChara(s32 charaNo)
{
    MSInfoWinWork *work = (MSInfoWinWork *)D_006C43E8->state;

    work->chara = charaNo;
}
