#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct BlgMember { u8 no; u8 id; u16 charNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 charaJyotai; u16 charNo2; u8 padE; u8 hpRate; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1A[2]; u32 msJyotai; u32 unk20; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; } BlgMember;
typedef struct BlgEnemy { u8 no; u8 id; s16 tekiNo; u8 pad4; s8 maxTechTp; s16 nowTp; s16 maxTp; u16 unkA; u16 charaJyotai; u16 msNo; u8 pad10; u8 hpRate; u8 pad12[2]; s32 nowHp; s32 maxHp; s8 nowCharge; s8 maxCharge; u8 pad1E[2]; u32 msJyotai; u32 unk24; s16 usableCharge; u8 pad2A[2]; s32 kakutoKogeki; s32 shagekiKogeki; s32 soko; s32 chiryoku; s32 seishin; s32 hayasa; u8 unk44; u8 unk45; u8 unk46; u8 unk47; BlgWeaponList weapons[2]; BlgTechList techs[16]; BlgChargeList charges[11]; s8 bestList; s8 bestTechs; s8 bestCharges; s8 maxWeaponCharge; } BlgEnemy;
typedef struct BlgEffectMask { s32 effect; u32 mask; } BlgEffectMask;
extern BlgEffectMask D_00593350[];
extern BlgEffectMask D_00593388[];
extern BlgEffectMask D_005933D0[];
extern s32 func_0052CCA8(BlgEnemy *other, BlgEnemy *e, s32 kind);
/* code */
/* Finds the technique `waza` in the enemy's technique lists and checks whether it is useful on the
 * target (any target for kind 11 = party, 12 = enemies): healing needs a wounded target, status
 * techniques a target without (or with, for cures) the status from the effect tables. Returns the
 * effect value (0 = not useful) and stores the chosen target in *outTarget. `flags` holds the masked
 * status bits of the candidate while they are compared with the full mask. */
