#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct NaibuCharaRec { u8 msNo; s8 charge; s16 tp; s16 hp; u8 pad6[2]; s32 unk8; } NaibuCharaRec;
/* code */
/* Returns 0 if a party member can choose the unit-change command (a reserve slot is filled, positive charge, no blocking status), else -1. */
s32 SentoNaibu_KotaiCmdChk(u8 id)
{
    s8 msIjyo[16];
    s8 charIjyo[16];
    s32 msNum;
    s32 charNum;
    s32 i;
    s32 reserve;

    if (id >= 6) {
        goto fail;
    }
    reserve = 0;
    if (NAIBU_DATA->mikata[3] != 0xFF) {
        reserve = 1;
    }
    if (NAIBU_DATA->mikata[4] != 0xFF) {
        reserve = 1;
    }
    if (NAIBU_DATA->mikata[5] != 0xFF) {
        reserve = 1;
    }
    if (reserve) {
        goto ok;
    }
fail:
    return -1;
ok:
    if (NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge <= 0) {
        goto fail;
    }
    msNum = Naibu_GetMsJyotaiIjyo(id, msIjyo);
    charNum = Naibu_GetCharJyotaiIjyo(id, charIjyo);
    if (msNum == 0 && charNum == 0) {
        return 0;
    }
    for (i = 0; i < msNum; i++) {
        if (msIjyo[i] == 4) {
            goto fail;
        }
    }
    for (i = 0; i < charNum; i++) {
        if (charIjyo[i] == 2) {
            goto fail;
        }
    }
    return 0;
}
