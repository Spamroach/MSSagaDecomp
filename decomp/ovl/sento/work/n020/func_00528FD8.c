#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u8 pad20[4]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgWeapon { u16 part; s8 charge; u8 flag; } BlgWeapon;
typedef struct BlgWeaponList { s32 count; BlgWeapon entry[6]; } BlgWeaponList;
typedef union BlgCmd { struct { u16 no; s8 priority; u8 target; u8 effect; u8 pad5; s8 weaponList; s8 weaponIdx; } f; s32 w[2]; } BlgCmd;
typedef struct BlgTechList { s32 count; BlgCmd entry[8]; } BlgTechList;
typedef struct BlgChargeList { s32 count; BlgCmd entry[14]; BlgWeaponList weapons[14]; } BlgChargeList;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 msJyotai2; s16 usableCharge; s16 chargeKind; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestWeapons; s8 bestTechs; s8 bestCharges; s8 maxCharge2; } BlgEnemy;
typedef struct BlgDecision { u8 kind; u8 target; u16 waza; u16 unk4; u8 kodo; u8 unk7; } BlgDecision;
typedef struct BlgManager { s16 turn; u8 unk2; u8 unk3; u8 pad4[0x86]; u8 unk8A; s8 unk8B; s8 unk8C; u8 unk8D; u8 unk8E; u8 unk8F; u8 unk90; u8 unk91; u8 unk92; u8 unk93; u8 unk94; u8 unk95; u8 unk96; u8 unk97; u8 unk98; u8 unk99; u8 unk9A; u8 unk9B; u8 unk9C; u8 unk9D; u8 unk9E; u8 unk9F[3]; u8 padA2[2]; BlgMember unkA4[3]; BlgEnemy unk158[5]; BlgDecision unk8650[5]; } BlgManager;
typedef struct BlgLogicPtn { s16 logic; s16 unk2; s16 hpRate; s16 percent; } BlgLogicPtn;
extern BlgManager *BLGV_man;
extern u8 BLGV_save[0xC0];
typedef struct BlgSaveWork { u8 *cur[5]; u8 *start[5]; u8 pad28[0x8C]; u8 bossFlag; u8 condFlag; u8 unkB6; u8 padB7[9]; } BlgSaveWork;
#define BLG_SAVE ((BlgSaveWork *)BLGV_save)
typedef struct BlgScriptAct { u8 kind; u8 type; u16 waza; } BlgScriptAct;
extern BlgScriptAct D_0058FE48[];
extern u8 *D_00592DF0[];
extern s32 BLGF_LogicBoss_EnemyToBoss(s32 chara, s32 nth);
extern u8 *func_00529B28(BlgEnemy *e, u8 *p, u8 *end, s32 code);
extern s32 BLGF_GetChargeCategory(BlgEnemy *e, s32 id);
extern s32 BLGF_GetTechnicAttckDamage(BlgEnemy *e, s32 id);
extern s32 BLGF_GetTechnicCategory(BlgEnemy *e, s32 id);
extern s32 BLGF_GetTarget(s32 kind);
extern s32 BLGF_QueryWeapon(s32 kind);
extern void func_0052C048(BlgEnemy *e, s32 kind, BlgDecision *d);
extern void func_0052C1A8(BlgEnemy *e, s32 target, BlgDecision *d);
extern void func_0052C268(BlgDecision *d, s32 flags);
extern s32 func_0052C478(BlgEnemy *e, s32 waza, s32 kind, s32 *outTarget, s32 limit);
extern s32 func_0052CCF8(BlgEnemy *e, s32 waza, s32 kind, s32 *outTarget);
/* code */
/* Boss logic: runs the enemy's logic script (conditions 0x4x, plan steps 0x0x-0x3x, jumps 0x5x) and fills in its battle decision. */
s32 func_00528FD8(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    s32 out;            /* target found by the condition / charge checks */
    u8 *resume;         /* where the charge search may stop when the plan is retried */
    u8 *mark;           /* last 0x0x step looked at */
    s32 stuck;          /* how often a full-charge step was skipped */
    s32 forced;         /* the step forces its technic even without a target */
    s32 found;          /* a condition (0x4x) matched */
    s32 param;          /* the matched condition's 24-bit parameter */
    u8 *p;
    u8 *next;
    u8 *q;
    s32 done;
    s32 first;          /* first step after a boss change; later reused as a target limit */
    s32 gotKind;
    s32 wazaNo;
    s32 kind;
    s32 type;
    s32 arg;
    s32 n;
    s32 code;
    s32 op;
    s32 level;
    s32 ok;
    s32 res;
    s32 target;
    s32 weaponKind;
    s32 category;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    u16 *wazaList;
    BlgWeapon *we;
    BlgWeapon *cwe;
    BlgCmd *cmd;
    BlgScriptAct *act;

    d->target = 0xE;
    d->kodo = 5;
    d->kind = 0;
    d->waza = 0xFFFF;
    d->unk4 = 0xFFFF;
    d->unk7 = 9;
    stuck = 0;
    forced = 0;
    found = 0;
    param = -1;
    if (BLG_SAVE->cur[e->id] == NULL) {
        BLG_SAVE->cur[e->id] = BLG_SAVE->start[e->id] = D_00592DF0[BLGF_LogicBoss_EnemyToBoss(e->tekiNo, 0)];
    }

    /* 1: scan the conditions (0x4x) of the script; the first one that holds decides the action */
restart:
    resume = NULL;
    if (!(e->charaJyotai & 0xC000)) {
        done = 0;
        p = BLG_SAVE->start[e->id];
        for (;;) {
            for (;;) {
                if ((*p & 0xF0) == 0x40) {
                    break;
                }
                if ((*p & 0xF0) == 0x50) {
                    done = 1;
                    break;
                }
                p += *p & 0xF;
            }
            if (done) {
                break;
            }
            kind = p[1];
            param = (p[4] << 16) | (p[3] << 8) | p[2];
            type = D_0058FE48[kind].type;
            arg = p[5];
            if (type == 0) {
                if (kind == 9) {
                    if (param >= e->nowHp) {
                        found = 0;
                        param = -1;
                        BLG_SAVE->cur[e->id] = BLG_SAVE->start[e->id] = D_00592DF0[BLGF_LogicBoss_EnemyToBoss(e->tekiNo, arg)];
                        BLG_SAVE->bossFlag |= 1 << e->id;
                        goto restart;
                    }
                } else if (func_0052C478(e, D_0058FE48[kind].waza, e->no + 6, &out, param) != 0) {
                    found = 1;
                } else if (arg != 8) {
                    if (func_0052C478(e, D_0058FE48[kind].waza, 0xC, &out, param) != 0) {
                        found = 1;
                    }
                }
            } else if (type == 1) {
                if (func_0052C478(e, D_0058FE48[kind].waza, e->no + 6, &out, param + 1) != 0) {
                    found = 1;
                } else if (arg != 8) {
                    if (func_0052C478(e, D_0058FE48[kind].waza, 0xC, &out, param + 1) != 0) {
                        found = type;
                    }
                }
            }
            if (found) {
                act = &D_0058FE48[kind];
                code = act->kind;
                d->target = out + 6;
                d->kind = code;
                d->waza = act->waza;
                BLG_SAVE->condFlag |= 1 << e->id;
                goto decide;
            }
            p += *p & 0xF;
        }
    }

    /* 2: run the steps of the plan from the current position */
run:
    first = (BLG_SAVE->bossFlag >> e->id) & 1;
    BLG_SAVE->condFlag &= ~(1 << e->id);
    wazaNo = 0;
    forced = 0;
    done = 0;
    gotKind = 0;
    p = BLG_SAVE->cur[e->id];
    for (;;) {
        switch (*p >> 4) {
        case 0:
            wazaNo = 0;
            if (gotKind) {
                done = 1;
                break;
            }
            if (e->nowCharge >= e->maxCharge - 2) {
                next = p + (*p & 0xF);
                if ((next[0] & 0xF0) == 0x10 && next[1] == 6) {
                    p = next;
                    if (++stuck < 9) {
                        break;
                    }
                    p += next[0] & 0xF;
                    goto fullCharge;
                }
            }
            mark = p;
            if (first) {
                first = 0;
            } else if (e->nowCharge >= mark[1] && mark[1] != 0) {
                break;
            }
        check:
            if (p[1] == 0) {
                next = p + (*p & 0xF);
                if ((next[0] & 0xF0) == 0x10 && next[1] == 2) {
                    next += next[0] & 0xF;
                    if ((next[0] & 0xF0) == 0x20) {
                        code = next[1] | (next[2] << 8);
                        if (code == 0x43 || code == 0x44 || code == 0x45) {
                            forced = 1;
                            break;
                        }
                        if ((code == 0x26 || code == 0x27) && e->nowCharge < e->maxCharge) {
                            forced = 1;
                            break;
                        }
                    }
                }
            }
            q = NULL;
            for (level = e->nowCharge; level > 0; level--) {
                q = func_00529B28(e, p, resume, level);
                if (q != NULL) {
                    break;
                }
            }
            if (q != NULL) {
                p = q;
                break;
            }
            if (e->nowCharge >= e->maxCharge - 2) {
            fullCharge:
                d->kind = 5;
            } else {
                d->kind = 6;
            }
            done = 1;
            break;
        case 1:
            if (!gotKind) {
                if ((e->charaJyotai & 0x4000) && (p[1] == 2 || p[1] == 3)) {
                    goto check;
                }
                d->kind = p[1];
                gotKind = 1;
            } else {
                done = 1;
            }
            break;
        case 2:
            wazaList = &d->waza;
            wazaList[wazaNo++] = p[1] | (p[2] << 8);
            break;
        case 3:
            func_0052C048(e, p[1], d);
            break;
        case 5:
            n = p[1];
            p = BLG_SAVE->start[e->id];
            for (;;) {
                op = *p;
                if ((op & 0xF0) == 0) {
                    n--;
                }
                if (n == 0) {
                    break;
                }
                p += op & 0xF;
            }
            continue;
        }
        if (done) {
            break;
        }
        p += *p & 0xF;
    }
    BLG_SAVE->cur[e->id] = p;

    /* 3: check the chosen action and fill in its target */
decide:
    switch (d->kind) {
    case 1:
        weaponKind = BLGF_QueryWeapon(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[d->waza].unk20].unkF);
        if (weaponKind >= 0) {
            if (weaponKind == 0) {
                d->kodo = 1;
                i = 0;
            } else {
                d->kodo = 0;
                i = 1;
            }
            d->unk7 = 0;
            count = e->weapons[i].count;
            we = e->weapons[i].entry;
            for (j = 0; j < count; j++, we++) {
                if (d->waza == we->part) {
                    d->waza |= we->flag << 15;
                    break;
                }
            }
        }
        func_0052C1A8(e, 1, d);
        break;
    case 3:
        ok = 1;
        res = 0;
        if (BLGF_GetChargeCategory(e, d->waza) == 1) {
            target = 0xC;
            if (e->unk46 == 8) {
                target = e->no + 6;
            }
            if (found) {
                target = d->target;
            }
            res = func_0052CCF8(e, d->waza, target, &out);
            if (res != 0) {
                d->target = out + 6;
            } else {
                ok = 0;
            }
        }
        if (!ok) {
            resume = resume ? resume : mark;
            goto run;
        }
        goto chargeSearch;
    chargeHit:
        d->unk4 |= cwe->flag << 15;
        goto weaponDone;
    chargeSearch:
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk12024[d->waza].unk1B), d);
        func_0052C268(d, res);
        for (i = 0; i < 11; i++) {
            count = e->charges[i].count;
            cmd = e->charges[i].entry;
            for (j = 0; j < count; j++, cmd++) {
                if (d->waza == cmd->f.no && cmd->f.weaponIdx >= 0) {
                    /* written as integer arithmetic: the original computes the index part first */
                    cwe = ((BlgWeaponList *)(cmd->f.weaponIdx * sizeof(BlgWeaponList) + (u32)e->charges[i].weapons))->entry;
                    for (k = 0; k < count; k++, cwe++) {
                        if (d->unk4 == cwe->part) {
                            goto chargeHit;
                        }
                    }
                }
            }
        }
    weaponDone:
        d->kodo = 2;
        d->unk7 = 9;
        if (BLGF_GetChargeCategory(e, d->waza) == 0) {
            d->unk7 = 0;
        }
        break;
    case 2:
        res = 0;
        ok = 1;
        category = BLGF_GetTechnicCategory(e, d->waza);
        first = -1;     /* target limit for func_0052C478 */
        switch (category) {
        case 0:
            if (BLGF_GetTechnicAttckDamage(e, d->waza) == 0) {
                res = func_0052C478(e, d->waza, d->target, &out, -1);
                if (res == 0) {
                    res = func_0052C478(e, d->waza, 0xB, &out, -1);
                    if (res != 0) {
                        d->target = out;
                    } else {
                        ok = 0;
                    }
                }
            }
            break;
        case 1:
        case 2:
            target = 0xC;
            if (e->unk46 == 8) {
                target = e->no + 6;
            }
            if (found) {
                target = d->target;
                first = param;
            }
            res = func_0052C478(e, d->waza, target, &out, first);
            if (res != 0) {
                d->target = out + 6;
            } else if (!forced) {
                ok = 0;
            }
            break;
        }
        if (!ok) {
            resume = resume ? resume : mark;
            goto run;
        }
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
        func_0052C268(d, res);
        d->kodo = 3;
        d->unk7 = 9;
        if (res == 1) {
            BLGV_man->unk8B |= res << e->no;
        }
        if (BLGF_GetTechnicCategory(e, d->waza) == 0) {
            d->unk7 = 0;
        }
        break;
    case 5:
    case 6:
        d->target = 0xE;
        d->waza = 0xFFFF;
        d->kodo = 4;
        if (d->kind == 5) {
            d->unk7 = 2;
        } else {
            d->unk7 = 1;
        }
        break;
    }
    return 1;
}