s32 func_0052C478(BlgEnemy *e, s32 waza, s32 kind, s32 *outTarget, s32 limit)
{
    BlgMember *members = BLGV_man->unkA4;
    BlgEnemy *enemies = BLGV_man->unk158;
    BlgEnemy *en;
    BlgMember *mem;
    BlgCmd *cmd;
    BlgEffectMask *p;
    s32 count;
    u32 result;
    s32 target;
    s32 lim;
    s32 t;
    s32 j;
    u32 flags;

    if (kind == 14) {
        return 0;
    }
    result = 0;
    target = kind;
    if (kind >= 6) {
        target = kind - 6;
    }
    if (outTarget != NULL) {
        *outTarget = -1;
    }
    for (t = 0; t < 16; t++) {
        count = e->techs[t].count;
        cmd = e->techs[t].entry;
        for (j = 0; j < count; j++, cmd++) {
            if (waza == cmd->f.no) {
                break;
            }
        }
        if (j == count) {
            continue;
        }
        switch (t) {
        case 11:
            /* HP recovery */
            if (kind == 12) {
                for (j = 0; j < BLGV_man->unk3; j++) {
                    if (!(enemies[j].unk24 & 8) && enemies[j].nowHp != enemies[j].maxHp) {
                        lim = limit;
                        if (lim <= -1) {
                            lim = enemies[j].maxHp;
                        }
                        if (enemies[j].nowHp < lim) {
                            target = j;
                            result = 4;
                            break;
                        }
                    }
                }
            } else if (!(enemies[target].unk24 & 8) && enemies[target].nowHp != enemies[target].maxHp) {
                lim = limit;
                if (lim <= -1) {
                    lim = enemies[target].maxHp;
                }
                result = (enemies[target].nowHp < lim) * 4;
            }
            break;
        case 9:
            for (p = D_00593350; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 12) {
                        for (j = 0; j < BLGV_man->unk3; j++) {
                            if (!(enemies[j].unk24 & p->mask) && (enemies[j].charaJyotai & p->mask)) {
                                result = p->mask;
                                target = j;
                                break;
                            }
                        }
                    } else {
                        if (!(enemies[target].unk24 & p->mask) && (enemies[target].charaJyotai & p->mask)) {
                            result = p->mask;
                        }
                    }
                    break;
                }
            }
            break;
        case 10:
            for (p = D_00593388; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 12) {
                        for (j = 0; j < BLGV_man->unk3; j++) {
                            if (!(enemies[j].unk24 & p->mask) && (enemies[j].msJyotai & p->mask)) {
                                result = p->mask;
                                target = j;
                                break;
                            }
                        }
                    } else {
                        if (!(enemies[target].unk24 & p->mask) && (enemies[target].msJyotai & p->mask)) {
                            result = p->mask;
                        }
                    }
                    break;
                }
            }
            break;
        case 13:
            /* charge recovery */
            if (kind == 12) {
                for (j = 0; j < BLGV_man->unk3; j++) {
                    if (!(enemies[j].unk24 & 4)) {
                        lim = limit;
                        if (lim < 0) {
                            lim = enemies[j].maxCharge - 2;
                        }
                        if (enemies[j].nowCharge < lim && func_0052CCA8(e, &enemies[j], 13) == 1) {
                            target = j;
                            result = 4;
                            break;
                        }
                    }
                }
            } else {
                en = &enemies[target];
                if (!(en->unk24 & 4)) {
                    lim = limit;
                    if (lim < 0) {
                        lim = en->maxCharge - 2;
                    }
                    if (en->nowCharge < lim) {
                        result = (func_0052CCA8(e, en, 13) == 1) ? 4 : 0;
                    }
                }
            }
            break;
        case 6:
            for (p = D_005933D0; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 12) {
                        for (j = 0; j < BLGV_man->unk3; j++) {
                            flags = enemies[j].unk24 & p->mask;
                            if (flags != p->mask) {
                                flags = enemies[j].msJyotai & p->mask;
                                if (flags != p->mask) {
                                    result = p->mask;
                                    target = j;
                                    break;
                                }
                            }
                        }
                    } else {
                        flags = enemies[target].unk24 & p->mask;
                        if (flags != p->mask) {
                            flags = enemies[target].msJyotai & p->mask;
                            if (flags != p->mask) {
                                result = p->mask;
                            }
                        }
                    }
                    break;
                }
            }
            break;
        case 2:
            for (p = D_00593350; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 11) {
                        for (j = 0; j < BLGV_man->unk2; j++) {
                            flags = members[j].unk20 & p->mask;
                            if (flags != p->mask) {
                                flags = members[j].charaJyotai & p->mask;
                                if (flags != p->mask) {
                                    result = p->mask;
                                    target = j;
                                    break;
                                }
                            }
                        }
                    } else {
                        flags = members[target].unk20 & p->mask;
                        if (flags != p->mask) {
                            flags = members[target].charaJyotai & p->mask;
                            if (flags != p->mask) {
                                result = p->mask;
                            }
                        }
                    }
                    break;
                }
            }
            break;
        case 3:
        case 4:
            for (p = D_00593388; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 11) {
                        for (j = 0; j < BLGV_man->unk2; j++) {
                            flags = members[j].unk20 & p->mask;
                            if (flags != p->mask) {
                                flags = members[j].msJyotai & p->mask;
                                if (flags != p->mask) {
                                    result = p->mask;
                                    target = j;
                                    break;
                                }
                            }
                        }
                    } else {
                        flags = members[target].unk20 & p->mask;
                        if (flags != p->mask) {
                            flags = members[target].msJyotai & p->mask;
                            if (flags != p->mask) {
                                result = p->mask;
                            }
                        }
                    }
                    break;
                }
            }
            break;
        case 12:
            /* revive: pick the first enemy slot flagged in unk8A */
            if (!(e->charaJyotai & 0x4000) && e->unk45 == 0 && BLGV_man->unk8B == 0 && BLGV_man->unk8A != 0) {
                for (j = 0; j < 5; j++) {
                    if ((BLGV_man->unk8A >> j) & 1) {
                        result = 1;
                        target = j;
                        break;
                    }
                }
            }
            break;
        }
        break;
    }
    if (outTarget != NULL && result != 0) {
        *outTarget = target;
    }
    return result;
}
