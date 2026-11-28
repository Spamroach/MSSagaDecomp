#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; s8 charge; s16 tp; s16 hp; u8 pad6[2]; s32 unk8; } NaibuCharaRec;
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; s8 charge; u8 pad9[7]; } NaibuTekiRec;
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern s32 KogekiKanoBukiChk(u16 itemNo);
/* code */
/* Returns 0 if a unit can choose the attack command (a usable weapon within its charge and no blocking status), else -1. */
s32 SentoNaibu_KogekiCmdChk(u8 id)
{
    s8 msIjyo[16];
    s8 charIjyo[16];
    u16 items[8];
    u16 kinds[8];
    s32 found;
    s32 side;
    s32 charge;
    s32 msNum;
    s32 charNum;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        charge = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
        SentoNaibu_GetSobiBuki(id, items, kinds);
    } else if (side == 2) {
        charge = NAIBU_DATA->teki[id - 6].charge;
        SentoNaibu_GetSobiBuki(id, items, kinds);
    } else {
        return -1;
    }
    found = 0;
    for (i = 0; i < 7 && items[i] != 0xFFFF; i++) {
        if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20].unk0 <= charge && KogekiKanoBukiChk(items[i])) {
            found = 1;
            break;
        }
    }
    if (!found) {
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
        if (msIjyo[i] == 2 && side == 1) {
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
