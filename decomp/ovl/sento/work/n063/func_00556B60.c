#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[2]; u8 unk12; u8 pad13[0x15]; u8 unk28; u8 pad29[9]; u8 unk32; u8 pad33[0x35]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActResult;
/* The same table seen with each hit record as a plain 12-byte row, as the clear loop walks it. */
typedef struct SentoActResultInit { u8 chara[0xD]; u8 kind; u16 waza; u16 unk10; u8 unk12[11]; u8 unk1D[11]; u8 unk28; u8 pad29[3]; s32 unk2C; s16 unk30; u8 unk32; u8 pad33[1]; s32 unk34; s16 unk38; u8 pad3A[2]; s32 unk3C[11]; u8 unk68; u8 hit[11][12]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; s32 unkA38[11][12]; } SentoActResultInit;
extern SentoActResult actionResult[];
extern SentoActResult counterResult[][8];
extern u8 counterUser[];
extern u16 skCounterShotWeapon[];
extern u8 D_005EC5B8;
extern u8 D_005EC5B9;
extern s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind);
extern s32 SentoNaibu_SentoTokushuKaijyo(u8 id, s8 kind);
/* code */
/* Clears the action and counter result tables of a battle turn and lifts the per-turn special states of every unit. */
void func_00556B60(void)
{
    s32 i;
    s32 j;
    s32 k;
    s32 n;
    SentoActResultInit *act;
    SentoActResultInit *cr;

    D_005EC5B8 = D_005EC5B9 = 0;
    act = (SentoActResultInit *)actionResult;
    for (i = 0; i < 8; i++, act++) {
        act->chara[0] = 0xFF;
        for (j = 0; j < 12; j++) {
            act->chara[j + 1] = 0xFF;
        }
        act->kind = 0;
        act->waza = 0;
        act->unk10 = 0;
        for (j = 0; j < 11; j++) {
            act->unk12[j] = 0;
            act->unk1D[j] = 0xFF;
        }
        act->unk28 = 0;
        act->unk2C = 0;
        act->unk30 = 0;
        act->unk32 = 0;
        act->unk34 = 0;
        act->unk38 = 0;
        act->unk68 = 0;
        for (j = 0; j < 11; j++) {
            for (n = 0; n < 12; n++) {
                act->hit[j][n] = 0xFF;
                act->unkED[j][n] = 0;
                act->unk174[j][n] = 0;
                act->unk384[j][n] = 0;
                act->unk48C[j][n] = 0;
                act->hp[j][n] = 0;
                act->tp[j][n] = 0;
                act->unk828[j][n] = 0;
                act->unkA38[j][n] = 0;
            }
        }
        for (k = 0; k < 8; k++) {
            cr = (SentoActResultInit *)&counterResult[i][k];
            cr->chara[0] = 0xFF;
            for (j = 0; j < 12; j++) {
                cr->chara[j + 1] = 0xFF;
            }
            cr->kind = 0;
            cr->waza = 0;
            cr->unk10 = 0;
            for (j = 0; j < 11; j++) {
                cr->unk12[j] = 0;
            }
            cr->unk28 = 0;
            cr->unk2C = 0;
            cr->unk30 = 0;
            cr->unk32 = 0;
            cr->unk34 = 0;
            cr->unk38 = 0;
            cr->unk68 = 0;
            for (j = 0; j < 11; j++) {
                for (n = 0; n < 12; n++) {
                    cr->hit[j][n] = 0xFF;
                    cr->unkED[j][n] = 0;
                    cr->unk174[j][n] = 0;
                    cr->unk384[j][n] = 0;
                    cr->unk48C[j][n] = 0;
                    cr->hp[j][n] = 0;
                    cr->tp[j][n] = 0;
                    cr->unk828[j][n] = 0;
                    cr->unkA38[j][n] = 0;
                }
            }
        }
    }
    for (i = 0; i < 8; i++) {
        counterUser[i] = 0;
    }
    for (i = 0; i < 11; i++) {
        skCounterShotWeapon[i] = 0xFFFF;
        if (SentoNaibu_SentoTokushuChk(i, 4) > 0) SentoNaibu_SentoTokushuKaijyo(i, 4);
        if (SentoNaibu_SentoTokushuChk(i, 5) > 0) SentoNaibu_SentoTokushuKaijyo(i, 5);
        if (SentoNaibu_SentoTokushuChk(i, 6) > 0) SentoNaibu_SentoTokushuKaijyo(i, 6);
        if (SentoNaibu_SentoTokushuChk(i, 7) > 0) SentoNaibu_SentoTokushuKaijyo(i, 7);
        if (SentoNaibu_SentoTokushuChk(i, 3) > 0) SentoNaibu_SentoTokushuKaijyo(i, 3);
        if (SentoNaibu_SentoTokushuChk(i, 2) > 0) SentoNaibu_SentoTokushuKaijyo(i, 2);
        if (SentoNaibu_SentoTokushuChk(i, 0) > 0) SentoNaibu_SentoTokushuKaijyo(i, 0);
        if (SentoNaibu_SentoTokushuChk(i, 1) > 0) SentoNaibu_SentoTokushuKaijyo(i, 1);
        if (SentoNaibu_SentoTokushuChk(i, 14) > 0) SentoNaibu_SentoTokushuKaijyo(i, 14);
        if (SentoNaibu_SentoTokushuChk(i, 9) > 0) SentoNaibu_SentoTokushuKaijyo(i, 9);
        if (SentoNaibu_SentoTokushuChk(i, 10) > 0) SentoNaibu_SentoTokushuKaijyo(i, 10);
        if (SentoNaibu_SentoTokushuChk(i, 24) > 0) SentoNaibu_SentoTokushuKaijyo(i, 24);
    }
}
