/* Matching notes (plain C, no asm tricks, but several unusual spellings are needed):
 * - done[i] = 1 in the first loop sits in a do { } while (0) block, as a statement macro would leave it.
 *   The extra loop level gives the hoisted constant 1 a higher reference count, so it gets $a1 ahead of
 *   the D_005EC4C0 address, and keeps its load in front of that address.
 * - targets is assigned again before some use sites in the counter loop (the original recomputes act + 1
 *   + i there; one assignment lets gcse merge the addresses and shifts every callee-saved register),
 * - noCounter is a second flag variable next to busy; it is reused to hold the 1 stored into
 *   counter.unkD (same register, $a1, in the original),
 * - count++ comes after the func_00557128 call,
 * - the 0xFF stored into bytes goes through the local noUnit and the final done[id] = 1 through acted;
 *   acted = 0 at the top of the round loop only makes acted a variable with two assignments (otherwise
 *   the loop pass merges the constant with the hoisted compare constants),
 * - i = 0 comes after SK_TurnUserMake, the HP drain indexes act->unk174[id][1] directly. */
#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[2]; u8 unk12; u8 pad13[0x15]; u8 unk28; u8 pad29[9]; u8 unk32; u8 pad33[0x35]; u8 unk68; SentoActHit hit[11]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; s16 unk384[11][12]; u8 unk48C[11][12]; s32 hp[11][12]; s16 tp[11][12]; s32 unk828[11][12]; u8 padA38[0x210]; } SentoActResult;
extern SentoActResult actionResult[];
extern SentoActResult counterResult[][8];
extern u8 counterUser[];
extern u8 D_005EC4C0[];
extern u8 D_005EC4D0[];
extern SentoComd D_005EC4E0[];
extern u8 D_005EC5C0[2];
extern u8 D_005EC5C8[2];
extern void SK_TurnUserMake(u8 *order, SentoComd *cmd);
extern void SK_WeaponTypeSet(u8 unit, u16 *weapons);
extern void func_00556B60(void);
extern void func_00557128(SentoComd *cmd, SentoActResult *act, u8 counter, u8 flag);
extern s32 func_00562018(SentoActResult *act);
extern s32 func_00562130(u16 waza);
extern void func_005645E0(SentoComd *cmd);
extern s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai);
extern s32 Naibu_MsJyotaiChk(u8 no, s8 jyotai);
extern s32 SentoNaibu_KodoKanoChk(u8 id);
extern s32 SentoNaibu_ChargeHangekiChk(u16 charNo);
extern s32 SentoNaibu_GetSobiBuki(u8 id, u16 *items, u16 *kinds);
extern s32 SentoNaibu_GetNowCharge(u8 id);
extern s16 Sento_GetSentoTurn(void);
extern s32 Naibu_HpZogen(u8 id, s32 amount);
extern s32 Naibu_GetNowTp(u8 id);
/* code */
/* Resolves one battle round: runs every unit's command in turn order into actionResult[], adds the
 * counter attacks of the targets and the per-turn HP drain, and returns the number of turns made. */
