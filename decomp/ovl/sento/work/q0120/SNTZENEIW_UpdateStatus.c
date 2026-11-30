#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntZeneiWinChara { u8 state; char name[14]; u8 unkF; u8 charaNo; u8 pad11; s16 prim; s16 unk14; s16 nowCharge; s16 maxCharge; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 unk22; s16 unk24; s16 unk26; s16 unk28; s16 unk2A; s16 unk2C; s16 unk2E; s16 unk30; s16 unk32; s16 unk34; s16 unk36; u8 pad38[6]; s8 charaStatus[4]; s8 msStatus[6]; u8 unk48; u8 pad49[3]; f32 x; f32 y; } SntZeneiWinChara;
typedef struct SntZeneiWinKoei { char name[14]; s8 charaNo; u8 padF; s16 prim; s16 nowHp; s16 maxHp; s16 nowTp; s16 maxTp; s16 nowCharge; s16 maxCharge; s8 charaStatus[4]; s8 msStatus[6]; f32 x; f32 y; } SntZeneiWinKoei;
typedef struct SntZeneiWinWork { u8 state; s8 unk1; u8 pad2[2]; s32 suspend; s16 kotaiId; s16 num; s16 unkC; s16 unkE; s16 unk10; u8 pad12[2]; SntZeneiWinChara chara[3]; SntZeneiWinKoei koei; s32 unk140; } SntZeneiWinWork;
extern void WINCMN_GetCharaStatus(u8 charaNo, s8 *list);
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
/* code */
/* Reloads the character and MS status lists of vanguard member `id`, keeping entries already shown first. */
void SNTZENEIW_UpdateStatus(s32 id)
{
    SntZeneiWinChara *chara = &((SntZeneiWinWork *)D_00602874->state)->chara[id];
    s8 charaCur[4];
    s8 msCur[6];
    s8 charaSorted[4];
    s8 msSorted[6];
    s32 n;
    s32 i;
    s32 k;

    WINCMN_GetCharaStatus(id, charaCur);
    WINCMN_GetMSStatus(id, msCur);
    for (i = 0; i < 4; i++) {
        charaSorted[i] = -1;
    }
    n = 0;
    for (i = 0; i < 4; i++) {
        if (chara->charaStatus[i] != -1) {
            k = 0;
            do {
                if (charaCur[k] != -1 && chara->charaStatus[i] == charaCur[k]) {
                    charaSorted[n++] = charaCur[k];
                    charaCur[k] = -1;
                    break;
                }
            } while (++k < 4);
        }
    }
    for (i = 0; i < 4; i++) {
        if (charaCur[i] != -1) {
            charaSorted[n++] = charaCur[i];
        }
    }
    for (i = 0; i < 4; i++) {
        chara->charaStatus[i] = charaSorted[i];
    }
    for (i = 0; i < 6; i++) {
        msSorted[i] = -1;
    }
    n = 0;
    for (i = 0; i < 6; i++) {
        if (chara->msStatus[i] != -1) {
            k = 0;
            do {
                /* the original compares against charaStatus here (copy-paste slip), kept for matching */
                if (msCur[k] != -1 && chara->charaStatus[i] == msCur[k]) {
                    msSorted[n++] = msCur[k];
                    msCur[k] = -1;
                    break;
                }
            } while (++k < 6);
        }
    }
    for (i = 0; i < 6; i++) {
        if (msCur[i] != -1) {
            msSorted[n++] = msCur[i];
        }
    }
    for (i = 0; i < 6; i++) {
        chara->msStatus[i] = msSorted[i];
    }
}
