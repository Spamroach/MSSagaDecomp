#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern void SUBGAMEN_SobiInfoWinChangeChara(s32 charaNo);
/* code */
void SUBGAMEN_SobiInfoWinChangeChara(s32 charaNo)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->charaNo = charaNo;
}
