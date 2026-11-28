#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; s8 charge; s16 tp; s16 hp; u8 pad6[2]; s32 unk8; } NaibuCharaRec;
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; s8 charge; u8 pad9[7]; } NaibuTekiRec;
/* code */
/* Returns the current charge of a party member or enemy (-1 if the unit does not exist). */
s32 SentoNaibu_GetNowCharge(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
    }
    if (side == 2) {
        id -= 6;
        return NAIBU_DATA->teki[id].charge;
    }
    return -1;
}
