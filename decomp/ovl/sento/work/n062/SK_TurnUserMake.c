#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
extern s32 SentoNaibu_GetHayasa(u8 id);
extern u8 D_0059DE20[];
extern u16 D_0059DE60[5];
extern u16 D_0059DE70[8];
/* code */
/* Builds the turn's acting order: units sorted by speed (with priority skills first), ties shuffled,
 * units that do not act marked 0xFF. */
void SK_TurnUserMake(u8 *order, SentoComd *cmd)
{
    s32 speed[11];
    s32 tie[11];
    s32 i;
    s32 j;
    s32 k;
    s32 hayasa;
    s32 best;
    s32 bestSpeed;
    s32 tmpSpeed;
    u8 tmpOrder;
    s32 tieNum;
    s32 tieStart;
    s32 a;
    s32 b;
    s32 tmp;
    u16 waza;

    for (i = 0; i < 11; i++, cmd++) {
        speed[i] = -1;
        order[i] = i;
        if (i >= 3 && i < 6) {
            continue;
        }
        if (cmd->unk0 == 0xFF) {
            continue;
        }
        speed[i] = hayasa = SentoNaibu_GetHayasa(i);
        if (cmd->unkD == 3) {
            waza = cmd->unkE;
            if (waza >= 0x31) {
                if (waza == 0x4E || waza == 0x51 || waza == 0x61 || waza == 0x63 || waza == 0x5F
                    || waza == 0x60 || waza == 0x68 || waza == 0x67 || waza == 0x6E || waza == 0x52) {
                    speed[i] += 0x11170;
                    continue;
                }
                waza = D_0059DE20[waza - 0x31];
            }
            for (j = 0; j < 5; j++) {
                if (waza == D_0059DE60[j]) {
                    speed[i] += 0x11170;
                    goto next;
                }
            }
            for (j = 0; j < 8; j++) {
                if (waza == D_0059DE70[j]) {
                    speed[i] += 30000;
                    goto next;
                }
            }
        } else if (cmd->unkD == 5) {
            speed[i] = hayasa + 10000;
        }
    next:;
    }

    for (i = 0; i < 11; i++) {
        bestSpeed = speed[i];
        best = i;
        for (j = i; j < 11; j++) {
            if (bestSpeed < speed[j]) {
                bestSpeed = speed[j];
                best = j;
            }
        }
        tmpSpeed = speed[i];
        tmpOrder = order[i];
        speed[i] = speed[best];
        order[i] = order[best];
        speed[best] = tmpSpeed;
        order[best] = tmpOrder;
    }

    tmpSpeed = speed[0];
    tieNum = 0;
    for (i = 1; i < 11; i++) {
        if (tmpSpeed == speed[i]) {
            if (tieNum == 0) {
                tieStart = i - 1;
                tieNum = 1;
                tie[0] = order[tieStart];
            }
            tie[tieNum++] = order[i];
        } else {
            if (tieNum > 0) {
                for (k = 0; k < 20; k++) {
                    a = (RND_Godo0() >> 8) * tieNum >> 24;
                    b = (RND_Godo0() >> 8) * tieNum >> 24;
                    if (a != b) {
                        tmp = tie[a];
                        tie[a] = tie[b];
                        tie[b] = tmp;
                    }
                }
                for (k = 0; k < tieNum; k++) {
                    order[tieStart++] = tie[k];
                }
                tieNum = 0;
            }
            tmpSpeed = speed[i];
        }
    }

    for (i = 0; i < 11; i++) {
        if (speed[i] == -1) {
            order[i] = 0xFF;
        }
    }
}
