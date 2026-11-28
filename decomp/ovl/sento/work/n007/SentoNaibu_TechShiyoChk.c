#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; s8 charge; s16 tp; s16 hp; u16 flags; s32 unk8; } NaibuCharaRec;
typedef struct NaibuTekiRec { u16 id; s16 tp; s32 hp; s8 charge; u8 pad9; u16 flags; s32 unkC; } NaibuTekiRec;
extern s32 SentoNaibu_SelectTechTaishoChk(u8 userNo, u8 targetNo, u16 techNo);
/* code */
/* Checks whether a unit can use a technique now: 0 = usable, -1 = no TP/blocked/no target, -2 = no charge, -3 = no unit. */
s32 SentoNaibu_TechShiyoChk(u8 id, u16 techNo)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 side;
    s32 tp;
    s32 msNum;
    s32 charNum;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        tp = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].tp;
    } else if (side == 2) {
        tp = NAIBU_DATA->teki[id - 6].tp;
    } else {
        return -3;
    }
    if (tp < GLB_DATA->unk116D8[techNo].unk18) {
        return -1;
    }
    if (side == 1) {
        if (NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge <= 0) {
            return -2;
        }
    } else if (side == 2) {
        if (NAIBU_DATA->teki[id - 6].charge <= 0) {
            return -2;
        }
    }
    msNum = Naibu_GetMsJyotaiIjyo(id, msJyotai);
    charNum = Naibu_GetCharJyotaiIjyo(id, charJyotai);
    for (i = 0; i < msNum; i++) {
        if (msJyotai[i] == 4) {
            return -1;
        }
    }
    for (i = 0; i < charNum; i++) {
        if (charJyotai[i] == 2) {
            return -1;
        }
        if (charJyotai[i] == 0 && side == 1) {
            return -1;
        }
    }
    for (i = 0; i < 11; i++) {
        if (SentoNaibu_SelectTechTaishoChk(id, i, techNo) == 0) {
            return 0;
        }
    }
    return -1;
}