u8 SK_SentoKeisanMain(SentoComd *cmd)
{
    u8 order[16];
    u8 done[16];
    u16 items[8];
    s16 kinds[8];
    u16 list[8];
    u16 listKind[8];
    u16 weapons[16];
    SentoComd counter;
    SentoActResult *act;
    SentoComd *c;
    SentoComd *tc;
    u8 *targets;
    u8 i;
    u8 id;
    u8 turn;
    u8 loop;
    u8 count;
    u8 cnt;
    u8 best;
    u8 noUnit;
    u8 acted;
    s32 k;
    s32 n;
    s32 kodo;
    s32 busy;
    s32 noCounter;
    s16 maxv;
    s16 v;

    i = 0;
    func_00556B60();
    do {
        D_005EC4C0[i] = 0;
        if ((i < 3 || i >= 6) && cmd[i].unk0 != 0xFF) {
            done[i] = 0;
        } else {
            do {
                done[i] = 1;
            } while (0);
        }
        i++;
    } while (i < 11);
    D_005EC5C8[1] = 0;
    D_005EC5C8[0] = 0;
    loop = 0;
    turn = 0;
    do {
        acted = 0;
        D_005EC5C0[1] = 0;
        counterUser[turn] = 0;
        D_005EC5C0[0] = 0;
        SK_TurnUserMake(order, cmd);
        i = 0;
        do {
            id = order[i];
            act = &actionResult[turn];
            if (id == 0xFF) {
                break;
            }
            if (done[id] == 1) {
                goto next;
            }
            if (D_005EC4D0[id] == 1 && Naibu_CharJyotaiChk(id, 1) == 0) {
                /* restore the command saved before the unit was disabled */
                cmd[id].unk0 = D_005EC4E0[id].unk0;
                for (k = 0; k < 12; k++) {
                    cmd[id].unk1[k] = D_005EC4E0[id].unk1[k];
                }
                cmd[id].unkD = D_005EC4E0[id].unkD;
                cmd[id].unkE = D_005EC4E0[id].unkE;
                cmd[id].unk10 = D_005EC4E0[id].unk10;
                D_005EC4D0[id] = 0;
            }
            c = &cmd[id];
            kodo = SentoNaibu_KodoKanoChk(c->unk0);
            if (kodo != 0) {
                if (TekiMikataHantei(c->unk0) != -1 && Naibu_MsJyotaiChk(c->unk0, 6) != 1) {
                    c->unkD = 0;
                    kodo = 0;
                }
                if (kodo < 0) {
                    goto next;
                }
            }
            if (D_005EC4D0[id] == 0) {
                func_005645E0(c);
            }
            func_00557128(c, act, 0, D_005EC4D0[id]);
            SK_WeaponTypeSet(c->unk0, weapons);
            if (((c->unkD == 1 && func_00562130(c->unkE) == 0 && (u32)(c->unkE - 0x34F) >= 4 &&
                  act->hit[c->unk0].result == 0xFF) ||
                 (c->unkD == 3 && SentoNaibu_ChargeHangekiChk(c->unkE) == 1 &&
                  (weapons[0] != 0xFFFF || weapons[1] != weapons[0]) && act->hit[c->unk0].result == 0xFF)) &&
                (GLB_DATA->unk12F53 == 1 || Sento_GetSentoTurn() > 0)) {
                /* the targets that can still act strike back */
                count = 0;
                if (SentoNaibu_KodoKanoChk(act->chara[0]) == 0) {
                    i = 0;
                    do {
                        targets = &act->chara[1];
                        if (targets[i] == 0xFF) {
                            break;
                        }
                        if (act->chara[0] < 6) {
                            if (targets[i] < 6) {
                                goto nextTarget;
                            }
                        } else {
                            if (targets[i] >= 6) {
                                goto nextTarget;
                            }
                        }
                        if (SentoNaibu_KodoKanoChk(targets[i]) != 0) {
                            goto nextTarget;
                        }
                        if (Naibu_MsJyotaiChk(targets[i], 2) != 0) {
                            goto nextTarget;
                        }
                        tc = &cmd[targets[i]];
                        busy = 0;
                        if (tc->unkD == 5 || tc->unkD == 6 || (tc->unkD == 3 && tc->unkE == 0x2A) || tc->unkD == 8) {
                            busy = 1;
                        }
                        if (busy) {
                            goto nextTarget;
                        }
                        targets = &act->chara[1];
                        n = SentoNaibu_GetSobiBuki(targets[i], items, (u16 *)kinds);
                        cnt = 0;
                        for (k = 0; k < n; k++) {
                            if (kinds[k] == 0) {
                                list[cnt] = items[k];
                                listKind[cnt++] = kinds[k];
                            }
                        }
                        if (cnt == 0) {
                            goto nextTarget;
                        }
                        noCounter = 0;
                        if (c->unkD == 3) {
                            for (k = 0; k < 3; k++) {
                                if (GLB_DATA->unk12024[c->unkE].unk1C[k] == 0x38) {
                                    noCounter = 1;
                                    break;
                                }
                            }
                        }
                        if (noCounter) {
                            goto nextTarget;
                        }
                        counter.unk0 = targets[i];
                        counter.unk1[0] = act->chara[0];
                        noUnit = 0xFF;
                        counter.unk1[1] = noUnit;
                        noCounter = 1;
                        counter.unkD = noCounter;
                        maxv = 0;
                        for (k = 0; k < cnt; k++) {
                            v = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[list[k]].unk20].unk2;
                            if (v >= maxv) {
                                maxv = v;
                                best = k;
                            }
                        }
                        counter.unkE = list[best];
                        if (listKind[best] == 4) {
                            counter.unkE |= 0x8000;
                        }
                        counter.unk10 = 0xFFFF;
                        func_00557128(&counter, &counterResult[turn][i], 1, 0);
                        count++;
                    nextTarget:
                        i++;
                    } while (i < 12);
                }
                counterUser[turn] = count;
            }
            if (func_00562018(act) == 0 && Naibu_MsJyotaiChk(id, 0) == 1) {
                /* HP drain of the unit */
                act->unk174[id][1] = -(Naibu_GetMaxHp(id) / 10);
                if (Naibu_GetNowHp(id) + act->unk174[id][1] <= 0) {
                    act->unk174[id][1] = 1 - Naibu_GetNowHp(id);
                }
                act->hp[id][1] = Naibu_HpZogen(id, act->unk174[id][1]);
                act->tp[id][1] = Naibu_GetNowTp(id);
                act->unk48C[id][1] = SentoNaibu_GetNowCharge(id);
                act->hit[id].pad1[0] = 0x20;
            }
            acted = 1;
            done[id] = acted;
            turn++;
            break;
        next:
            i++;
        } while (i < 8);
        for (k = 0; k < 11 && done[k] != 0; k++) {
        }
        if (k == 11 || func_00562018(act) == 1) {
            if (turn < 7) {
                act = &actionResult[turn + 1];
                noUnit = 0xFF;
                act->chara[0] = noUnit;
            }
            break;
        }
        loop++;
    } while (loop < 8);
    return turn;
}
