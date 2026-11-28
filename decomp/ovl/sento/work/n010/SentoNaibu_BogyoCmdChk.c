#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; s8 charge; s16 tp; s16 hp; u8 pad6[2]; s32 unk8; } NaibuCharaRec;
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; s8 charge; u8 pad9[7]; } NaibuTekiRec;
/* code */
/* Returns 0 if a unit can choose the defend command (charge not negative, no blocking status), else -1. */
s32 SentoNaibu_BogyoCmdChk(u8 id)
{
    s8 msIjyo[16];
    s8 charIjyo[16];
    s32 side;
    s32 charge;
    s32 msNum;
    s32 charNum;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        charge = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
    } else if (side == 2) {
        charge = NAIBU_DATA->teki[id - 6].charge;
    } else {
        return -1;
    }
    if (charge < 0) {
        return -1;
    }
    msNum = Naibu_GetMsJyotaiIjyo(id, msIjyo);
    charNum = Naibu_GetCharJyotaiIjyo(id, charIjyo);
    if (msNum == 0 && charNum == 0) {
        return 0;
    }
    for (i = 0; i < msNum; i++) {
        if (msIjyo[i] == 4) {
            return -1;
        }
    }
    for (i = 0; i < charNum; i++) {
        if (charIjyo[i] == 2) {
            return -1;
        }
    }
    return 0;
}
