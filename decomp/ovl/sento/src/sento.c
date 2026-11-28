#include "common.h"
#include "sento_decls.h"

/* from ovl/sento/work/port/TekiMikataHantei.c */
/* Classifies a unit number: 1 = party member (0-5), 2 = enemy (6-10), -1 = empty slot or out of range. */
s32 TekiMikataHantei(u8 id)
{
    u8 teki;

    if (id < 6) {
        return (NAIBU_DATA->mikata[id] != 0xFF) ? 1 : -1;
    }
    teki = id - 6;
    if (teki >= 5) {
        return -1;
    }
    return (NAIBU_DATA->teki[teki].id != 0xFFFF) ? 2 : -1;
}

/* from ovl/sento/work/port/Naibu_GetNowHp.c */
/* Returns the current HP of a party member or enemy (-1 if the unit does not exist). */
s32 Naibu_GetNowHp(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].hp;
    }
    if (side == 2) {
        return NAIBU_DATA->teki[id - 6].hp;
    }
    return -1;
}

/* from ovl/sento/work/port/Naibu_GetMaxHp.c */
/* Returns the maximum HP of a party member's MS or of an enemy (-1 if the unit does not exist). */
s32 Naibu_GetMaxHp(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return NAIBU_DATA->msHp[NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].msNo].maxHp;
    }
    if (side == 2) {
        id -= 6;
        return NAIBU_DATA->tekiHp[NAIBU_DATA->tekiKind[NAIBU_DATA->teki[id].id].hpNo].maxHp;
    }
    return -1;
}

/* from ovl/sento/work/port/Naibu_HpZogen.c */
/* Adds a (signed) amount to a unit's HP, clamped to 0..max; at 0 the unit gets status 6 (destroyed). Returns the new HP. */
s32 Naibu_HpZogen(u8 id, s32 amount)
{
    s32 maxHp = Naibu_GetMaxHp(id);
    s32 side = TekiMikataHantei(id);
    s32 hp;
    s32 idx;

    if (side == 1) {
        idx = NAIBU_DATA->mikata[id];

        hp = NAIBU_DATA->chara[idx].hp;
        hp += amount;
        if (hp > maxHp) {
            hp = maxHp;
        } else if (hp <= 0) {
            hp = 0;
            Naibu_SetMsJyotaiIjyo(id, 6);
        }
        NAIBU_DATA->chara[idx].hp = hp;
    } else if (side == 2) {
        idx = id - 6;

        hp = NAIBU_DATA->teki[idx].hp;
        hp += amount;
        if (hp > maxHp) {
            hp = maxHp;
        } else if (hp <= 0) {
            hp = 0;
            Naibu_SetMsJyotaiIjyo(id, 6);
        }
        NAIBU_DATA->teki[idx].hp = hp;
    } else {
        return -1;
    }
    return hp;
}

/* from ovl/sento/work/port/Naibu_GetNowTp.c */
/* Returns the current TP of a party member or enemy (-1 if the unit does not exist). */
s32 Naibu_GetNowTp(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].tp;
    }
    if (side == 2) {
        id -= 6;
        return NAIBU_DATA->teki[id].tp;
    }
    return -1;
}

/* from ovl/sento/work/port/Naibu_GetMaxTp.c */
/* Returns the maximum TP of a party member's MS or of an enemy (-1 if the unit does not exist). */
s32 Naibu_GetMaxTp(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return NAIBU_DATA->msTp[NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].msNo].maxTp;
    }
    if (side == 2) {
        id -= 6;
        return NAIBU_DATA->tekiTp[NAIBU_DATA->tekiKind[NAIBU_DATA->teki[id].id].tpNo].maxTp;
    }
    return -1;
}

/* from ovl/sento/work/port/Naibu_TpZogen.c */
/* Adds a (signed) amount to a unit's TP, clamped to 0..max. Returns the new TP. */
s32 Naibu_TpZogen(u8 id, s32 amount)
{
    s16 maxTp = Naibu_GetMaxTp(id);
    s32 side = TekiMikataHantei(id);
    s16 *tp;

    if (side == 1) {
        tp = &NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].tp;
    } else if (side == 2) {
        tp = &NAIBU_DATA->teki[id - 6].tp;
    } else {
        return -1;
    }
    *tp += amount;
    if (*tp > maxTp) {
        *tp = maxTp;
    } else if (*tp < 0) {
        *tp = 0;
    }
    return *tp;
}

/* from ovl/sento/work/port/Naibu_GetItemKosu.c */
/* Returns how many of an item the party owns. */
s32 Naibu_GetItemKosu(u16 item)
{
    return NAIBU_DATA->itemKosu[item];
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_ItemZogen);

/* from ovl/sento/work/port/Naibu_SetStockUnitParts.c */
/* Puts a part item on a stock unit: stockNo < 0 takes the first free stock unit and slot 9 re-initialises the given one from a body item (name up to "(", base stats, nothing attached); slots 0-3 (weapons) and 4-8 (parts) attach the item and add its stats. Returns the stock unit number, -1 when the given unit is empty. */
s32 Naibu_SetStockUnitParts(s32 stockNo, s32 slot, s32 itemNo)
{
    NaibuStockParts *parts = &NAIBU_STOCK->parts[NAIBU_STOCK->item[itemNo].infoNo];
    NaibuStockUnit *stock;
    s32 i;
    s32 j;
    u16 empty;

    if (stockNo < 0) {
        /* the original loads this 0xFFFF once in front of the loop, apart from the 0xFFFF of the test */
        for (i = 0, empty = 0xFFFF; i < 45; i++) {
            stock = &NAIBU_STOCK->stock[i];
            if (stock->itemNo == 0xFFFF) {
                strcpy((char *)stock->name, NAIBU_STOCK->item[itemNo].name);
                for (j = 0; stock->name[j] != 0; j++) {
                    if (stock->name[j] == '(') {
                        stock->name[j] = 0;
                        break;
                    }
                }
                stock->unk12 = 0;
                stock->unk13 = 0;
                stock->unk14 = 0;
                stock->unk15 = parts->unk4;
                stock->unk16 = parts->unk2;
                stock->unk18 = parts->unk6;
                stock->unk1A = parts->unk8;
                stock->unk1C = parts->unkA;
                stock->unk1E = parts->unkC;
                stock->itemNo = itemNo;
                stock->parts[0] = empty;
                stock->parts[1] = empty;
                stock->parts[2] = empty;
                stock->parts[3] = empty;
                stock->parts[4] = empty;
                stock->weapons[0] = empty;
                stock->weapons[1] = empty;
                stock->weapons[2] = empty;
                stock->weapons[3] = empty;
                stock->unk34[0] = 0;
                stock->unk34[1] = 0;
                stock->unk34[2] = 0;
                stock->unk34[3] = 0;
                stock->unk34[4] = 0;
                stock->unk34[5] = 0;
                stock->unk40 = parts->unk10;
                stock->unk44 = 0;
                return i;
            }
        }
        for (;;) {
        }
    }
    stock = &NAIBU_STOCK->stock[stockNo];
    if (stock->itemNo == 0xFFFF) {
        return -1;
    }
    switch (slot) {
    case 0:
    case 1:
    case 2:
    case 3:
        stock->weapons[slot] = itemNo;
        break;
    case 4:
        stock->parts[0] = itemNo;
        break;
    case 5:
        stock->parts[1] = itemNo;
        break;
    case 6:
        stock->parts[2] = itemNo;
        break;
    case 7:
        stock->parts[3] = itemNo;
        break;
    case 8:
        stock->parts[4] = itemNo;
        break;
    case 9:
        strcpy((char *)stock->name, NAIBU_STOCK->item[itemNo].name);
        for (j = 0; stock->name[j] != 0; j++) {
            if (stock->name[j] == '(') {
                stock->name[j] = 0;
                break;
            }
        }
        stock->unk12 = 0;
        stock->unk13 = 0;
        stock->unk14 = 0;
        stock->unk15 = parts->unk4;
        stock->unk16 = parts->unk2;
        stock->unk18 = parts->unk6;
        stock->unk1A = parts->unk8;
        stock->unk1C = parts->unkA;
        stock->unk1E = parts->unkC;
        stock->itemNo = itemNo;
        stock->parts[0] = 0xFFFF;
        stock->parts[1] = 0xFFFF;
        stock->parts[2] = 0xFFFF;
        stock->parts[3] = 0xFFFF;
        stock->parts[4] = 0xFFFF;
        stock->weapons[0] = 0xFFFF;
        stock->weapons[1] = 0xFFFF;
        stock->weapons[2] = 0xFFFF;
        stock->weapons[3] = 0xFFFF;
        stock->unk34[0] = 0;
        stock->unk34[1] = 0;
        stock->unk34[2] = 0;
        stock->unk34[3] = 0;
        stock->unk34[4] = 0;
        stock->unk34[5] = 0;
        stock->unk40 = parts->unk10;
        stock->unk44 = 0;
        return stockNo;
    }
    stock->unk15 += parts->unk4;
    stock->unk16 += parts->unk2;
    stock->unk18 += parts->unk6;
    stock->unk1A += parts->unk8;
    stock->unk1C += parts->unkA;
    stock->unk1E += parts->unkC;
    if (parts->unk10 != 0) {
        if (stock->unk40 == 0) {
            stock->unk40 = parts->unk10;
        }
    }
    return stockNo;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_ItemUse);

/* from ovl/sento/work/port/Naibu_TechUse.c */
/* Applies the effect of a recovery technique used from the menu by userNo on targetNo (HP recovery, MS and pilot status cures, for one unit or the whole party); returns 0, or -1 for a technique without a menu effect. */
s32 Naibu_TechUse(u8 userNo, u8 targetNo, u16 techNo)
{
    s32 i;
    s32 amount;
    u16 *flags;

    switch (techNo) {
    case 0x12:
        Naibu_HpZogen(targetNo, ComonNaibu_GetTechKaihukuryo(userNo, targetNo, techNo));
        return 0;
    case 0x13:
        Naibu_HpZogen(targetNo, ComonNaibu_GetTechKaihukuryo(userNo, targetNo, techNo));
        return 0;
    case 0x14:
        Naibu_HpZogen(targetNo, ComonNaibu_GetTechKaihukuryo(userNo, targetNo, techNo));
        return 0;
    case 0x15:
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB89[i] != 0xFF) {
                Naibu_HpZogen(i, ComonNaibu_GetTechKaihukuryo(userNo, i, techNo));
            }
        }
        return 0;
    case 0x34:
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB89[i] != 0xFF) {
                amount = Naibu_GetMaxHp(userNo);
                Naibu_HpZogen(i, amount);
            }
        }
        return 0;
    case 0x16:
        amount = ComonNaibu_GetTechKaihukuryo(userNo, targetNo, techNo);
        Naibu_SetMsJyotaiKaijyo(targetNo, 7);
        Naibu_HpZogen(targetNo, amount);
        return 0;
    case 0x17:
        amount = ComonNaibu_GetTechKaihukuryo(userNo, targetNo, techNo);
        Naibu_SetMsJyotaiKaijyo(targetNo, 6);
        Naibu_HpZogen(targetNo, amount);
        return 0;
    case 0x18:
        Naibu_SetMsJyotaiKaijyo(targetNo, 0);
        return 0;
    case 0x1E:
        Naibu_SetMsJyotaiKaijyo(targetNo, 0);
        Naibu_SetMsJyotaiKaijyo(targetNo, 2);
        Naibu_SetMsJyotaiKaijyo(targetNo, 4);
        return 0;
    case 0x1F:
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB89[i] != 0xFF) {
                Naibu_SetMsJyotaiKaijyo(i, 0);
                Naibu_SetMsJyotaiKaijyo(i, 2);
                Naibu_SetMsJyotaiKaijyo(i, 4);
            }
        }
        return 0;
    case 0x36:
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[targetNo]].unk6;
        if (*flags & 0x10) {
            *flags &= ~0x10;
        } else if (*flags & 0x20) {
            *flags = (*flags & ~0x20) | 0x10;
        }
        return 0;
    case 0x37:
        Naibu_SetCharJyotaiKaijyo(targetNo, 0);
        Naibu_SetCharJyotaiKaijyo(targetNo, 1);
        Naibu_SetCharJyotaiKaijyo(targetNo, 2);
        Naibu_SetCharJyotaiKaijyo(targetNo, 5);
        Naibu_SetCharJyotaiKaijyo(targetNo, 4);
        return 0;
    case 0x38:
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB89[i] != 0xFF) {
                Naibu_SetCharJyotaiKaijyo(i, 0);
                Naibu_SetCharJyotaiKaijyo(i, 1);
                Naibu_SetCharJyotaiKaijyo(i, 2);
                Naibu_SetCharJyotaiKaijyo(i, 5);
                Naibu_SetCharJyotaiKaijyo(i, 4);
            }
        }
        return 0;
    default:
        return -1;
    }
}

/* from ovl/sento/work/port/Naibu_GetMsJyotaiIjyo.c */
/* Lists the status ailments (bits 0-18 of the MS status word) of a party member or enemy into dst (up to 6, -1 terminated) and returns their count; with dst NULL it only counts. Returns -1 for an invalid unit. */
s32 Naibu_GetMsJyotaiIjyo(u8 no, s8 *dst)
{
    s32 side;
    s32 flags;
    s32 count;
    s32 bit;
    s32 i;

    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk8;
    } else if (side == 2) {
        flags = GLB_DATA->unk12F60[no - 6].unkC;
    } else {
        return -1;
    }
    count = 0;
    bit = 1;
    if (dst == NULL) {
        if (flags & 1) {
            count = 1;
        }
        i = 0;
        while (1) {
            i++;
            bit <<= 1;
            if (i >= 0x13) {
                break;
            }
            if (flags & bit) {
                count++;
                if (count >= 6) {
                    break;
                }
            }
        }
    } else {
        i = 0;
        if (flags & 1) {
            dst[0] = 0;
            count = 1;
        }
        while (1) {
            i++;
            bit <<= 1;
            if (i >= 0x13) {
                break;
            }
            if (flags & bit) {
                dst[count] = i;
                count++;
                if (count >= 6) {
                    break;
                }
            }
        }
        if (count < 6) {
            dst[count] = -1;
        }
    }
    return count;
}

/* from ovl/sento/work/port/Naibu_MsJyotaiChk.c */
/* Returns 1 if the unit's MS has the given status ailment (0x16 = any ailment), 0 if not, -1 for an invalid unit. */
s32 Naibu_MsJyotaiChk(u8 no, s8 jyotai)
{
    s8 list[6];
    s32 count;
    s32 i;

    count = Naibu_GetMsJyotaiIjyo(no, list);
    if (count == -1) {
        return -1;
    }
    if (jyotai == 0x16) {
        return count > 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/port/Naibu_GetCharJyotaiIjyo.c */
/* Lists the status ailments (bits 0-8 of the pilot status word) of a party member or enemy into dst (up to 4, -1 terminated) and returns their count, or -1 for an invalid unit. */
s32 Naibu_GetCharJyotaiIjyo(u8 no, s8 *dst)
{
    s32 side;
    u16 flags;
    s32 count;
    s32 bit;
    s32 i;

    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6;
    } else if (side == 2) {
        flags = GLB_DATA->unk12F60[no - 6].unkA;
    } else {
        return -1;
    }
    count = 0;
    bit = 1;
    i = 0;
    if (flags & 1) {
        dst[0] = 0;
        count = 1;
    }
    while (1) {
        i++;
        bit <<= 1;
        if (i >= 9) {
            break;
        }
        if (flags & bit) {
            dst[count] = i;
            count++;
            if (count >= 4) {
                break;
            }
        }
    }
    if (count < 4) {
        dst[count] = -1;
    }
    return count;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_CharJyotaiChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetMsJyotaiIjyo);

/* from ovl/sento/work/port/Naibu_SetMsJyotaiFukusu.c */
/* Gives the unit's MS every status ailment of a -1 terminated list (at most 6). */
void Naibu_SetMsJyotaiFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiIjyo(no, list[i]);
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetCharJyotaiIjyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetCharJyotaiFukusu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetMsJyotaiKaijyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetMsKaijyoFukusu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetCharJyotaiKaijyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_SetCharKaijyoFukusu);

/* from ovl/sento/work/port/Naibu_GetMsKakuto.c */
/* Returns the melee attack value of the MS of a party member or of an enemy MS (-1 for an invalid unit). */
s32 Naibu_GetMsKakuto(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 kakuto;

    if (side == 1) {
        kakuto = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[1];
    } else if (side == 2) {
        kakuto = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[0];
    } else {
        return -1;
    }
    return kakuto;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_GetMsShageki);

/* from ovl/sento/work/port/Naibu_GetMsSoko.c */
/* Returns the armour value of the MS of a party member or of an enemy MS, adjusted by the first armour up/down status found (-1 for an invalid unit). */
s32 Naibu_GetMsSoko(u8 id)
{
    s8 list[16];
    s32 side;
    s32 soko;
    s32 count;
    s32 change;
    s32 minus;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        soko = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[3];
    } else if (side == 2) {
        soko = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[2];
    } else {
        return -1;
    }
    minus = 0;
    if (soko < 0) {
        minus = 1;
    }
    count = Naibu_GetMsJyotaiIjyo(id, list);
    for (i = 0; i < count; i++) {
        if (list[i] == 11) {
            change = soko * 40 / 100;
            if (minus) {
                soko -= change;
            } else {
                soko += change;
            }
            break;
        }
        if (list[i] == 12) {
            change = soko * 40 / 100;
            if (minus) {
                soko += change;
            } else {
                soko -= change;
            }
            break;
        }
        if (list[i] == 13) {
            change = soko / 5;
            if (minus) {
                soko -= change;
            } else {
                soko += change;
            }
            break;
        }
        if (list[i] == 14) {
            change = soko / 5;
            if (minus) {
                soko += change;
            } else {
                soko -= change;
            }
            break;
        }
    }
    return soko;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_GetMsSpeed);

/* from ovl/sento/work/port/Naibu_GetCharKakuto.c */
/* Returns the melee skill of a party member or enemy pilot, reduced by the first weakening status found (-1 for an invalid unit). */
s32 Naibu_GetCharKakuto(u8 id)
{
    s8 list[16];
    s8 side;
    s16 kakuto;
    s32 count;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        kakuto = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk14[1];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else if (side == 2) {
        kakuto = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk4].unk10[1];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else {
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            kakuto -= kakuto / 2;
            break;
        }
        if (list[i] == 4) {
            kakuto -= kakuto * 30 / 100;
            break;
        }
    }
    return kakuto;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Naibu_GetCharShageki);

/* from ovl/sento/work/port/Naibu_GetCharHanno.c */
/* Returns the reaction value of a party member or enemy pilot: reduced by the first weakening status found, plus a bonus from the special abilities of the MS (-1 for an invalid unit). */
s32 Naibu_GetCharHanno(u8 id)
{
    s8 list[16];
    s8 side;
    s16 base;
    s16 hanno;
    s32 count;
    s32 tokushu;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        base = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk14[3];
        count = Naibu_GetCharJyotaiIjyo(id, list);
        tokushu = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk74;
    } else if (side == 2) {
        base = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk4].unk10[3];
        count = Naibu_GetCharJyotaiIjyo(id, list);
        tokushu = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk5C;
    } else {
        return -1;
    }
    hanno = base;
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            hanno = base - base / 2;
            break;
        }
        if (list[i] == 4) {
            hanno = base - base * 30 / 100;
            break;
        }
    }
    if (tokushu & 0x2000) {
        hanno += base / 5;
    } else if (tokushu & 0x1000) {
        hanno += base / 10;
    }
    return hanno;
}

/* from ovl/sento/work/port/Naibu_GetCharChiryoku.c */
/* Returns the intelligence of a party member or enemy pilot, reduced by the first weakening status found (-1 for an invalid unit). */
s32 Naibu_GetCharChiryoku(u8 id)
{
    s8 list[16];
    s8 side;
    s16 base;
    s16 chiryoku;
    s32 count;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        base = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk14[4];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else if (side == 2) {
        base = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk4].unk10[4];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else {
        return -1;
    }
    chiryoku = base;
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            chiryoku = base - base / 2;
            break;
        }
        if (list[i] == 4) {
            chiryoku = base - base * 30 / 100;
            break;
        }
    }
    return chiryoku;
}

/* from ovl/sento/work/port/Naibu_GetCharSeishin.c */
/* Returns a unit's effective spirit stat: the base value, lowered by status ailments 5 (-50%) or 4 (-30%) and raised by the MS ability bits 0x800 (+1/5) or 0x400 (+1/10); -1 for an invalid unit. */
s16 Naibu_GetCharSeishin(u8 no)
{
    s8 list[16];
    s8 side;
    s16 base;
    s16 seishin;
    s32 count;
    s32 flags;
    s32 i;

    side = TekiMikataHantei(no);
    if (side == 1) {
        base = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk14[5];
        count = Naibu_GetCharJyotaiIjyo(no, list);
        flags = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk74;
    } else if (side == 2) {
        base = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk4].unk10[5];
        count = Naibu_GetCharJyotaiIjyo(no, list);
        flags = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2].unk5C;
    } else {
        return -1;
    }
    seishin = base;
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            seishin = base - base / 2;
            break;
        }
        if (list[i] == 4) {
            seishin = base - base * 30 / 100;
            break;
        }
    }
    if (flags & 0x800) {
        seishin += base / 5;
    } else if (flags & 0x400) {
        seishin += base / 10;
    }
    return seishin;
}

/* from ovl/sento/work/port/ComonNaibu_GetSobiPos.c */
/* Returns the part type equipped in slot pos of a party member's or enemy's MS, or -1 if the slot is empty or the unit is invalid. */
s32 ComonNaibu_GetSobiPos(u8 no, u8 pos)
{
    s32 side;
    u16 type;

    side = TekiMikataHantei(no);
    if (side == 1) {
        type = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk22[pos].type;
    } else if (side == 2) {
        type = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2].unk22[pos].type;
    } else {
        return -1;
    }
    if (type == 0xFFFF) {
        return -1;
    }
    return type;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", ComonNaibu_SetKakutokuExp);

/* from ovl/sento/work/port/ComonNaibu_PutOnNaizoParts.c */
/* Rebuilds the built-in weapon list (6 type/part slots) of MS no after an equipment change: re-evaluates or removes the entry in slot pos (if pos >= 0), then makes sure the fist weapon (type 0) and the weapons built into parts 3, 4 and 0 (types 3, 4, 5) each have a slot. */
void ComonNaibu_PutOnNaizoParts(s16 no, s32 pos)
{
    GlbRecBFA8 *info[3];
    u16 part[3];
    s8 slot[3];
    s32 have[2];
    GlbRec1DA8 *ms;
    s32 state;
    s32 i;
    s32 kind;
    s32 ret; /* result of the last check: fist weapon number, or weapon class */
    s32 empty;
    u16 type;

    ms = &GLB_DATA->unk1DA8[no];
    part[0] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[0]].unk20].unkE;
    if (part[0] != 0xFFFF) {
        info[0] = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[0]].unk20];
    }
    if (ms->unk52[3] != 0xFFFF) {
        part[1] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[3]].unk20].unkE;
    } else {
        part[1] = 0xFFFF;
    }
    if (part[1] != 0xFFFF) {
        info[1] = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];
    }
    if (ms->unk52[4] != 0xFFFF) {
        part[2] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[ms->unk52[4]].unk20].unkE;
    } else {
        part[2] = 0xFFFF;
    }
    if (part[2] != 0xFFFF) {
        info[2] = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[2]].unk20];
    }
    have[0] = 0;
    state = 0;
    have[1] = 0;
    for (i = 0; i < 3; i++) {
        slot[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part == 0xFFFF) {
            break;
        }
        if (ms->unk22[i].type == 0) {
            state = ComonNaibu_NaizoKakutoChk(ms->unk22[i].part) ? 1 : 2;
        } else if (ms->unk22[i].type == 3 || ms->unk22[i].type == 4) {
            kind = (ms->unk22[i].type == 3) ? 1 : 2;
            if (func_0051BC98(ms->unk22[i].part)) {
                if (ms->unk22[i].part == part[kind]) {
                    slot[kind] = i;
                    have[kind - 1] = 1;
                }
            } else {
                have[kind - 1] = 1;
            }
        } else if (ms->unk22[i].type == 5) {
            func_0051BCD8(&ms, i);
            i--;
        }
    }
    if (pos >= 0) {
        type = ms->unk22[pos].type;
        if (type == 0) {
            ret = ComonNaibu_NackleSobiChk(ms);
            if (part[1] != 0xFFFF && slot[1] < 0) {
                if (func_0051BC30(info[1]->unkF) == 0) {
                    state = 2;
                    ms->unk22[pos].part = part[1];
                    slot[1] = pos;
                } else {
                    ret = ComonNaibu_NackleSobiChk(ms);
                    if (ret >= 0) {
                        ms->unk22[pos].type = 0;
                        ms->unk22[pos].part = ret;
                    } else {
                        ms->unk22[pos].type = 0;
                        ms->unk22[pos].part = 0x261;
                    }
                    state = 2;
                }
            } else if (ret >= 0) {
                state = 2;
                ms->unk22[pos].type = 0;
                ms->unk22[pos].part = ret;
            } else {
                state = 2;
                ms->unk22[pos].type = 0;
                ms->unk22[pos].part = 0x261;
            }
        } else if (type == 3) {
            if (part[1] != 0xFFFF && slot[1] < 0) {
                if (func_0051BC30(info[1]->unkF) == 1) {
                    ms->unk22[pos].part = part[1];
                    slot[1] = pos;
                } else {
                    func_0051BCD8(&ms, pos);
                    have[0] = 0;
                }
            } else {
                func_0051BCD8(&ms, pos);
                have[0] = 0;
            }
        } else if (type == 4) {
            if (part[2] != 0xFFFF && slot[2] < 0) {
                if (func_0051BC30(info[2]->unkF) == 1) {
                    ms->unk22[pos].part = part[2];
                    slot[2] = pos;
                } else {
                    func_0051BCD8(&ms, pos);
                    have[1] = 0;
                }
            } else {
                func_0051BCD8(&ms, pos);
                have[1] = 0;
            }
        } else {
            func_0051BCD8(&ms, pos);
        }
    }
    if (state == 0) {
        ret = ComonNaibu_NackleSobiChk(ms);
        empty = func_0051BBF8(ms);
        if (ret >= 0) {
            ms->unk22[empty].type = 0;
            ms->unk22[empty].part = ret;
        } else {
            ms->unk22[empty].type = 0;
            ms->unk22[empty].part = 0x261;
        }
        state = 1;
    } else if (state == 1) {
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].type == 0) {
                ret = ComonNaibu_NackleSobiChk(ms);
                if (ret >= 0) {
                    if (ComonNaibu_NaizoKakutoChk(ms->unk22[i].part)) {
                        ms->unk22[i].type = 0;
                        ms->unk22[i].part = ret;
                    } else {
                        ms->unk22[i].type = 0;
                        ms->unk22[i].part = 0x261;
                    }
                } else {
                    ms->unk22[i].type = 0;
                    ms->unk22[i].part = 0x261;
                }
                break;
            }
        }
    }
    if (part[1] != 0xFFFF && slot[1] < 0) {
        ret = func_0051BC30(info[1]->unkF);
        if (ret == 0) {
            if (state == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    state = 1;
                    ms->unk22[empty].type = 0;
                    ms->unk22[empty].part = part[1];
                }
            } else if (state == 1) {
                for (i = 0; i < 6; i++) {
                    if (ms->unk22[i].type != 0xFFFF) {
                        if (func_0051BC30(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF) == 0) {
                            ms->unk22[i].part = part[1];
                        }
                    }
                }
            }
        } else if (ret == 1) {
            if (have[0] == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 3;
                    ms->unk22[empty].part = part[1];
                }
            }
        }
    }
    if (part[2] != 0xFFFF && slot[2] < 0) {
        ret = func_0051BC30(info[2]->unkF);
        if (ret == 0) {
            if (state == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 0;
                    ms->unk22[empty].part = part[2];
                }
            }
        } else if (ret == 1) {
            if (have[1] == 0) {
                empty = func_0051BBF8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 4;
                    ms->unk22[empty].part = part[2];
                }
            }
        }
    }
    if (part[0] != 0xFFFF) {
        empty = func_0051BBF8(ms);
        if (empty >= 0) {
            ms->unk22[empty].type = 5;
            ms->unk22[empty].part = part[0];
        }
    }
}

/* from ovl/sento/work/port/ComonNaibu_GetMsTokushu.c */
/* Collects the special-ability bits of the ten optional parts mounted on a party member's MS into *flags and clears the party status bits those abilities protect against. */
void ComonNaibu_GetMsTokushu(u8 no, s32 *flags)
{
    s32 parts[10];
    s32 i;
    u8 idx;

    if (TekiMikataHantei(no) == 1) {
        idx = GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0;

        parts[0] = GLB_DATA->unk1DA8[idx].unk52[0];
        parts[1] = GLB_DATA->unk1DA8[idx].unk52[1];
        parts[2] = GLB_DATA->unk1DA8[idx].unk52[2];
        parts[3] = GLB_DATA->unk1DA8[idx].unk52[3];
        parts[4] = GLB_DATA->unk1DA8[idx].unk52[4];
        parts[5] = GLB_DATA->unk1DA8[idx].unk52[5];
        parts[6] = GLB_DATA->unk1DA8[idx].unk52[6];
        parts[7] = GLB_DATA->unk1DA8[idx].unk52[7];
        parts[8] = GLB_DATA->unk1DA8[idx].unk52[8];
        parts[9] = GLB_DATA->unk1DA8[idx].unk52[9];
        *flags = 0;
        for (i = 0; i < 10; i++) {
            if (parts[i] != 0xFFFF) {
                *flags |= GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk10;
            }
        }
        idx = GLB_DATA->unkB89[no];
        if (*flags & 2) {
            GLB_DATA->unkB90[idx].unk8 &= 0xFFFFFFFE;
        }
        if (*flags & 0x200) {
            GLB_DATA->unkB90[idx].unk6 &= 0xFFCF;
        }
    }
}

/* from ovl/sento/work/port/ComonNaibu_AddPartyMember.c */
/* Adds a character to the party: takes the first free member slot and formation position, copies the starting TP/HP, puts the MS's weapons and parts into the item stock, marks the character as met and sets the four status flags given (0 = clear, 1 = set); -1 if the party is full. */
s32 ComonNaibu_AddPartyMember(s16 charNo, s8 flag0, s8 flag1, s8 flag2, s8 flag3)
{
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[charNo];
    GlbRec1880 *chara = &GLB_DATA->unk1880[charNo];
    s32 found = 0;
    s32 i;
    s32 slot;
    u16 *option;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 == 0xFF) {
            slot = i;
            found = 1;
            GLB_DATA->unk22C7F[i][0] = 0;
            GLB_DATA->unk22C7F[i][1] = 0;
            break;
        }
    }
    if (found) {
        found = 0;
        for (i = 0; i < 6; i++) {
            if (GLB_DATA->unkB89[i] == 0xFF) {
                GLB_DATA->unkB89[i] = slot;
                found = 1;
                break;
            }
        }
    }
    if (!found) {
        return -1;
    }
    GLB_DATA->unkB90[slot].unk0 = charNo;
    GLB_DATA->unkB90[slot].unk2 = chara->unk14[0];
    GLB_DATA->unkB90[slot].unk1 = ms->unk15;
    GLB_DATA->unkB90[slot].unk4 = ms->unk16[0];
    GLB_DATA->unkB90[slot].unk6 = 0;
    GLB_DATA->unkB90[slot].unk8 = 0;
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part != 0xFFFF) {
            if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                if (ComonNaibu_NaizoKakutoChk(ms->unk22[i].part) == 0) {
                    Naibu_ItemZogen(ms->unk22[i].part, 1);
                }
            }
        }
    }
    Naibu_ItemZogen(ms->unk52[0], 1);
    if (ms->unk52[3] != 0xFFFF) {
        Naibu_ItemZogen(ms->unk52[3], 1);
    }
    if (ms->unk52[4] != 0xFFFF) {
        Naibu_ItemZogen(ms->unk52[4], 1);
    }
    if (ms->unk52[5] != 0xFFFF) {
        Naibu_ItemZogen(ms->unk52[5], 1);
    }
    if (ms->unk52[1] != 0xFFFF) {
        Naibu_ItemZogen(ms->unk52[1], 1);
    }
    if (ms->unk52[2] != 0xFFFF) {
        Naibu_ItemZogen(ms->unk52[2], 1);
    }
    option = &ms->unk52[6];
    for (i = 0; i < 4; i++) {
        if (option[i] != 0xFFFF) {
            Naibu_ItemZogen(option[i], 1);
        }
    }
    GLB_DATA->unk22D24 |= 1 << charNo;
    if (flag0 == 0) {
        chara->unk76 &= ~1;
    } else if (flag0 == 1) {
        chara->unk76 |= 1;
    }
    if (flag1 == 0) {
        chara->unk76 &= ~2;
    } else if (flag1 == 1) {
        chara->unk76 |= 2;
    }
    if (flag2 == 0) {
        chara->unk76 &= ~4;
    } else if (flag2 == 1) {
        chara->unk76 |= 4;
    }
    if (flag3 == 0) {
        chara->unk76 &= ~8;
    } else if (flag3 == 1) {
        chara->unk76 |= 8;
    }
    return 0;
}

/* from ovl/sento/work/port/ComonNaibu_DelPartyMember.c */
/* Removes a character from the party: clears the slot's battle work, returns the MS and equipment (unless keepMs/keepSobi), updates the character's joined flag, closes up the formation and frees the slot; -1 if not in the party. */
s32 ComonNaibu_DelPartyMember(s16 charNo, s8 joinFlag, s8 keepMs, s8 keepSobi)
{
    s32 found = 0;
    s32 i;
    s32 slot;
    u8 member;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 == charNo) {
            slot = i;
            GLB_DATA->unk22C7F[slot][0] = 0;
            GLB_DATA->unk22C7F[slot][1] = 0;
            GLB_DATA->unk22C8C[slot][0] = 0;
            GLB_DATA->unk22C8C[slot][1] = 0;
            GLB_DATA->unk22CA4[slot][0] = 0;
            GLB_DATA->unk22CA4[slot][1] = 0;
            GLB_DATA->unk22CBC[slot][0] = 0;
            GLB_DATA->unk22CBC[slot][1] = 0;
            GLB_DATA->unk22CD4[slot][0] = 0;
            GLB_DATA->unk22CD4[slot][1] = 0;
            found = 1;
            break;
        }
    }
    if (!found) {
        return -1;
    }
    if (keepMs == 0) {
        /* the callee takes only the MS number; the original call also passes the slot */
        ((void (*)(s16, s8))ComonNaibu_DelPartyMemberMs)(charNo, slot);
    } else {
        func_0051C0B8(charNo);
    }
    if (keepSobi == 0) {
        ((void (*)(s16, s8))ComonNaibu_DelPartyMemberSobi)(charNo, slot);
    }
    member = GLB_DATA->unkB90[slot].unk0;
    if (joinFlag == 0) {
        GLB_DATA->unk1880[member].unk76 &= ~1;
    } else if (joinFlag == 1) {
        GLB_DATA->unk1880[member].unk76 |= 1;
    }
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] == slot) {
            break;
        }
    }
    for (; i < 5; i++) {
        GLB_DATA->unkB89[i] = GLB_DATA->unkB89[i + 1];
    }
    GLB_DATA->unkB89[i] = 0xFF;
    GLB_DATA->unkB90[slot].unk0 = 0xFF;
    GLB_DATA->unkB90[slot].unk2 = 0;
    GLB_DATA->unkB90[slot].unk1 = 0;
    GLB_DATA->unkB90[slot].unk4 = 0;
    GLB_DATA->unkB90[slot].unk6 = 0;
    GLB_DATA->unkB90[slot].unk8 = 0;
    return 0;
}

/* from ovl/sento/work/port/ComonNaibu_GetMsParam.c */
/* Fills out[0..6] with the display parameters of an MS (kind 0: a character's own MS, with the current HP of a party member; kind 1: a stock MS). */
void ComonNaibu_GetMsParam(u16 msNo, s32 *out, s8 kind)
{
    s32 param[7];
    s32 i;
    s32 idx;

    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];

        idx = GetPartyMemberIdx(msNo);
        if (idx == -1) {
            param[0] = (s16)ms->unk16[0];
        } else {
            param[0] = (s16)GLB_DATA->unkB90[idx].unk4;
        }
        param[1] = (s16)ms->unk16[0];
        param[2] = (s8)ms->unk15;
        param[3] = (s16)ms->unk16[1];
        param[4] = (s16)ms->unk16[2];
        param[5] = (s16)ms->unk16[3];
        param[6] = (s16)ms->unk16[4];
    } else if (kind == 1) {
        GlbRecBD8 *ms = &GLB_DATA->unkBD8[msNo];

        param[0] = (s16)ms->unk16[0];
        param[1] = (s16)ms->unk16[0];
        param[2] = (s8)ms->unk15;
        param[3] = (s16)ms->unk16[1];
        param[4] = (s16)ms->unk16[2];
        param[5] = (s16)ms->unk16[3];
        param[6] = (s16)ms->unk16[4];
    }
    out[0] = ComonNaibu_MakeParam(param[0], 1);
    out[1] = ComonNaibu_MakeParam(param[1], 1);
    for (i = 0; i < 5; i++) {
        out[i + 2] = ComonNaibu_MakeParam(param[i + 2], 0);
    }
}

/* from ovl/sento/work/port/ComonNaibu_GetCharaParam.c */
/* Fills out[0..4] with the five pilot parameters of a character, clamped for display. */
void ComonNaibu_GetCharaParam(u16 charNo, s32 *out)
{
    out[0] = ComonNaibu_MakeParam(func_0051C3C8(charNo), 0);
    out[1] = ComonNaibu_MakeParam(func_0051C478(charNo), 0);
    out[2] = ComonNaibu_MakeParam(func_0051C2D0(charNo), 0);
    out[3] = ComonNaibu_MakeParam(func_0051C620(charNo), 0);
    out[4] = ComonNaibu_MakeParam(func_0051C528(charNo), 0);
}

/* from ovl/sento/work/port/ComonNaibu_MakeParam.c */
/* Clamps a parameter value to 0..999 (or 0..9999 when big is set) for display. */
s32 ComonNaibu_MakeParam(s16 value, s8 big)
{
    s32 max = 999;

    if (big) {
        max = 9999;
    }
    if (value < 0) {
        return 0;
    }
    if (value > max) {
        return max;
    }
    return value;
}

/* from ovl/sento/work/port/ComonNaibu_GetTairetsuNo.c */
/* Returns the formation position (0-5) of a character in the party, or 0xFF if the character is not in it. */
s32 ComonNaibu_GetTairetsuNo(u16 charNo)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == charNo) {
            return i;
        }
    }
    return 0xFF;
}

/* from ovl/sento/work/port/ComonNaibu_GetTechKaihukuryo.c */
/* Returns how much HP a recovery technique used by userNo restores on targetNo (random base by technique class plus the user's intelligence, never more than the missing HP); -1 for a non-recovery technique. */
s32 ComonNaibu_GetTechKaihukuryo(u8 userNo, u8 targetNo, u16 techNo)
{
    s32 chiryoku;
    s32 nowHp;
    s32 maxHp;
    s32 min;
    s32 max;
    s32 amount;
    s32 kind;
    s32 result;
    s32 rest;

    chiryoku = Naibu_GetCharChiryoku(userNo);
    nowHp = Naibu_GetNowHp(targetNo);
    maxHp = Naibu_GetMaxHp(targetNo);
    kind = GLB_DATA->unk116D8[techNo].unk21;
    switch (kind) {
    case 11:
        break;
    case 12:
        min = 180;
        max = 200;
        break;
    case 13:
        min = 220;
        max = 250;
        break;
    case 14:
        min = 35;
        max = 45;
        chiryoku /= 2;
        break;
    default:
        return -1;
    }
    if (kind == 11) {
        result = maxHp - nowHp;
    } else {
        amount = min + (((RND_Godo0() >> 8) * (max - min + 1)) >> 24) + chiryoku;
        if (techNo == 0x13 || techNo == 0x15) {
            amount = amount * 1.5;
        }
        rest = maxHp - nowHp;
        if (rest >= amount) {
            result = amount;
        } else {
            result = rest;
        }
    }
    return result;
}

/* from ovl/sento/work/port/ComonNaibu_NaizoKakutoChk.c */
/* Returns 1 if the item is a built-in melee weapon (item numbers 0x260-0x26A and 0x343-0x353). */
s32 ComonNaibu_NaizoKakutoChk(u16 itemNo)
{
    s32 no = itemNo;

    while (no >= 0x260) {
        if (no >= 0x26B) {
            if (no >= 0x354) {
                break;
            }
            if (no < 0x343) {
                break;
            }
        }
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/port/ComonNaibu_DelPartyMemberSobi.c */
/* Takes the weapons mounted on a leaving member's MS out of the item stock (built-in ones are not stock items). */
void ComonNaibu_DelPartyMemberSobi(s16 msNo)
{
    s32 i;
    u16 *item = &GLB_DATA->unk1DA8[msNo].unk22[0].part;

    for (i = 0; i < 6; i++, item += 2) {
        if (*item != 0xFFFF) {
            if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[*item].unk20].unkE != 5) {
                if (ComonNaibu_NaizoKakutoChk(*item) == 0) {
                    Naibu_ItemZogen(*item, -1);
                }
            }
        }
    }
}

/* from ovl/sento/work/port/ComonNaibu_DelPartyMemberMs.c */
/* Takes the parts of a leaving member's MS (body parts and the four option parts) out of the item stock. */
void ComonNaibu_DelPartyMemberMs(s16 msNo)
{
    GlbRec1DA8 *unit = &GLB_DATA->unk1DA8[msNo];
    s32 i;

    Naibu_ItemZogen(unit->unk52[0], -1);
    if (unit->unk52[3] != 0xFFFF) {
        Naibu_ItemZogen(unit->unk52[3], -1);
    }
    if (unit->unk52[4] != 0xFFFF) {
        Naibu_ItemZogen(unit->unk52[4], -1);
    }
    if (unit->unk52[5] != 0xFFFF) {
        Naibu_ItemZogen(unit->unk52[5], -1);
    }
    if (unit->unk52[1] != 0xFFFF) {
        Naibu_ItemZogen(unit->unk52[1], -1);
    }
    if (unit->unk52[2] != 0xFFFF) {
        Naibu_ItemZogen(unit->unk52[2], -1);
    }
    {
    u16 *p = &unit->unk52[6];
    for (i = 0; i < 4; i++, p++) {
        if (*p != 0xFFFF) {
            Naibu_ItemZogen(*p, -1);
        }
    }
    }
}

/* from ovl/sento/work/port/ComonNaibu_CulcKaizoParam.c */
/* Returns how much a parameter with the given base value grows at tuning step level+1 (kind 0: 10% of base + 10 per level, 1: 5% + 3, 2: 8% + 2), at least 1. */
s32 ComonNaibu_CulcKaizoParam(s32 base, s32 level, s32 kind)
{
    f32 rate;
    s32 add;
    f32 unit;
    f32 diff;
    s32 prev;

    if (kind == 0) {
        rate = 10.0f;
        add = 10;
    } else if (kind == 1) {
        rate = 5.0f;
        add = 3;
    } else if (kind == 2) {
        rate = 8.0f;
        add = 2;
    }
    unit = base * rate / 100.0f;
    prev = unit * level + add * level;
    level++;
    diff = (unit * level + add * level) - prev;
    if (diff >= 1.0) {
        return diff;
    }
    return 1;
}

/* from ovl/sento/work/port/ComonNaibu_CulcHpUp.c */
/* Returns hp raised by rate/10000 of its share of maxHp (hp * 10000 / maxHp). */
s32 ComonNaibu_CulcHpUp(s32 hp, s32 maxHp, s16 rate)
{
    return hp + rate * (hp * 10000 / maxHp) / 10000;
}

/* from ovl/sento/work/port/ComonNaibu_NackleSobiChk.c */
/* Decides which knuckle a unit gets: 0x26A with the special weapon 0x1BD, -1 if a melee weapon or a weapon arm is mounted, else the knuckle of its arm part. */
s32 ComonNaibu_NackleSobiChk(GlbRec1DA8 *unit)
{
    s32 found = 0;
    s32 i;
    u16 arm;

    for (i = 0; i < 6; i++) {
        if (unit->unk22[i].type == 3) {
            if (unit->unk22[i].part == 0x1BD) {
                return 0x26A;
            }
            if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[unit->unk22[i].part].unk20].unk10 & 1) {
                found = 1;
                break;
            }
        }
    }
    arm = unit->unk52[3];
    if (arm != 0xFFFF) {
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[arm].unk20].unk10 & 0x40000000) {
            found = 1;
        }
    }
    if (!found) {
        return ComonNaibu_GetNackle(arm);
    }
    return -1;
}

/* from ovl/sento/work/port/ComonNaibu_GetNackle.c */
/* Returns the built-in knuckle (bare-fist weapon) item that belongs to the given arm part. */
s32 ComonNaibu_GetNackle(u16 armNo)
{
    switch (armNo) {
    case 0x75:
    case 0xA6:
        return 0x262;
    case 0x7A:
    case 0xA9:
        return 0x263;
    case 0x78:
        return 0x264;
    case 0x7B:
    case 0xAA:
        return 0x265;
    case 0x7E:
    case 0xAD:
        return 0x266;
    case 0x6C:
    case 0x9D:
        return 0x267;
    case 0x6D:
    case 0x9E:
        return 0x268;
    case 0x73:
    case 0xA4:
        return 0x269;
    case 0x57:
        return 0x260;
    case 0x88:
        return 0x261;
    default:
        return 0x261;
    }
}

/* from ovl/sento/work/port/GetPartyMemberIdx.c */
/* Returns the party slot (0-5) whose member is the given character, or -1. */
s32 GetPartyMemberIdx(u16 charNo)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 == charNo) {
            return i;
        }
    }
    return -1;
}

/* from ovl/sento/work/port/ComonNaibu_SetStockUnitParam.c */
/* Recomputes the five parameters of a stocked MS: the sums over its mounted parts plus the tuning bonuses on the body's base values (sumN/baseN belong to stock->unk16[N]; parameter 3 has no tuning). */
void ComonNaibu_SetStockUnitParam(s32 no)
{
    GlbRecBD8 *stock = &GLB_DATA->unkBD8[no];
    s32 parts[8];
    s32 options[4];
    s32 partNum;
    s32 optionNum;
    s32 sum0;
    s32 sum1;
    s32 sum2;
    s32 sum3;
    s32 sum4;
    s32 base0;
    s32 base1;
    s32 base2;
    s32 base4;
    s32 i;

    partNum = 0;
    parts[partNum] = stock->unk20[0];
    partNum++;
    if (stock->unk20[1] != 0xFFFF) {
        parts[partNum] = stock->unk20[1];
        partNum++;
    }
    if (stock->unk20[2] != 0xFFFF) {
        parts[partNum] = stock->unk20[2];
        partNum++;
    }
    if (stock->unk20[3] != 0xFFFF) {
        parts[partNum] = stock->unk20[3];
        partNum++;
    }
    if (stock->unk20[4] != 0xFFFF) {
        parts[partNum] = stock->unk20[4];
        partNum++;
    }
    if (stock->unk20[5] != 0xFFFF) {
        parts[partNum] = stock->unk20[5];
        partNum++;
    }
    optionNum = 0;
    if (stock->unk20[6] != 0xFFFF) {
        options[optionNum] = stock->unk20[6];
        optionNum++;
    }
    if (stock->unk20[7] != 0xFFFF) {
        options[optionNum] = stock->unk20[7];
        optionNum++;
    }
    if (stock->unk20[8] != 0xFFFF) {
        options[optionNum] = stock->unk20[8];
        optionNum++;
    }
    if (stock->unk20[9] != 0xFFFF) {
        options[optionNum] = stock->unk20[9];
        optionNum++;
    }
    sum0 = 0;
    sum1 = 0;
    sum2 = 0;
    sum3 = 0;
    sum4 = 0;
    for (i = 0; i < partNum; i++) {
        sum0 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk2;
        sum1 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk6;
        sum2 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unk8;
        sum3 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unkA;
        sum4 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[parts[i]].unk20].unkC;
    }
    for (i = 0; i < optionNum; i++) {
        sum0 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk2;
        sum1 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk6;
        sum2 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unk8;
        sum3 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unkA;
        sum4 += (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[options[i]].unk20].unkC;
    }
    base0 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[stock->unk20[0]].unk20].unk2;
    base1 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[stock->unk20[0]].unk20].unk6;
    base2 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[stock->unk20[0]].unk20].unk8;
    base4 = (s16)GLB_DATA->unkF6A8[GLB_DATA->unk22FC[stock->unk20[0]].unk20].unkC;
    for (i = 0; i < stock->unk12; i++) {
        sum0 += ComonNaibu_CulcKaizoParam(base0, i, 0);
    }
    for (i = 0; i < stock->unk13; i++) {
        sum1 += ComonNaibu_CulcKaizoParam(base1, i, 1);
        sum2 += ComonNaibu_CulcKaizoParam(base2, i, 1);
    }
    for (i = 0; i < stock->unk14; i++) {
        sum4 += ComonNaibu_CulcKaizoParam(base4, i, 2);
    }
    stock->unk16[0] = sum0;
    stock->unk16[1] = sum1;
    stock->unk16[2] = sum2;
    stock->unk16[3] = sum3;
    stock->unk16[4] = sum4;
}

/* from ovl/sento/work/port/func_0051BBF8.c */
/* Returns the first free slot (0-5) of an MS's first equipment list, or -1 when it is full. */
s32 func_0051BBF8(GlbRec1DA8 *ms)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].type == 0xFFFF) {
            return i;
        }
    }
    return -1;
}

/* from ovl/sento/work/port/func_0051BC30.c */
/* Classifies a part/weapon kind (1-36) into group 0, 1 or 2; -1 when out of range. */
s32 func_0051BC30(s16 kind)
{
    if (kind >= 0x25) {
        return -1;
    }
    if ((kind >= 1 && kind <= 4) || kind == 0x23) {
        return 0;
    }
    if ((kind >= 5 && kind <= 0x1A) || (kind >= 0x1F && kind <= 0x22) || kind == 0x24) {
        return 1;
    }
    return 2;
}

/* from ovl/sento/work/port/func_0051BC98.c */
/* Tells whether the given item's detail record is of kind 5. */
s32 func_0051BC98(u16 itemNo)
{
    return GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20].unkE == 5;
}

/* from ovl/sento/work/port/func_0051BCD8.c */
/* Removes entry idx from both equipment lists of an MS: moves the following entries up and marks the freed last one empty. */
void func_0051BCD8(GlbRec1DA8 **ms, s32 idx)
{
    for (; idx < 5; idx++) {
        (*ms)->unk22[idx].type = (*ms)->unk22[idx + 1].type;
        (*ms)->unk22[idx].part = (*ms)->unk22[idx + 1].part;
        (*ms)->unk3A[idx].type = (*ms)->unk3A[idx + 1].type;
        (*ms)->unk3A[idx].part = (*ms)->unk3A[idx + 1].part;
    }
    (*ms)->unk22[idx].type = 0xFFFF;
    (*ms)->unk22[idx].part = 0xFFFF;
    (*ms)->unk3A[idx].type = 0xFFFF;
    (*ms)->unk3A[idx].part = 0xFFFF;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051BDA0);

/* from ovl/sento/work/port/Naibu_GetMsTokushu.c */
/* Tells whether the MS of a party member or enemy has special ability bit `kind` (enemies have a second word for kinds 30 and up). */
s32 Naibu_GetMsTokushu(u8 no, s8 kind)
{
    s32 side;
    s32 flags;
    u16 msNo;

    side = TekiMikataHantei(no);
    if (side == 1) {
        if (kind < 30) {
            msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0;
            flags = GLB_DATA->unk1DA8[msNo].unk74;
        } else {
            return 0;
        }
    } else if (side == 2) {
        msNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2;
        if (kind < 30) {
            flags = GLB_DATA->unk1BAE8[msNo].unk5C;
        } else {
            kind -= 30;
            flags = GLB_DATA->unk1BAE8[msNo].unk60;
        }
    } else {
        return 0;
    }
    if ((1 << kind) & flags) {
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/port/func_0051BFE8.c */
/* Returns the battle order position (0-5) of the given character, or -1. */
s32 func_0051BFE8(u16 charNo)
{
    s32 slot;
    s32 i;

    slot = GetPartyMemberIdx(charNo);
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] == slot) {
            return i;
        }
    }
    return -1;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051C040);

/* from ovl/sento/work/port/func_0051C0B8.c */
/* Moves a party MS into a new stock-unit slot: name, parts, tuning levels and option data, then recomputes its parameters. */
void func_0051C0B8(u16 msNo)
{
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
    GlbRecBD8 *stock;
    s32 stockNo;
    s32 i;

    stockNo = Naibu_SetStockUnitParts(-1, 9, ms->unk52[0]);
    stock = &GLB_DATA->unkBD8[stockNo];
    strcpy((char *)stock, (char *)ms);
    if (ms->unk52[1] != 0xFFFF) {
        Naibu_SetStockUnitParts(stockNo, 4, ms->unk52[1]);
    }
    if (ms->unk52[2] != 0xFFFF) {
        Naibu_SetStockUnitParts(stockNo, 5, ms->unk52[2]);
    }
    if (ms->unk52[3] != 0xFFFF) {
        Naibu_SetStockUnitParts(stockNo, 6, ms->unk52[3]);
    }
    if (ms->unk52[4] != 0xFFFF) {
        Naibu_SetStockUnitParts(stockNo, 7, ms->unk52[4]);
    }
    if (ms->unk52[5] != 0xFFFF) {
        Naibu_SetStockUnitParts(stockNo, 8, ms->unk52[5]);
    }
    for (i = 0; i < 4; i++) {
        if (ms->unk52[6 + i] != 0xFFFF) {
            Naibu_SetStockUnitParts(stockNo, i, ms->unk52[6 + i]);
        }
    }
    for (i = 0; i < 3; i++) {
        ((GlbRecBD8Bytes *)stock)->level[i] = ((GlbRec1DA8Bytes *)ms)->level[i];
    }
    stock->unk34[0] = ms->unk66[0];
    stock->unk34[1] = ms->unk66[1];
    stock->unk34[2] = ms->unk66[2];
    stock->unk34[3] = ms->unk66[3];
    stock->unk34[4] = ms->unk66[4];
    stock->unk34[5] = ms->unk66[5];
    for (i = 0; i < 4; i++) {
        ((GlbRecBD8Bytes *)stock)->opt[i] = ((GlbRec1DA8Bytes *)ms)->opt[i];
    }
    stock->unk34[8] = ms->unk66[8];
    stock->unk34[9] = ms->unk66[9];
    stock->unk34[10] = ms->unk66[10];
    ComonNaibu_SetStockUnitParam(stockNo);
}

/* from ovl/sento/work/port/func_0051C2D0.c */
/* Returns a character's parameter 3 adjusted by the party member's status (bit 5: -50%, bit 4: -30%) and the MS bonus flags (+1/5 or +1/10). */
s32 func_0051C2D0(u16 charNo)
{
    s32 base;
    s32 value;
    s32 flags;
    s32 idx;
    s32 status;

    base = (s16)GLB_DATA->unk1880[charNo].unk14[3];
    flags = GLB_DATA->unk1DA8[charNo].unk74;
    idx = GetPartyMemberIdx(charNo);
    if (idx >= 0) {
        status = GLB_DATA->unkB90[idx].unk6;
    } else {
        status = 0;
    }
    value = base;
    if (status & 0x20) {
        value -= value / 2;
    } else if (status & 0x10) {
        value -= value * 30 / 100;
    }
    if (flags & 0x2000) {
        value += base / 5;
    } else if (flags & 0x1000) {
        value += base / 10;
    }
    return value;
}

/* from ovl/sento/work/port/func_0051C3C8.c */
/* Returns a character's parameter 1 adjusted by the party member's status (bit 5: -50%, bit 4: -30%). */
s32 func_0051C3C8(u16 charNo)
{
    s32 base;
    s32 value;
    s32 idx;
    s32 status;

    base = (s16)GLB_DATA->unk1880[charNo].unk14[1];
    idx = GetPartyMemberIdx(charNo);
    if (idx >= 0) {
        status = GLB_DATA->unkB90[idx].unk6;
    } else {
        status = 0;
    }
    value = base;
    if (status & 0x20) {
        value -= value / 2;
    } else if (status & 0x10) {
        value -= value * 30 / 100;
    }
    return value;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051C478);

/* from ovl/sento/work/port/func_0051C528.c */
/* Returns a character's parameter 5 adjusted by the party member's status (bit 5: -50%, bit 4: -30%) and the MS bonus flags (+1/5 or +1/10). */
s32 func_0051C528(u16 charNo)
{
    s32 base;
    s32 value;
    s32 flags;
    s32 idx;
    s32 status;

    base = (s16)GLB_DATA->unk1880[charNo].unk14[5];
    flags = GLB_DATA->unk1DA8[charNo].unk74;
    idx = GetPartyMemberIdx(charNo);
    if (idx >= 0) {
        status = GLB_DATA->unkB90[idx].unk6;
    } else {
        status = 0;
    }
    value = base;
    if (status & 0x20) {
        value -= value / 2;
    } else if (status & 0x10) {
        value -= value * 30 / 100;
    }
    if (flags & 0x800) {
        value += base / 5;
    } else if (flags & 0x400) {
        value += base / 10;
    }
    return value;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051C620);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoMain_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_EndChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_GetTekiKodo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_GetSentoTurn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_GetSentoKekka);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_GetShagekiChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_GetSentoStat);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_SkipWinPose);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051CC28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051CEA0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051CFE0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051D3D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051D610);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", Sento_GetTokushu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0051D7E0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00520218);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005202F0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005203F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00520F18);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", KogekiKanoBukiChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", RpgNaibu_GetMikataData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", RpgNaibu_GetTekiData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_DelMsTurn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_DelCharTurn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetNowCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetMaxCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetMaxCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ChargeZogen);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetSobiBuki);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_BukiShiyoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ChargeBukiChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SelectBukiTaishoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetShutokuCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ChargeShiyoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SelectChargeTaishoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ChargeHangekiChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetShutokuTech);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_TechShiyoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SelectTechTaishoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ItemShiyoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SelectItemTaishoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetMsJyotaiIjyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetMsJyotaiKaijyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetCharJyotaiIjyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetCharJyotaiKaijyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SentoTokushuChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetSentoTokushu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SentoTokushuKaijyo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_KogekiCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ChargeCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_TechCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ItemCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_BogyoCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_TameruCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_KotaiCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_NigeruCmdChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_KotaiJikko);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetKakutoKogeki);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetShagekiKogeki);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetHayasa);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetKakutoCritical);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_GetShagekiCritical);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_KodoKanoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_SetCommand);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_JyotaiJikko);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SentoNaibu_ItemShojiKanoChk);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_BattleLogic);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_BattleLogic2);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_InsSortS8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_InsSortS32);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_Rand);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_PercentTest);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00525598);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00525BD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005263D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005266F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005269D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00526E78);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00526FB8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00527128);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00527268);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_GetTarget);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_QueryWeapon);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_QueryBullet);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_GetTechnicCategory);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_GetTechnicAttckDamage);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_GetChargeCategory);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_QueryHistoryCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00527E60);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00527EA8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005282A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005289B8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00528A40);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00528E98);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00528FD8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicBoss_EnemyToBoss);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00529B28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicGetUsableCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00529E70);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00529FC0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052A198);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052A3A8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052A620);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052A6A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052A888);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052AAB8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052AAE8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052AC08);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052AE18);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052AFB0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052B148);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052B480);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052B770);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052B830);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052B8E0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052BA08);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052BD48);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052C048);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052C110);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052C1A8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052C268);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicConfuseTarget);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052C478);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052CCA8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052CCF8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicOrgBoneChargeWeapon);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicGetOrgBoneChargeWeapon);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicRevise);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052D308);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052D4D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicReviseClearFlag);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0052D560);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_MainTaskStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_TaskStatGet);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_MainTaskEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_MainTaskEndCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_PlayStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_PlayStartBattle);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_PlayStop);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_ActionStatGet);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_CursorDisp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_CursorErase);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_BattleStartDataLoadTaskStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_BattleStartDataLoadEndCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_BattleStartDataLoadTaskEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_KotaiDataLoadTaskStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_KotaiDataLoadEndCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_KotaiDataLoadTaskEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_EnshutsuSaiseDataLoadTaskStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_EnshutsuSaiseDataLoadEndCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_EnshutsuSaiseDataLoadTaskEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_WinningDataLoadTaskStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_WinningDataLoadEndCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_WinningDataLoadTaskEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_EnshutsuDataAnalysis);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_OpeningEnshutsuDataMake);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_CommandEnshutsuDataMake);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_WinningEnshutsuDataMake);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_KotaiEnshutsuDataCnv);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_EnshutsuSaiseDataCnv);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetModelID);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetModelUser);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetModelPosition);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetModelTagPosition);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetModelStandPosition);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_SetModelStatusPosition);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_SetModelCallback);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_ClearModelCallback);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_SetFunnelCallback);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_ClearFunnelCallback);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetLastTurnActionPlayer);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_KakutoFileLoadCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_GetEnemyDeadInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SES_SetTurnRecoverHP);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00534C18);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005354C8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00535BD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00535C78);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00535D00);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005360B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00536200);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005363D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00536820);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005368A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00536938);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005369A8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00536A88);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00536B58);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00536BC0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005392D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00539FB0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053A468);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053A940);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053B2C8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053B400);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053BA10);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053C2E8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053C930);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053CA00);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053CF68);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D448);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D708);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D788);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D890);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D8D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D988);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053D9F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053DC70);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053E4B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053E708);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053EA20);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053EB28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053EE98);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053EF68);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053FAD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00544A00);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00545D80);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005480F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0054EDA8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0054FAC0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005528B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553040);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553460);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553510);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVENT_funcS);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005539B8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553A28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553A60);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553AE0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00553B68);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_InitMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_InitNpcMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_IsUseMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_ResetMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_ExitMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_GetMsgAddr);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_GetNpcInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_GetItemBoxInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetCharMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_DelMsg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetInsVal);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_GetInsVal);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetPriority);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetPageCursor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_GetCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetTrigger);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetWndPos);

/* from ovl/sento/work/port/EVMF_SetInsWord.c */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00554920);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00554A70);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00554B58);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00554C18);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00554DB0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00554DD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_MsgAnimCallBack);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00555278);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00555590);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_MsgAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_MsgAnimCallBack_Edcur);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005557F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_SentoKeisanMain);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_TurnUserMake);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_WeaponTypeSet);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_GetCancelEnemy);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_GetChargeEnemy);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_ChargeTypeCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SK_ConfusionCheck);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00556B60);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00557128);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00562018);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00562130);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005621A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00562538);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00562710);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00563530);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005638E8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00563C90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00563E08);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005641F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00564268);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005642C8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005643C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00564490);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005645E0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_SetupForm);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_UpdateForm);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_RemoveForm);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSM_AttrForm);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Setup2DColWnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Setup2DGrdWnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Setup2DSprite);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Update2D);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Remove2D);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00565888);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_Exit);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgCreate);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgDestroy);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgAdd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetInsertCallBack);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetSelectCallBack);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetSoundCallBack);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetPakCallBack);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetAnimCallBack_Wnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetAnimCallBack_Edcur);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetAnimCallBack_Slcur);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgOn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgOff);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgReqOff);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGeBusy);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetWndStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetContext);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetPosition);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetOffset);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetSpeed);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetPriority);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetSpkColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetSpaceSize);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetFlag);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgTriggerAssign);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetTrigger);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgTriggerOn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgTriggerAutoOn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetFade);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetSizeMax);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetRegion);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetRegionFlag);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetLetterNum);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00567370);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00567440);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005676A8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005677D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005678A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00567980);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00568740);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005687D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00568980);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00568C00);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00568D00);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00568F80);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00569090);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00569710);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00569848);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056A5A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056AB90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056AC28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056AFF8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056B0A8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056B160);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PakStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PakStartSnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PakStop);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PakPause);

/* from ovl/sento/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_0059E1C8 != NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PachiStart);

/* from ovl/sento/work/port/EVPF_PachiStop.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void EVPF_PachiStop(void)
{
    if (D_0059E1CC != NULL) {
        func_0056CA10();
        SYS_DelTask(D_0059E1CC);
        D_0059E1CC = NULL;
    }
}

/* from ovl/sento/work/port/EVPF_PachiQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PachiQuery(void)
{
    return D_0059E1CC != NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PachiReset);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PachiCharaFaceStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PachiCharaSleep);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PachiCharaGetStat);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVPF_PachiGetHandle);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056BA48);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056BBE8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056BC28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056C820);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056CA10);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056CAB8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056CC08);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056D218);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056D518);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_InitBg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_DrawBg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_EndBg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_KyoseiEndBg);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_SetBgLightColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_ResetBgLightColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_GetBgLightColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_SetModelLightColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_ResetModelLightColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEB_GetModelLightColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_InitCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_EndCamera);

/* from ovl/sento/work/port/SEC_KyoseiEndCamera.c */
/* Removes the fade task and its resources. */
void SEC_KyoseiEndCamera(void)
{
    SEC_SetCameraNoScene();
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_RgstCameraData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_ClearRgstCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_StartLoadCameraData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_LoadIsEndCameraData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_StartOpeningCamera);

/* from ovl/sento/work/port/SEC_JikkoIsEndOpeningCamera.c */
/* Returns nonzero while the config window is open. */
s32 SEC_JikkoIsEndOpeningCamera(void)
{
    return D_005ED034;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_SetCommandCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_SetChangeCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_StartEnshutsuCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_LoadSentoEndCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_SetSentoEndCamera);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_SetCameraNoScene);

/* from ovl/sento/work/port/SEC_JikkoIsEndCamera.c */
/* Returns nonzero while the config window is open. */
s32 SEC_JikkoIsEndCamera(void)
{
    return D_005ED034;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_GetCameraTarget);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_SetCameraAnimSpeed);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_CameraPauseOnOff);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_SetStatusCameraFlag);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEC_StartCameraVibration);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005701F0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005703E8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00570878);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00570998);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005709F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00570A70);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00570DA0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00570E80);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00570F58);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005710F0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571128);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005711F0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571340);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571448);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_InitSentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_LoadSentoData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_CheckEndLoadSentoData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_LoadTurnKodo1Data);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_StartSentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_EndSentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_KyoseiEndSentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_CheckEndSentoEnshutsu);

/* from ovl/sento/work/port/SEM_EndSentoEnshutsuCamera.c */
/* Removes the fade task and its resources. */
void SEM_EndSentoEnshutsuCamera(void)
{
    SEC_EndCamera();
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_PlaySentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_RestartPlaySentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_StopSentoEnshutsu);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_GetSentoEnshutsuPlayStat);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_GetSentoEnshutsuPlayKomoku);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_StartCharaChange);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEM_CheckEndCharaChange);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005718B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571940);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571B90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571C38);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571DB0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00571F68);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_Main);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_FuncRgst);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_FuncRgst2);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_FuncDelete);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_GetStat);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_GetWorkPtr);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponDispCustomMS);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponDispChange);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponEraseCustomMS);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponChangeEnemyMS);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponEraseEnemyMS);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_SetWeaponLocasDispCB);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponLocasDispStart);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_WeaponLocasDispEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SEF_DamageNumDisp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005739C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00573B48);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00573B68);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00573B90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00573BC8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00574128);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", sef_effectMain);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576AD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576B48);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576C30);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576C90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576CF0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576D80);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576DE0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576E40);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576ED0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576F30);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00576F90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577020);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577078);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005770D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577160);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005771C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577220);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005772B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577420);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005775C8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005777B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005778D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577988);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577A60);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577CD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00577EC8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005780C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00578168);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005784D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_SuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_SuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_Close);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_GetPaddata);

/* from ovl/sento/work/port/SNTALLW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTALLW_IsEnd(void)
{
    return D_00601704 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTALLW_DrawFontPlayerInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00578AD8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00578D28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00578F20);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00579560);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005795A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_SetEnemyInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_SetEnemyHP);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_SetEnemyEN);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_SetMSStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_SetCharaStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSE_Start);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_Updata);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_GetPaddata);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTANALYSEW_Close);

/* from ovl/sento/work/port/SNTANALYSEW_Reset.c */
/* Removes the info window task and its draw prims. */
void SNTANALYSEW_Reset(void)
{
    if (D_00601750 != NULL) {
        if (((InfowWork *)D_00601750->state)->state != 0) {
            func_0057A6B8();
        }
        SYS_DelTask(D_00601750);
        D_00601750 = NULL;
    }
}

/* from ovl/sento/work/port/SNTANALYSEW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTANALYSEW_IsEnd(void)
{
    return D_00601750 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00579A40);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00579B38);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00579D08);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057A6B8);

/* from ovl/sento/work/port/func_0057A6F0.c */
/* Returns the number of frames that passed since work->lastVsync. */
s32 func_0057A6F0(Sub6A2358Work *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->lastVsync) {
        return (SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057A780);

/* from ovl/sento/work/port/func_0057AD90.c */
/* Insertion-sorts the ids by ascending key (both arrays in place) and copies the sorted ids to out. */
void func_0057AD90(s32 *ids, s32 *keys, s32 *out, s32 count)
{
    s32 tmp[2];
    s32 i;
    s32 j;

    for (i = 1; i < count; i++) {
        for (j = i; j > 0 && keys[j - 1] > keys[j]; j--) {
            tmp[0] = ids[j];
            tmp[1] = keys[j];
            ids[j] = ids[j - 1];
            keys[j] = keys[j - 1];
            ids[j - 1] = tmp[0];
            keys[j - 1] = tmp[1];
        }
    }
    for (i = 0; i < count; i++) {
        out[i] = ids[i];
    }
}

/* from ovl/sento/work/port/GAMEOVER_Init.c */
/* Clears the info window task pointer. */
void GAMEOVER_Init(void)
{
    win_pTask = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", GAMEOVER_Start);

/* from ovl/sento/work/port/GAMEOVER_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 GAMEOVER_IsEnd(void)
{
    return win_pTask == 0;
}

/* from ovl/sento/work/port/GAMEOVER_End.c */
/* Removes the fade task and its resources. */
void GAMEOVER_End(void)
{
    FADE_Reset();
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057AF20);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057AFE8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B180);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B760);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B790);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B7C8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B7D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B800);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057B818);

/* from ovl/sento/work/port/INFOW_Init.c */
/* Clears the info window task pointer. */
void INFOW_Init(void)
{
    D_00601B58 = NULL;
}

/* from ovl/sento/work/port/INFOW_Open.c */
/* Opens the info window with message msgNo (or just changes the message when it is already open). */
void INFOW_Open(s32 msgNo, s32 *args)
{
    InfowWork *work;
    Task *task;

    if (D_00601B58 != NULL) {
        work = (InfowWork *)D_00601B58->state;
        INFOW_ChangeMessage(msgNo, args);
        work->state = 1;
    } else {
        task = SYS_RgstTask(func_0057C208, 0x20, 0xFE);
        work = (InfowWork *)task->state;
        D_00601B58 = task;
        work->state = 0;
        work->suspend = 0;
        work->fade = 0;
        work->slide = 4;
        work->msgNo = -1;
        work->camera = 3;
        INFOW_ChangeMessage(msgNo, args);
        func_0057C190();
    }
}

/* from ovl/sento/work/port/INFOW_SetDamageMessage.c */
/* Sets the info window text to "Total <n> Damage" / "Average <n> Damage" (n in full-width digits, at most 4). */
void INFOW_SetDamageMessage(s32 kind, s32 damage)
{
    u8 digits[16];
    char prefix[2][9] = { "Total ", "Average " };
    char num[16];
    char buf[0x200];
    f32 size[4];
    InfowWork *work;
    s32 value;
    s32 rest;
    s32 count;
    s32 i;
    s32 j;
    s32 pos;
    s32 len;

    work = (InfowWork *)D_00601B58->state;
    value = -damage;
    strcpy(buf, prefix[kind]);
    count = 0;
    pos = 0;
    for (i = 1; i < 5; i++) {
        digits[pos++] = value % 10;
        count++;
        rest = value / 10;
        if (rest == 0) {
            break;
        }
        value = rest;
    }
    pos = 0;
    for (i = count - 1; i >= 0; i--) {
        num[pos++] = 0x82;
        num[pos++] = digits[i] + 0x4F;
    }
    num[pos] = 0;
    strcat(buf, num);
    strcat(buf, " Damage");
    strcpy(D_00601758[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&size[0], NULL, NULL, D_00601758[0]);
    if (size[0] + 16.0f > 496.0f) {
        work->wait = 60;
        len = strlen(D_00601758[0]);
        for (j = 11; j >= 0; j--) {
            D_00601758[0][len++] = ' ';
        }
        D_00601758[0][len] = 0;
        FSF_CalDispSize(&size[0], NULL, NULL, D_00601758[0]);
        strcpy(D_00601758[1], D_00601758[0]);
        work->width = size[0];
        work->scrollX[0] = 16;
        work->lineCount = 2;
        work->scrollX[1] = size[0] + work->scrollX[0];
    } else {
        work->wait = -1;
        work->lineCount = 1;
        work->scrollX[0] = 16;
    }
    work->regionPrint = 1;
    work->hasMessage = 1;
}

/* from ovl/sento/work/port/INFOW_ChangeMessage.c */
/* Sets the info window text to message msgNo; with args, Shift-JIS "(yen)insert(name)" tags are replaced by names looked up from args. */
void INFOW_ChangeMessage(s32 msgNo, s32 *args)
{
    char name[0x80];
    char buf[0x200];
    f32 width;
    InfowWork *work;
    char *src;
    s32 len;
    s32 i;
    s32 pos;

    work = (InfowWork *)D_00601B58->state;
    if ((u32)msgNo >= 0x355) {
        msgNo = -1;
    }
    if (msgNo == -1) {
        work->msgNo = msgNo;
        work->hasMessage = 0;
        return;
    }
    if (work->msgNo == msgNo && args == NULL) {
        return;
    }
    if ((u32)(msgNo - 0x59) < 0xC || (u32)(msgNo - 0x66) < 0xB) {
        work->regionPrint = 1;
    } else {
        work->regionPrint = 0;
    }
    if (args != NULL) {
        src = infow_msgTbl[msgNo];
        len = 0;
        while (*src != 0) {
            if (strncmp(src, "\201\217\221\175\223\374\201\151", 8) == 0) { /* SJIS "(yen)insert(" opens a tag */
                src += 8;
                for (i = 0; strncmp(src, "\201\152", 2) != 0; i++, src++) { /* SJIS ")" closes it */
                    name[i] = *src;
                }
                name[i] = 0;
                src += 2;
                if (strcmp(name, "\203\134\201\133\203\147\203\201\203\152\203\205\201\133") == 0) { /* "sort menu" */
                    strncpy(buf + len, D_005C7308[*args], strlen(D_005C7308[*args]));
                    len += strlen(D_005C7308[*args++]);
                } else if (strcmp(name, "\216\300\215\163\225\220\212\355") == 0) { /* "weapon used" */
                    strncpy(buf + len, (char *)0x1FDF2FC + *args * 0x28, strlen((char *)0x1FDF2FC + *args * 0x28));
                    len += strlen((char *)0x1FDF2FC + *args++ * 0x28);
                } else if (strcmp(name, "\216\300\215\163\203\165\201\133\203\130\203\147\213\132") == 0) { /* "boost attack used" */
                    strncpy(buf + len, (char *)0x1FEF024 + *args * 0x23, strlen((char *)0x1FEF024 + *args * 0x23));
                    len += strlen((char *)0x1FEF024 + *args++ * 0x23);
                } else if (strcmp(name, "\216\300\215\163\203\145\203\116\203\152\203\142\203\116") == 0) { /* "technique used" */
                    strncpy(buf + len, (char *)0x1FEE6D8 + *args * 0x22, strlen((char *)0x1FEE6D8 + *args * 0x22));
                    len += strlen((char *)0x1FEE6D8 + *args++ * 0x22);
                } else if (strcmp(name, "\216\300\215\163\203\101\203\103\203\145\203\200") == 0) { /* "item used" */
                    strncpy(buf + len, (char *)0x1FDF2FC + *args * 0x28, strlen((char *)0x1FDF2FC + *args * 0x28));
                    len += strlen((char *)0x1FDF2FC + *args++ * 0x28);
                }
            } else {
                buf[len++] = *src++;
            }
        }
        buf[len] = 0;
    } else {
        strcpy(buf, infow_msgTbl[msgNo]);
    }
    strcpy(D_00601758[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&width, NULL, NULL, D_00601758[0]);
    if (width + 16.0f > 496.0f) {
        work->wait = 60;
        pos = strlen(D_00601758[0]);
        for (i = 11; i >= 0; i--) {
            D_00601758[0][pos++] = ' ';
        }
        D_00601758[0][pos] = 0;
        FSF_CalDispSize(&width, NULL, NULL, D_00601758[0]);
        strcpy(D_00601758[1], D_00601758[0]);
        work->width = width;
        work->scrollX[0] = 16;
        work->lineCount = 2;
        work->scrollX[1] = width + work->scrollX[0];
    } else {
        work->wait = -1;
        work->lineCount = 1;
        work->scrollX[0] = 16;
    }
    work->hasMessage = 1;
    work->msgNo = msgNo;
}

/* from ovl/sento/work/port/INFOW_SuspendON.c */
/* Makes the info window slide away while something else is shown. */
void INFOW_SuspendON(void)
{
    ((InfowWork *)D_00601B58->state)->suspend = 1;
}

/* from ovl/sento/work/port/INFOW_SuspendOFF.c */
/* Lets the info window slide back in. */
void INFOW_SuspendOFF(void)
{
    ((InfowWork *)D_00601B58->state)->suspend = 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", INFOW_Close);

/* from ovl/sento/work/port/INFOW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 INFOW_IsEnd(void)
{
    return D_00601B58 == 0;
}

/* from ovl/sento/work/port/INFOW_Reset.c */
/* Removes the info window task and its draw prims. */
void INFOW_Reset(void)
{
    if (D_00601B58 != NULL) {
        if (((InfowWork *)D_00601B58->state)->state != 0) {
            func_0057C570();
        }
        SYS_DelTask(D_00601B58);
        D_00601B58 = NULL;
    }
}

/* from ovl/sento/work/port/func_0057C190.c */
/* Creates the draw prims of the info window frame. */
void func_0057C190(void)
{
    WinDrawInitParam param;

    param.unk0 = ((InfowWork *)D_00601B58->state)->camera;
    param.unk4 = 0x262;
    param.unk8 = 0x200;
    param.unkC = 0x22;
    param.unk10 = 5;
    param.unk14 = D_005C7300;
    param.unk18 = 0;
    param.unk1C = NULL;
    param.unk20 = (s32)D_005C7268;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}

/* from ovl/sento/work/port/func_0057C208.c */
/* Info window task: runs the open/close fade and the suspend slide, then draws. */
void func_0057C208(Task *task)
{
    InfowWork *work = (InfowWork *)D_00601B58->state;

    if (work->state == 0) {
        work->state = 1;
    }
    if (work->suspend == 1) {
        if (work->slide > 0) {
            work->slide--;
        }
    } else if (work->slide < 4) {
        work->slide++;
    }
    if (work->state < 2) {
        if (work->fade < 8) {
            work->fade = 8;
        }
    } else if (work->state == 2) {
        if (work->fade > 0) {
            work->fade = 0;
        }
        if (work->fade == 0) {
            work->state = 3;
        }
    }
    if (work->state == 3) {
        INFOW_Reset();
    } else {
        func_0057C2E8(work);
    }
}

/* from ovl/sento/work/port/func_0057C2E8.c */
/* Draws the info window frame and its (scrolling) message. */
void func_0057C2E8(InfowWork *work)
{
    WinDrawParam param;
    u8 alpha = work->fade * 255 / 8; /* open/close fade */
    u8 color = work->slide * 127 / 4 - 0x80; /* dimmed while suspended */
    s32 oldCamera;
    s32 i;

    param.unk0 = 0x262;
    param.unk4 = 5;
    param.unk8 = 0;
    param.unkC = 0xB;
    param.unk10 = 0x200;
    param.unk14 = 0x22;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x8A;
    param.unk24 = NULL;
    param.unk28 = (s32)D_005C7268;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_005C7300;
    WIN_Draw(&param);
    if (work->hasMessage) {
        if (work->wait > 0) {
            work->wait--;
        }
        if (work->wait == 0) {
            work->scrollX[0] -= 2;
            work->scrollX[1] -= 2;
            if (work->scrollX[0] + work->width < 0) {
                work->scrollX[0] = work->scrollX[1] + work->width;
            }
            if (work->scrollX[1] + work->width < 0) {
                work->scrollX[1] = work->scrollX[0] + work->width;
            }
        }
        FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
        FSF_SetFont(0);
        FSF_SetPriority(0x8C);
        FSF_SetFontColor(color, color, color, alpha);
        oldCamera = FSF_ChangeCamera(work->camera);
        if (!work->regionPrint) {
            for (i = 0; i < work->lineCount; i++) {
                if (work->scrollX[i] <= 0x200) {
                    FSF_MoveFocus(1, work->scrollX[i], 6.0f);
                    FSF_Print("%s", D_00601758[i]);
                }
            }
        } else {
            FSF_SetRegion(0, 0x200, 2);
            FSF_MoveFocus(1, 0.0f, 6.0f);
            FSF_PrintRegion("%s", D_00601758[0]);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}

/* from ovl/sento/work/port/func_0057C570.c */
/* Unlinks the five 2D draw prims of the info window frame. */
void func_0057C570(void)
{
    s32 id;

    for (id = 0x262; id < 0x267; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/sento/work/port/SNTKOEIW_Init.c */
/* Clears the info window task pointer. */
void SNTKOEIW_Init(void)
{
    D_00601B60 = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_SuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_SuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_Close);

/* from ovl/sento/work/port/SNTKOEIW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTKOEIW_IsEnd(void)
{
    return D_00601B60 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_SetSelectMark);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_ChangeCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_IsEndChangeParam);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEIW_UpdateCharaData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057C920);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057CD10);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057CE28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057D360);

/* from ovl/sento/work/port/SNTKOEISELW_Init.c */
/* Clears the info window task pointer. */
void SNTKOEISELW_Init(void)
{
    D_00601B64 = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEISELW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEISELW_SuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEISELW_SuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEISELW_Close);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTKOEISELW_GetInfo);

/* from ovl/sento/work/port/SNTKOEISELW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTKOEISELW_IsEnd(void)
{
    return D_00601B64 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057D5C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057D910);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057E170);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiOpen);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiSuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiSuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiClose);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiDispON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiDispOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiIsEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_BukiGetInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057E5D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057E658);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemOpen);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemSuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemSuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemClose);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemDispON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemDispOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemIsEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ItemGetInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057F248);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057F2D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicOpen);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicSuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicSuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicClose);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicDispON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicDispOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicIsEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_TechnicGetInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057FB18);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0057FBA0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeOpen);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeSuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeSuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeClose);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeDispON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeDispOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeIsEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SELLIST_ChargeGetInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005801C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00580248);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00580538);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00580938);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00580BC0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00580F08);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581168);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581670);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581698);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005816D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581710);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581738);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581890);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005818B0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581938);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581990);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581AE0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581CD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581E48);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTEND_LoadStart);

/* from ovl/sento/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_005C80DC == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTEND_LoadReset);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00581FA8);

/* from ovl/sento/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_005C80DC = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SMENU_LoadStart);

/* from ovl/sento/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_005C80DC == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00582158);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SMENU_LoadReset);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_Init);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_GetInfo);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_SuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_SuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_DispON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_DispOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_Close);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTCMD_IsEnd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00582890);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00582918);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00582D40);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00582E60);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00583670);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005836D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005838C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00583908);

/* from ovl/sento/work/port/SNTEND_Init.c */
/* Clears the info window task pointer. */
void SNTEND_Init(void)
{
    D_00602868 = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTEND_Start);

/* from ovl/sento/work/port/SNTEND_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEnd(void)
{
    return D_00602868 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00583C38);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00583F10);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005843E8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005845C0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005846D0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00584760);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00584798);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00584CD8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00584FE0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005851E8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00585220);

/* from ovl/sento/work/port/SNTSTW_Init.c */
/* Clears the info window task pointer. */
void SNTSTW_Init(void)
{
    sntstw_pTask = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_SuspendON);

/* from ovl/sento/work/port/SNTSTW_SuspendOFF.c */
/* Leaves the member-swap mode of the party panel. */
void SNTSTW_SuspendOFF(void)
{
    ((CharaPanelWork *)sntstw_pTask->state)->changeMode = 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_Close);

/* from ovl/sento/work/port/SNTSTW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTSTW_IsEnd(void)
{
    return sntstw_pTask == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_SetMSStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_UpdateStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_UpdateStatus2);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_HideStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTSTW_ShowStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00585730);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00585928);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00585A38);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00585B50);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTTGTSEL_Start);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTTGTSEL_GetData);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTTGTSEL_End);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005863D0);

/* from ovl/sento/work/port/SNTTEKIW_Init.c */
/* Clears the info window task pointer. */
void SNTTEKIW_Init(void)
{
    D_00602870 = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MakeTekiHenkanIdxTbl);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTTEKIW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTEKIW_SuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTTEKIW_SuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTTEKIW_Close);

/* from ovl/sento/work/port/SNTTEKIW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTTEKIW_IsEnd(void)
{
    return D_00602870 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00586B10);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00586CC8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00587330);

/* from ovl/sento/work/port/SNTZENEIW_Init.c */
/* Clears the info window task pointer. */
void SNTZENEIW_Init(void)
{
    D_00602874 = NULL;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_Open);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_SuspendON);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_SuspendOFF);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_Close);

/* from ovl/sento/work/port/SNTZENEIW_IsEnd.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTZENEIW_IsEnd(void)
{
    return D_00602874 == 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_Kotai);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_IsEndKotai);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_SetSelectMark);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_SetActive);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_ChangeHP);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_ChangeTP);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_ChangeCharge);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_SetMSStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_SetCharaStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_IsEndChangeParam);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", SNTZENEIW_UpdateStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00587D90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00587ED0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00587FD8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00589358);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005893A8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005893F8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00589538);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00589610);

/* from ovl/sento/work/port/FADE_SetFlag.c */
/* Sets the flag of the running fade task. */
void FADE_SetFlag(s32 flag)
{
    ((TitleFadeWork *)D_00602878->state)->flag = flag;
}

/* from ovl/sento/work/port/FADEIN_Start.c */
/* Starts the fade-in task. */
void FADEIN_Start(s32 frames)
{
    D_00602878 = SYS_RgstTask(func_005897B8, 0x18, 0xFE);
    func_005899C8(0x261, 4, 0xA0, 0xFF, frames);
}

/* from ovl/sento/work/port/FADEOUT_Start.c */
/* Starts the fade-out task. */
void FADEOUT_Start(s32 frames)
{
    D_00602878 = SYS_RgstTask(func_005898C0, 0x18, 0xFE);
    func_005899C8(0x261, 4, 0xA0, 0, frames);
}

/* from ovl/sento/work/port/FADEIN_IsEnd.c */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 FADEIN_IsEnd(void)
{
    if (D_00602878 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_00602878->state)->unk14;
}

/* from ovl/sento/work/port/FADEOUT_IsEnd.c */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 FADEOUT_IsEnd(void)
{
    if (D_00602878 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_00602878->state)->unk14;
}

/* from ovl/sento/work/port/FADE_Reset.c */
/* Removes the fade task and its resources. */
void FADE_Reset(void)
{
    func_00589B38();
}

/* from ovl/sento/work/port/func_005897B8.c */
/* Fade task step: draws the full-screen panel and ramps its alpha down over work->unkC frames. */
void func_005897B8(Task *task)
{
    WinDrawParam param;
    TitleFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadeWork *)task->state;
    param.unk0 = work->unk2;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = 0;
    param.unk20 = 0xFF;
    param.unk24 = D_005C9FB8;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_005C9FD0;
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(work->unk2);
    prim->unk48 = 65535.0f;
    if (work->unk0 < work->unkC) {
        prim->color.a = ~(work->unk0 * 0xFF / (work->unkC - 1));
        if (work->flag != 0) {
            work->unk0++;
        }
    } else {
        prim->color.a = 0;
        work->unk14 = 1;
    }
}

/* from ovl/sento/work/port/func_005898C0.c */
/* Fade task step: draws the full-screen panel and ramps its alpha up over work->unkC frames. */
void func_005898C0(Task *task)
{
    WinDrawParam param;
    TitleFadeWork *work;
    B3d2DDrawPrim *prim;

    work = (TitleFadeWork *)task->state;
    param.unk0 = work->unk2;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = 0;
    param.unk20 = 0xFF;
    param.unk24 = D_005C9FB8;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_005C9FD0;
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(work->unk2);
    prim->unk48 = 65535.0f;
    if (work->unk0 < work->unkC) {
        prim->color.a = work->unk0 * 0xFF / (work->unkC - 1);
        if (work->flag != 0) {
            work->unk0++;
        }
    } else {
        prim->color.a = 0xFF;
        work->unk14 = 1;
    }
}

/* from ovl/sento/work/port/func_005899C8.c */
/* Sets up the fade work: camera, sub raster, and the full-screen panel primitive. */
void func_005899C8(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames)
{
    WinDrawInitParam init;
    WinDrawParam param;
    TitleFadeWork *work;
    B3dCamera *camera;

    work = (TitleFadeWork *)D_00602878->state;
    work->flag = 1;
    work->unk2 = prim;
    work->unk0 = 0;
    work->unk14 = 0;
    work->unkC = frames;
    work->camera = B3D_CreateCamera(cameraHandle);
    work->texture = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, textureHandle);
    camera = B3D_GetCamera(work->camera);
    camera->unk20 = 3;
    camera->unk4C = 0;
    camera->unk4D = 0;
    camera->unk4E = 0;
    camera->unk12 = work->texture;
    init.unk0 = cameraHandle;
    init.unk4 = prim;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 1;
    init.unk14 = D_005C9FD0;
    init.unk18 = 0;
    init.unk1C = D_005C9FB8;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    param.unk0 = prim;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = alpha;
    param.unk20 = 0xFF;
    param.unk24 = D_005C9FB8;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_005C9FD0;
    WIN_Draw(&param);
}

/* from ovl/sento/work/port/func_00589B38.c */
/* Frees the fade task: sub raster, camera, panel primitive and the task itself. */
void func_00589B38(void)
{
    TitleFadeWork *work;

    if (D_00602878 != NULL) {
        work = (TitleFadeWork *)D_00602878->state;
        B3D_DelTexture(work->texture);
        B3D_DelCamera(work->camera);
        B3D_UnLink2DDrawPrim(work->unk2);
        SYS_DelTask(D_00602878);
        D_00602878 = NULL;
    }
}

/* from ovl/sento/work/port/WINCMN_GetMergeFileAdr.c */
/* Returns the address of entry `index` inside a merged file. */
void *WINCMN_GetMergeFileAdr(void *file, s32 index)
{
    return (u8 *)file + func_00589BB8(file, index);
}

/* from ovl/sento/work/port/func_00589BB8.c */
/* Returns the offset of entry `index` from a merged file's header table. */
s32 func_00589BB8(void *file, s32 index)
{
    return ((s32 *)file)[index + 3];
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WINCMN_GetCharaName);

/* from ovl/sento/work/port/WINCMN_GetZeneiNum.c */
/* Counts the occupied front-row (zenei) party slots. */
s32 WINCMN_GetZeneiNum(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 3; i++) {
        u8 *slot = (u8 *)0x01FDDB89 + i;

        if (*slot != 0xFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/sento/work/port/WINCMN_GetKoeiNum.c */
/* Counts the occupied back-row (koei) party slots. */
s32 WINCMN_GetKoeiNum(void)
{
    s32 count = 0;
    s32 i;
    u8 *party = (u8 *)0x01FDDB8C;

    for (i = 0; i < 3; party++, i++) {
        if (*party != 0xFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/sento/work/port/WINCMN_GetTekiNum.c */
/* Counts the occupied enemy slots. */
s32 WINCMN_GetTekiNum(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 5; i++) {
        if (((WincmnTekiEntry *)0x01FEFF60)[i].id != 0xFFFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/sento/work/port/WINCMN_GetKetasu.c */
/* Returns the number of decimal digits of a value. */
s32 WINCMN_GetKetasu(s32 value)
{
    s32 digits = 1;

    for (;;) {
        value /= 10;
        if (value == 0) {
            break;
        }
        digits++;
    }
    return digits;
}

/* from ovl/sento/work/port/WINCMN_DelTexture.c */
/* Deletes every window texture and clears the face character list. */
void WINCMN_DelTexture(void)
{
    s32 i;
    for (i = 0; i < 0x4F; i++) {
        if (win_texHList[i] != -1) {
            B3D_DelTexture(win_texHList[i]);
            win_texHList[i] = -1;
        }
    }
    for (i = 0; i < 6; i++) {
        face_charaNo[i] = 0xFF;
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WINCMN_GetCharaStatus);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WINCMN_GetMSStatus);

/* from ovl/sento/work/port/WINCMN_GetTechnicSortList.c */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_0058A058(list, 0, num - 1);
    }
}

/* from ovl/sento/work/port/WINCMN_GetBstSortList.c */
/* Sorts a list of character numbers by sort key, then by number among equal keys. */
void WINCMN_GetBstSortList(u16 *list, s32 num)
{
    s32 i;
    u16 a;
    u16 b;

    if (num >= 2) {
        func_0058A188(list, 0, num - 1);
        for (i = 0; i <= num - 2; i++) {
            a = list[i];
            b = list[i + 1];
            if (CHARA_SORT_KEY(a) == CHARA_SORT_KEY(b) && b < a) {
                list[i] = b;
                list[i + 1] = a;
            }
        }
    }
}

/* from ovl/sento/work/port/func_0058A058.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0058A058(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0058A0D0(list, left, right);
        func_0058A058(list, left, mid - 1);
        func_0058A058(list, mid + 1, right);
    }
}

/* from ovl/sento/work/port/func_0058A0D0.c */
/* Quicksort partition of a u16 list in ascending order; returns the pivot's final index. */
s32 func_0058A0D0(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while (list[++i] < list[hi]) {
        }
        while (i < --j && list[j] > list[hi]) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}

/* from ovl/sento/work/port/func_0058A188.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0058A188(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0058A200(list, left, right);
        func_0058A188(list, left, mid - 1);
        func_0058A188(list, mid + 1, right);
    }
}

/* from ovl/sento/work/port/func_0058A200.c */
/* Quicksort partition step by character sort key: pivot is list[hi], returns its final index. */
s32 func_0058A200(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        do {
            i++;
        } while (CHARA_SORT_KEY(list[i]) < CHARA_SORT_KEY(list[hi]));
        j--;
        if (i < j) {
            while (CHARA_SORT_KEY(list[hi]) < CHARA_SORT_KEY(list[j])) {
                j--;
                if (i >= j) {
                    break;
                }
            }
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[hi];
    list[hi] = tmp;
    return i;
}

/* from ovl/sento/work/port/WINCMN_drawLinkF4.c */
/* Sets up 2D draw primitive `id` as a flat untextured rectangle at an offset and links it. */
void WINCMN_drawLinkF4(WincmnLinkF4 *param, s32 id, s32 offsetX, s32 offsetY)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unkE;
    prim->unkC = win_camH;
    prim->unk28 = -1;
    prim->unk32 = -(param->x + offsetX);
    prim->unk34 = -(param->y + offsetY);
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->unk2A = 0;
    prim->unk2C = 0;
    prim->unk2E = param->w;
    prim->unk30 = param->h;
    prim->unk3C = 0;
    prim->color.r = param->color.r;
    prim->color.g = param->color.g;
    prim->color.b = param->color.b;
    prim->color.a = param->color.a;
    prim->unkD = param->unk10;
    prim->unkF = param->unk11;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/sento/work/port/WINCMN_drawLinkG4.c */
/* Sets up 2D draw primitive `id` as a gouraud untextured quad and links it. */
void WINCMN_drawLinkG4(WincmnLinkG4 *param, s32 id)
{
    WinQuadPrim *prim = (WinQuadPrim *)B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unk1A;
    prim->unkC = win_camH;
    prim->unk98 = -1;
    prim->color[0].r = param->color[0].r;
    prim->color[1].r = param->color[3].r;
    prim->color[2].r = param->color[2].r;
    prim->color[3].r = param->color[1].r;
    prim->color[0].g = param->color[0].g;
    prim->color[1].g = param->color[3].g;
    prim->color[2].g = param->color[2].g;
    prim->color[3].g = param->color[1].g;
    prim->color[0].b = param->color[0].b;
    prim->color[1].b = param->color[3].b;
    prim->color[2].b = param->color[2].b;
    prim->color[3].b = param->color[1].b;
    prim->color[0].a = param->color[0].a;
    prim->color[1].a = param->color[3].a;
    prim->color[2].a = param->color[2].a;
    prim->color[3].a = param->color[1].a;
    prim->unkD = param->unk1C;
    prim->unkF = param->unk1D;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/sento/work/port/WINCMN_drawLinkFT4.c */
/* Sets up 2D draw primitive `id` as a flat textured rectangle at an offset and links it. */
void WINCMN_drawLinkFT4(WincmnTexRect *tex, WincmnLinkFT4 *param, s32 id, s32 offsetX, s32 offsetY)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unkC | 8;
    prim->unkC = win_camH;
    prim->unk28 = D_005167F0[tex->texNo].texture;
    prim->unk2A = tex->u;
    prim->unk2C = tex->v;
    prim->unk2E = tex->w;
    prim->unk30 = tex->h;
    prim->unk32 = -(param->x + offsetX);
    prim->unk34 = -(param->y + offsetY);
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->color.r = param->color.r;
    prim->color.g = param->color.g;
    prim->color.b = param->color.b;
    prim->color.a = param->color.a;
    prim->unkD = param->unkE;
    prim->unkF = param->unkF;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/sento/work/port/WINCMN_drawLinkGT4.c */
/* Sets up 2D draw primitive `id` as a gouraud textured quad and links it. */
void WINCMN_drawLinkGT4(WincmnTexRect *tex, WincmnLinkGT4 *param, s32 id)
{
    WinQuadPrim *prim = (WinQuadPrim *)B3D_Get2DDrawPrim(id);

    prim->unk8 = param->unk18;
    prim->unkC = win_camH;
    prim->unk98 = D_005167F0[tex->texNo].texture;
    prim->u[0] = tex->u;
    prim->v[0] = tex->v;
    prim->u[1] = tex->u + tex->w;
    prim->v[1] = tex->v;
    prim->u[2] = prim->u[1];
    prim->v[2] = tex->v + tex->h;
    prim->u[3] = prim->u[0];
    prim->v[3] = prim->v[2];
    prim->color[0].r = param->color[0].r;
    prim->color[1].r = param->color[3].r;
    prim->color[2].r = param->color[2].r;
    prim->color[3].r = param->color[1].r;
    prim->color[0].g = param->color[0].g;
    prim->color[1].g = param->color[3].g;
    prim->color[2].g = param->color[2].g;
    prim->color[3].g = param->color[1].g;
    prim->color[0].b = param->color[0].b;
    prim->color[1].b = param->color[3].b;
    prim->color[2].b = param->color[2].b;
    prim->color[3].b = param->color[1].b;
    prim->color[0].a = param->color[0].a;
    prim->color[1].a = param->color[3].a;
    prim->color[2].a = param->color[2].a;
    prim->color[3].a = param->color[1].a;
    prim->unkD = param->unk1A;
    prim->unkF = param->unk1B;
    B3D_Link2DDrawPrim(id);
}

/* from ovl/sento/work/port/WINCMN_DrawF4.c */
/* Sets up a flat-coloured window sprite prim: tinted colour, position and priority. */
void WINCMN_DrawF4(WincmnF4Param *param)
{
    B3d2DDrawPrim *prim = B3D_Get2DDrawPrim(param->primId);

    prim->unk8 |= 1;
    prim->unk38 = param->unk1C;
    prim->color.r = param->data->color.r * param->bright / 255;
    prim->color.g = param->data->color.g * param->bright / 255;
    prim->color.b = param->data->color.b * param->bright / 255;
    prim->color.a = param->data->color.a * param->alpha / 255;
    prim->x = param->x;
    prim->y = param->y;
    prim->unk48 = 65535.0f;
    prim->unkE = (u8)param->prio - param->data->prio;
}

/* from ovl/sento/work/port/WINCMN_DrawG4.c */
/* Sets up a gouraud-shaded window quad prim: tinted corner colours, scaled rectangle and priority. */
void WINCMN_DrawG4(WincmnG4Param *param)
{
    WincmnG4Data *data = param->data;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->primId);

    f32 left;
    f32 top;

    ((B3d2DDrawPrim *)quad)->unk8 |= 1;
    quad->colors[0].r = data->colors[0].r * param->bright / 255;
    quad->colors[1].r = data->colors[3].r * param->bright / 255;
    quad->colors[2].r = data->colors[2].r * param->bright / 255;
    quad->colors[3].r = data->colors[1].r * param->bright / 255;
    quad->colors[0].g = data->colors[0].g * param->bright / 255;
    quad->colors[1].g = data->colors[3].g * param->bright / 255;
    quad->colors[2].g = data->colors[2].g * param->bright / 255;
    quad->colors[3].g = data->colors[1].g * param->bright / 255;
    quad->colors[0].b = data->colors[0].b * param->bright / 255;
    quad->colors[1].b = data->colors[3].b * param->bright / 255;
    quad->colors[2].b = data->colors[2].b * param->bright / 255;
    quad->colors[3].b = data->colors[1].b * param->bright / 255;
    quad->colors[0].a = data->colors[0].a * param->alpha / 255;
    quad->colors[1].a = data->colors[3].a * param->alpha / 255;
    quad->colors[2].a = data->colors[2].a * param->alpha / 255;
    quad->colors[3].a = data->colors[1].a * param->alpha / 255;
    quad->x[0] = left = (param->offX + data->x) * param->scale + param->x;
    quad->y[0] = top = (param->offY + data->y) * param->scale + param->y;
    quad->z[0] = 65535.0f;
    quad->x[2] = quad->x[1] = left + data->w * param->scale;
    quad->y[1] = top;
    quad->z[1] = 65535.0f;
    quad->y[3] = quad->y[2] = top + data->h * param->scale;
    quad->x[3] = left;
    quad->z[3] = quad->z[2] = 65535.0f;
    ((B3d2DDrawPrim *)quad)->unkE = (u8)param->prio - data->prio;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WINCMN_DrawFT4);

/* from ovl/sento/work/port/WINCMN_DrawGT4.c */
/* Sets up a textured gouraud window quad prim: tinted corner colours, texture-sized rectangle (upside down when the prim is flipped) and priority. */
void WINCMN_DrawGT4(WincmnGT4Param *param)
{
    WincmnGT4Data *data = param->data;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->primId);

    ((B3d2DDrawPrim *)quad)->unk8 |= 1;
    quad->colors[0].r = data->colors[0].r * param->bright / 255;
    quad->colors[1].r = data->colors[3].r * param->bright / 255;
    quad->colors[2].r = data->colors[2].r * param->bright / 255;
    quad->colors[3].r = data->colors[1].r * param->bright / 255;
    quad->colors[0].g = data->colors[0].g * param->bright / 255;
    quad->colors[1].g = data->colors[3].g * param->bright / 255;
    quad->colors[2].g = data->colors[2].g * param->bright / 255;
    quad->colors[3].g = data->colors[1].g * param->bright / 255;
    quad->colors[0].b = data->colors[0].b * param->bright / 255;
    quad->colors[1].b = data->colors[3].b * param->bright / 255;
    quad->colors[2].b = data->colors[2].b * param->bright / 255;
    quad->colors[3].b = data->colors[1].b * param->bright / 255;
    quad->colors[0].a = data->colors[0].a * param->alpha / 255;
    quad->colors[1].a = data->colors[3].a * param->alpha / 255;
    quad->colors[2].a = data->colors[2].a * param->alpha / 255;
    quad->colors[3].a = data->colors[1].a * param->alpha / 255;
    if (((B3d2DDrawPrim *)quad)->unk8 & 0x20) {
        f32 left;
        f32 top;

        quad->x[0] = left = (param->offX + data->x) * param->scale + param->x;
        quad->y[0] = top = (param->offY + data->y) * param->scale + param->y + param->tex->h * param->scale;
        quad->z[0] = 65535.0f;
        quad->x[2] = quad->x[1] = left + param->tex->w * param->scale;
        quad->y[1] = top;
        quad->z[1] = 65535.0f;
        quad->y[3] = quad->y[2] = (param->offY + data->y) * param->scale + param->y;
        quad->x[3] = left;
        quad->z[3] = quad->z[2] = 65535.0f;
        ((B3d2DDrawPrim *)quad)->unkE = (u8)param->prio - data->prio;
    } else {
        f32 left;
        f32 top;

        quad->x[0] = left = (param->offX + data->x) * param->scale + param->x;
        quad->y[0] = top = (param->offY + data->y) * param->scale + param->y;
        quad->z[0] = 65535.0f;
        quad->x[2] = quad->x[1] = left + param->tex->w * param->scale;
        quad->y[1] = top;
        quad->z[1] = 65535.0f;
        quad->y[3] = quad->y[2] = top + param->tex->h * param->scale;
        quad->x[3] = left;
        quad->z[3] = quad->z[2] = 65535.0f;
        ((B3d2DDrawPrim *)quad)->unkE = (u8)param->prio - data->prio;
    }
}

/* from ovl/sento/work/port/WINCMN_SetUVWH_NO.c */
/* Shows a number in a row of digit prims, lowest digit first; the unused prims are hidden. */
void WINCMN_SetUVWH_NO(WinNoUvwh *table, s32 prim, s32 value, s32 digits)
{
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 ketasu;
    s32 i;
    s32 digit;
    s32 rest;

    ketasu = WINCMN_GetKetasu(value);
    for (i = 0, rest = value; i < ketasu; i++, rest /= 10) {
        digit = rest % 10;
        p = B3D_Get2DDrawPrim(prim + i);
        uv = &table[digit];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
    }
    for (i = ketasu; i < digits; i++) {
        p = B3D_Get2DDrawPrim(prim + i);
        p->unk8 &= ~1;
    }
}

/* from ovl/sento/work/port/WINCMN_SetUVWH_NO_LeftShift.c */
/* Shows a number in a row of digit prims, right-aligned in the field; the leading prims are hidden. */
void WINCMN_SetUVWH_NO_LeftShift(WinNoUvwh *table, s32 prim, s32 value, s32 digits)
{
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 ketasu;
    s32 i;
    s32 digit;
    s32 rest;

    ketasu = WINCMN_GetKetasu(value);
    for (i = 0, rest = value; i < ketasu; i++, rest /= 10) {
        digit = rest % 10;
        p = B3D_Get2DDrawPrim(prim + (digits - ketasu) + i);
        uv = &table[digit];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
    }
    for (i = 0; i < digits - ketasu; i++) {
        p = B3D_Get2DDrawPrim(prim + i);
        p->unk8 &= ~1;
    }
}

/* from ovl/sento/work/port/WINCMN_CursorPosShusei1.c */
/* Clamps a list's scroll top and cursor line after the item count changed (one item per line). */
void WINCMN_CursorPosShusei1(s32 *top, s32 *cursor, s32 lines, s32 count)
{
    s32 pos = *top + *cursor;

    if (count == lines) {
        *top = 0;
        if (lines - 1 < pos) {
            *cursor = lines - 1;
        }
    } else if (count < *top + lines) {
        *top = count - lines;
        if (pos - *top < lines) {
            *cursor = pos - *top;
        } else {
            *cursor = lines - 1;
        }
    }
}

/* from ovl/sento/work/port/WINCMN_CursorPosShusei2.c */
/* Clamps a list's scroll top and cursor after the item count changed (two items per line). */
void WINCMN_CursorPosShusei2(s32 *top, s32 *cursor, s32 lines, s32 count)
{
    s32 pos = *top + *cursor;

    if (count == lines) {
        *top = 0;
        if (count * 2 - 1 < pos) {
            *cursor = count * 2 - 1;
        }
    } else if (count * 2 < *top + lines * 2) {
        *top = (count - lines) * 2;
        if (pos - *top < lines * 2) {
            *cursor = pos - *top;
        } else {
            *cursor = lines * 2 - 1;
        }
    }
}

/* from ovl/sento/work/port/WINCMN_SetMSStatus.c */
/* Reorders the 6 mobile suit slots: entries still present in the new list keep their order, new ones are appended. */
void WINCMN_SetMSStatus(s8 *slots, s8 *list)
{
    s8 result[6];
    s8 rest[6];
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 6; i++) {
        result[i] = -1;
        rest[i] = -1;
    }
    for (i = 0; i < 6; i++) {
        if (list[i] == -1) {
            break;
        }
        rest[i] = list[i];
    }
    count = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 6; j++) {
            if (rest[j] != -1 && rest[j] == slots[i]) {
                result[count++] = slots[i];
                rest[j] = -1;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (rest[i] != -1) {
            result[count++] = rest[i];
        }
    }
    for (i = 0; i < 6; i++) {
        slots[i] = result[i];
    }
}

/* from ovl/sento/work/port/WINCMN_SetCharaStatus.c */
/* Reorders the 4 character slots: entries still present in the new list keep their order, new ones are appended. */
void WINCMN_SetCharaStatus(s8 *slots, s8 *list)
{
    s8 result[4];
    s8 rest[4];
    s32 count;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        result[i] = -1;
        rest[i] = -1;
    }
    for (i = 0; i < 4; i++) {
        if (list[i] == -1) {
            break;
        }
        rest[i] = list[i];
    }
    count = 0;
    for (i = 0; i < 4; i++) {
        for (j = 0; j < 4; j++) {
            if (rest[j] != -1 && rest[j] == slots[i]) {
                result[count++] = slots[i];
                rest[j] = -1;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        if (rest[i] != -1) {
            result[count++] = rest[i];
        }
    }
    for (i = 0; i < 4; i++) {
        slots[i] = result[i];
    }
}

/* from ovl/sento/work/port/WIN_TitleScrollDrawInit.c */
/* Creates the prims of a window with a title bar and a scroll bar. */
void WIN_TitleScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_0058C290(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_0058C440(param->unk3C + 0x1E, param->unk10, param->unk14);
    func_0058C618(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 11;
    init.unk14 = D_005CA008;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sento/work/port/WIN_TitleDrawInit.c */
/* Creates the prims of a window with a title bar. */
void WIN_TitleDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_0058C290(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_0058C440(param->unk3C + 0x1E, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_005CA018;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sento/work/port/WIN_ScrollDrawInit.c */
/* Creates the prims of a window with a scroll bar. */
void WIN_ScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_0058C290(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_0058C618(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_005CA028;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sento/work/port/WIN_NormalDrawInit.c */
/* Creates the prims of a plain window frame. */
void WIN_NormalDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_0058C290(param->unk38, param->unk3C, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 5;
    init.unk14 = D_005CA020;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sento/work/port/WIN_TitleScrollDraw.c */
/* Updates the eleven prims of a title window with scroll bar and places (or hides) the scroll bar knob. */
void WIN_TitleScrollDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;
    B3d2DDrawPrim *prim;
    s32 knobHeight;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 11; typeNo++, i++, id++) {
        switch (D_005CA008[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
    if (param->unk30 == param->unk2C) {
        prim = B3D_Get2DDrawPrim(param->unk4 + 5);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(param->unk4 + 6);
        prim->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(param->unk4 + 7);
        prim->unk8 &= ~1;
    } else {
        prim = B3D_Get2DDrawPrim(param->unk4 + 7);
        knobHeight = (s16)((WincmnLinkF4 *)param->unk38)[6].h + 8;
        prim->unk34 = -((u16)((WincmnLinkF4 *)param->unk38)[6].y + -param->unk14 / 2 + (param->unk28 - knobHeight) * param->unk34 / (param->unk30 - param->unk2C));
    }
}

/* from ovl/sento/work/port/WIN_TitleDraw.c */
/* Updates the eight prims of a title window: position (centre of the window), brightness, alpha and priority. */
void WIN_TitleDraw(WinNormalParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    id = param->unk4;
    f4.bright = g4.bright = param->unk18;
    f4.unk1C = g4.scale = 1.0f;
    f4.alpha = g4.alpha = param->unk1C;
    f4.x = g4.x = param->unk8 + param->unk10 / 2;
    f4.y = g4.y = param->unkC + param->unk14 / 2;
    f4.prio = g4.prio = param->unk20;
    g4.offX = -param->unk10 / 2;
    g4.offY = -param->unk14 / 2;
    for (; i < 8; typeNo++, i++, id++) {
        switch (D_005CA018[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk38 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk3C + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        }
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WIN_ScrollDraw);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WIN_NormalDraw);

/* from ovl/sento/work/port/WIN_TitleScrollDispON_OFF.c */
/* Shows or hides the eleven draw prims of a title window with scroll bar. */
void WIN_TitleScrollDispON_OFF(WinNormalParam *param, s32 on)
{
    s32 id;
    s32 i;
    s32 typeNo;
    B3d2DDrawPrim *prim;

    typeNo = 0;
    i = 0;
    id = param->unk4;
    for (; i < 11; typeNo++, i++, id++) {
        switch (D_005CA008[typeNo]) {
        case 0:
            prim = B3D_Get2DDrawPrim(id);
            if (on) {
                prim->unk8 |= 1;
            } else {
                prim->unk8 &= ~1;
            }
            break;
        case 1:
            prim = B3D_Get2DDrawPrim(id);
            if (on) {
                prim->unk8 |= 1;
            } else {
                prim->unk8 &= ~1;
            }
            break;
        }
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", WIN_NormalDispON_OFF);

/* from ovl/sento/work/port/WIN_NormalDrawEnd.c */
/* Unlinks the five draw prims of a normal window. */
void WIN_NormalDrawEnd(WinNormalParam *param)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(param->unk4 + i);
    }
}

/* from ovl/sento/work/port/func_0058C290.c */
/* Fills the prim definitions of a plain window: gradient background and the four frame edges. */
void func_0058C290(WincmnLinkF4 *frame, WincmnLinkG4 *back, s32 width, s32 height)
{
    back->color[0].r = 0;
    back->color[0].g = 0x13;
    back->color[0].b = 0x2F;
    back->color[0].a = 0xCC;
    back->color[1].r = 0;
    back->color[1].g = 0x13;
    back->color[1].b = 0x2F;
    back->color[1].a = 0xCC;
    back->color[2].r = 0;
    back->color[2].g = 0x1B;
    back->color[2].b = 0x42;
    back->color[2].a = 0xCC;
    back->color[3].r = 0;
    back->color[3].g = 0x1B;
    back->color[3].b = 0x42;
    back->color[3].a = 0xCC;
    back->x = 0;
    back->y = 0;
    back->w = width;
    back->h = height;
    back->unk18 = 0;
    back->unk1A = 0x4904;
    back->unk1C = 1;
    back->unk1D = 3;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = 0;
    frame->y = 0;
    frame->w = 2;
    frame->h = height;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
    frame++;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = width - 2;
    frame->y = 0;
    frame->w = 2;
    frame->h = height;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
    frame++;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = 2;
    frame->y = 0;
    frame->w = width - 4;
    frame->h = 2;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
    frame++;

    frame->color.r = 0xC;
    frame->color.g = 0x21;
    frame->color.b = 0x59;
    frame->color.a = 0xE6;
    frame->x = 2;
    frame->y = height - 2;
    frame->w = width - 4;
    frame->h = 2;
    frame->unkC = -1;
    frame->unkE = 0x900;
    frame->unk10 = 1;
    frame->unk11 = 3;
}

/* from ovl/sento/work/port/func_0058C440.c */
/* Fills the prim definitions of a window title bar: the gradient bar and its upper and lower trim. */
void func_0058C440(WincmnLinkG4 *bar, s32 width, s32 height)
{
    bar->color[0].r = 0x27;
    bar->color[0].g = 0x44;
    bar->color[0].b = 0xA3;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 0x27;
    bar->color[1].g = 0x44;
    bar->color[1].b = 0xA3;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 0x4A;
    bar->color[2].g = 0x94;
    bar->color[2].b = 0xC6;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 0x4A;
    bar->color[3].g = 0x94;
    bar->color[3].b = 0xC6;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = 6;
    bar->w = width - 12;
    bar->h = 0x16;
    bar->unk18 = -1;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
    bar++;

    bar->color[0].r = 5;
    bar->color[0].g = 0x3D;
    bar->color[0].b = 0x86;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 5;
    bar->color[1].g = 0x3D;
    bar->color[1].b = 0x86;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 6;
    bar->color[2].g = 0x73;
    bar->color[2].b = 0xC1;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 6;
    bar->color[3].g = 0x73;
    bar->color[3].b = 0xC1;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = 8;
    bar->w = width - 12;
    bar->h = 0x12;
    bar->unk18 = -2;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
    bar++;

    bar->color[0].r = 5;
    bar->color[0].g = 0x3D;
    bar->color[0].b = 0x86;
    bar->color[0].a = 0xFF;
    bar->color[1].r = 5;
    bar->color[1].g = 0x3D;
    bar->color[1].b = 0x86;
    bar->color[1].a = 0xFF;
    bar->color[2].r = 6;
    bar->color[2].g = 0x73;
    bar->color[2].b = 0xC1;
    bar->color[2].a = 0xFF;
    bar->color[3].r = 6;
    bar->color[3].g = 0x73;
    bar->color[3].b = 0xC1;
    bar->color[3].a = 0xFF;
    bar->x = 6;
    bar->y = height - 10;
    bar->w = width - 12;
    bar->h = 4;
    bar->unk18 = -2;
    bar->unk1A = 0x4904;
    bar->unk1C = 1;
    bar->unk1D = 3;
}

/* from ovl/sento/work/port/func_0058C618.c */
/* Fills the prim definitions of a window scroll bar: frame, trough and the thumb sized by shown/total. */
void func_0058C618(WincmnLinkF4 *part, s32 y, s32 height, s32 shown, s32 total, s32 width)
{
    part->color.r = 0x82;
    part->color.g = 0x8C;
    part->color.b = 0x91;
    part->color.a = 0xFF;
    part->x = width - 16;
    part->y = y;
    part->w = 12;
    part->h = height;
    part->unkC = -1;
    part->unkE = 0x100;
    part->unk10 = 1;
    part->unk11 = 3;
    part++;

    part->color.r = 5;
    part->color.g = 5;
    part->color.b = 5;
    part->color.a = 0xFF;
    part->x = width - 14;
    part->y = y + 2;
    part->w = 8;
    part->h = height - 4;
    part->unkC = -2;
    part->unkE = 0x900;
    part->unk10 = 1;
    part->unk11 = 3;
    part++;

    part->color.r = 0x82;
    part->color.g = 0x8C;
    part->color.b = 0x91;
    part->color.a = 0xFF;
    part->x = width - 12;
    part->y = y + 4;
    part->w = 4;
    part->h = (height - 8) * shown / total;
    part->unkC = -3;
    part->unkE = 0x900;
    part->unk10 = 1;
    part->unk11 = 3;
}

/* from ovl/sento/work/port/WIN_DrawInit.c */
/* Creates the 2D prims of a window from its part list (flat, gouraud, textured, gouraud textured), on the window's camera. */
void WIN_DrawInit(WinDrawInitParam *param)
{
    s32 oldCamera;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 gt4Count;
    s32 ft4Count;
    s32 g4Count;
    s32 f4Count;
    WincmnLinkFT4 *ft4;
    WincmnLinkGT4 *gt4;

    typeNo = 0;
    gt4Count = 0;
    ft4Count = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    oldCamera = win_camH;
    win_camH = param->unk0;
    id = param->unk4;
    for (; i < param->unk10; i++, typeNo++, id++) {
        switch (param->unk14[typeNo]) {
        case 0:
            WINCMN_drawLinkF4((WincmnLinkF4 *)param->unk1C + f4Count, id, -param->unk8 / 2, -param->unkC / 2);
            f4Count++;
            break;
        case 1:
            WINCMN_drawLinkG4((WincmnLinkG4 *)param->unk20 + g4Count, id);
            g4Count++;
            break;
        case 2:
            ft4 = (WincmnLinkFT4 *)param->unk24 + ft4Count;
            WINCMN_drawLinkFT4((WincmnTexRect *)param->unk18 + ft4->unk4, ft4, id, -param->unk8 / 2, -param->unkC / 2);
            ft4Count++;
            break;
        case 3:
            gt4 = (WincmnLinkGT4 *)param->unk28 + gt4Count;
            WINCMN_drawLinkGT4((WincmnTexRect *)param->unk18 + *(s16 *)&gt4->pad10[0], gt4, id);
            gt4Count++;
            break;
        }
    }
    win_camH = oldCamera;
}

/* from ovl/sento/work/port/WIN_Draw.c */
/* Updates the 2D prims of a window from its part list: position (centre of the window), brightness, alpha and priority. */
void WIN_Draw(WinDrawParam *param)
{
    WincmnF4Param f4;
    WincmnG4Param g4;
    WincmnFT4Param ft4;
    WincmnGT4Param gt4;
    s32 id;
    s32 i;
    s32 typeNo;
    s32 gt4Count;
    s32 ft4Count;
    s32 g4Count;
    s32 f4Count;

    typeNo = 0;
    gt4Count = 0;
    ft4Count = 0;
    g4Count = 0;
    f4Count = 0;
    i = 0;
    f4.unk1C = ft4.unk1C = g4.scale = gt4.scale = 1.0f;
    f4.bright = ft4.bright = g4.bright = gt4.bright = param->unk18;
    f4.alpha = ft4.alpha = g4.alpha = gt4.alpha = param->unk1C;
    f4.prio = ft4.prio = g4.prio = gt4.prio = param->unk20;
    f4.x = ft4.x = g4.x = gt4.x = param->unk8 + param->unk10 / 2;
    f4.y = ft4.y = g4.y = gt4.y = param->unkC + param->unk14 / 2;
    g4.offX = gt4.offX = -param->unk10 / 2;
    g4.offY = gt4.offY = -param->unk14 / 2;
    id = param->unk0;
    for (; i < param->unk4; i++, typeNo++, id++) {
        switch (param->unk38[typeNo]) {
        case 0:
            f4.primId = id;
            f4.data = (WincmnF4Data *)param->unk24 + f4Count;
            WINCMN_DrawF4(&f4);
            f4Count++;
            break;
        case 1:
            g4.primId = id;
            g4.data = (WincmnG4Data *)param->unk28 + g4Count;
            WINCMN_DrawG4(&g4);
            g4Count++;
            break;
        case 2:
            ft4.primId = id;
            ft4.data = (WincmnFT4Data *)param->unk2C + ft4Count;
            WINCMN_DrawFT4(&ft4);
            ft4Count++;
            break;
        case 3:
            gt4.primId = id;
            gt4.data = (WincmnGT4Data *)param->unk30 + gt4Count;
            gt4.tex = (WincmnGT4Tex *)param->unk34 + gt4.data->texNo;
            WINCMN_DrawGT4(&gt4);
            gt4Count++;
            break;
        }
    }
}

/* from ovl/sento/work/port/WIN_PadNyuryoku1.c */
/* Pad input of a one-column scrolling menu: moves the cursor/scroll position (up/down, page keys), plays the move sound and returns the pressed button code (-1 = none). */
s32 WIN_PadNyuryoku1(WinPadWork *pad)
{
    s32 ret;
    s32 maxScroll;

    ret = -1;
    if (sys_padRepeat[0] & 0x1000) {
        if (pad->cursor == 1) {
            if (pad->unk6 == 0) {
                pad->cursor--;
            } else {
                pad->unk6--;
            }
        } else if (pad->cursor == 0) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    pad->cursor = pad->unk0 - 1;
                    pad->unk6 = pad->unk2 - pad->unk0;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                }
            } else {
                pad->unk6--;
            }
        } else {
            pad->cursor--;
        }
    } else if (sys_padRepeat[0] & 0x4000) {
        if (pad->unk0 - 2 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll != pad->unk6) {
                pad->unk6++;
            } else {
                pad->cursor++;
            }
        } else if (pad->unk0 - 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll == pad->unk6) {
                if (sys_padTrig[0] & 0x4000) {
                    pad->cursor = 0;
                    pad->unk6 = 0;
                }
            } else {
                pad->unk6++;
            }
        } else {
            pad->cursor++;
        }
    } else if (sys_padTrig[0] & 1) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == 0) {
                pad->cursor = 0;
            } else {
                pad->unk6 -= pad->unk0;
                if (pad->unk6 < 0) {
                    pad->unk6 = 0;
                }
            }
        }
    } else if (sys_padTrig[0] & 2) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == pad->unk2 - pad->unk0) {
                pad->cursor = pad->unk0 - 1;
            } else {
                pad->unk6 += pad->unk0;
                if (pad->unk6 > pad->unk2 - pad->unk0) {
                    pad->unk6 = pad->unk2 - pad->unk0;
                }
            }
        }
    }
    if (sys_padTrig[0] & 0x20) {
        ret = 2;
    } else if (sys_padTrig[0] & 0x40) {
        ret = 1;
    } else if (sys_padTrig[0] & 0x10) {
        ret = 3;
    } else if (sys_padTrig[0] & 8) {
        ret = 6;
    } else if (sys_padTrig[0] & 4) {
        ret = 5;
    } else if (sys_padTrig[0] & 2) {
        ret = 8;
    } else if (sys_padTrig[0] & 1) {
        ret = 7;
    }
    if (pad->unk8 != pad->cursor || pad->unk4 != pad->unk6) {
        SNDDRV_StartSound(0xFC);
    }
    pad->unk8 = pad->cursor;
    pad->unk4 = pad->unk6;
    return ret;
}

/* from ovl/sento/work/port/WIN_PadNyuryoku2.c */
/* Pad input of a two-column scrolling menu: moves the cursor/scroll position (d-pad, page keys), plays the move sound and returns the pressed button code (-1 = none). */
s32 WIN_PadNyuryoku2(WinPadWork *pad)
{
    s32 ret;
    s32 maxScroll;
    s32 lastPage;

    ret = -1;
    if (sys_padRepeat[0] & 0x1000) {
        if (pad->cursor == 2 || pad->cursor == 3) {
            if (pad->unk6 == 0) {
                pad->cursor -= 2;
            } else {
                pad->unk6 -= 2;
            }
        } else if (pad->cursor < 2) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x1000) {
                    pad->unk6 = (pad->unk2 - pad->unk0) * 2;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                    pad->cursor = (pad->cursor + pad->unk0 * 2 - 2) % (pad->unk0 * 2);
                }
            } else {
                pad->unk6 -= 2;
            }
        } else {
            pad->cursor -= 2;
        }
    } else if (sys_padRepeat[0] & 0x4000) {
        if ((pad->unk0 - 2) * 2 == pad->cursor || (pad->unk0 - 2) * 2 + 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                pad->cursor += 2;
            } else {
                pad->unk6 += 2;
            }
        } else if ((pad->unk0 - 1) * 2 == pad->cursor || (pad->unk0 - 1) * 2 + 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                if (sys_padTrig[0] & 0x4000) {
                    pad->unk6 = 0;
                    pad->cursor &= 1;
                }
            } else {
                pad->unk6 += 2;
            }
        } else {
            pad->cursor += 2;
        }
    } else if (sys_padRepeat[0] & 0x8000) {
        if (pad->cursor == 0) {
            if (pad->unk6 == 0) {
                if (sys_padTrig[0] & 0x8000) {
                    pad->unk6 = (pad->unk2 - pad->unk0) * 2;
                    if (pad->unk6 < 0) {
                        pad->unk6 = 0;
                    }
                    pad->cursor = pad->unk0 * 2 - 1;
                }
            } else {
                pad->cursor = 1;
                pad->unk6 -= 2;
            }
        } else if (pad->cursor == 2) {
            if (pad->unk6 != 0) {
                pad->unk6 -= 2;
                pad->cursor++;
            } else {
                pad->cursor--;
            }
        } else {
            pad->cursor--;
        }
    } else if (sys_padRepeat[0] & 0x2000) {
        if (pad->unk0 * 2 - 1 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 == pad->unk6) {
                if (sys_padTrig[0] & 0x2000) {
                    pad->unk6 = 0;
                    pad->cursor = 0;
                }
            } else {
                pad->unk6 += 2;
                pad->cursor--;
            }
        } else if (pad->unk0 * 2 - 3 == pad->cursor) {
            maxScroll = pad->unk2 - pad->unk0;
            if (maxScroll < 0) {
                maxScroll = 0;
            }
            if (maxScroll * 2 != pad->unk6) {
                pad->unk6 += 2;
                pad->cursor--;
            } else {
                pad->cursor++;
            }
        } else {
            pad->cursor++;
        }
    } else if (sys_padTrig[0] & 1) {
        if (pad->unk2 >= pad->unk0) {
            if (pad->unk6 == 0) {
                pad->cursor = 0;
            } else {
                pad->unk6 -= pad->unk0 * 2;
                if (pad->unk6 < 0) {
                    pad->unk6 = 0;
                }
            }
        }
    } else if (sys_padTrig[0] & 2) {
        if (pad->unk2 >= pad->unk0) {
            lastPage = (pad->unk2 - pad->unk0) * 2;
            if (pad->unk6 == lastPage) {
                pad->cursor = pad->unk0 * 2 - 1;
            } else {
                pad->unk6 += pad->unk0 * 2;
                if (pad->unk6 > lastPage) {
                    pad->unk6 = lastPage;
                }
            }
        }
    } else if (sys_padTrig[0] & 0x20) {
        ret = 2;
    } else if (sys_padTrig[0] & 0x40) {
        ret = 1;
    } else if (sys_padTrig[0] & 0x10) {
        ret = 3;
    } else if (sys_padTrig[0] & 8) {
        ret = 6;
    } else if (sys_padTrig[0] & 4) {
        ret = 5;
    } else if (sys_padTrig[0] & 2) {
        ret = 8;
    } else if (sys_padTrig[0] & 1) {
        ret = 7;
    }
    if (pad->unk8 != pad->cursor || pad->unk4 != pad->unk6) {
        SNDDRV_StartSound(0xFC);
    }
    pad->unk8 = pad->cursor;
    pad->unk4 = pad->unk6;
    return ret;
}

/* from ovl/sento/work/port/WIN_DrawCursor1.c */
/* Places the list cursor bar on the selected line and pulses its corner colours with the 64-frame cursor animation. */
void WIN_DrawCursor1(WinCursorParam *param)
{
    WinG4Def *def = (WinG4Def *)param->unk24;
    u8 alpha = param->alpha;
    s32 top = param->y + def->y + param->cursor * param->lineHeight;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->prim);

    quad->y[1] = quad->y[0] = top;
    quad->y[3] = quad->y[2] = top + def->h;
    if (param->anim < 32) {
        quad->colors[0].r = def->colors[0].r * param->anim / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * param->anim / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * param->anim / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * param->anim / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * param->anim / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * param->anim / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * param->anim / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * param->anim / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * param->anim / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * param->anim / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * param->anim / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * param->anim / 32 * alpha / 255;
    } else {
        quad->colors[0].r = def->colors[0].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * (64 - param->anim) / 32 * alpha / 255;
    }
}

/* from ovl/sento/work/port/WIN_DrawCursor2.c */
/* Places the cursor of a two-column list on the selected cell and pulses its corner colours with the 64-frame cursor animation. */
void WIN_DrawCursor2(WinCursorParam *param)
{
    WinG4Def *def = (WinG4Def *)param->unk24;
    s32 left = param->x + def->x + (param->cursor & 1) * (def->w + 8);
    s32 top = param->y + def->y + param->cursor / 2 * param->lineHeight;
    u8 alpha = param->alpha;
    B3d2DDrawQuad *quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(param->prim);

    quad->x[0] = left;
    quad->y[0] = top;
    quad->x[1] = left + def->w;
    quad->y[1] = top;
    quad->x[2] = quad->x[1];
    quad->y[2] = top + def->h;
    quad->x[3] = left;
    quad->y[3] = quad->y[2];
    if (param->anim < 32) {
        quad->colors[0].r = def->colors[0].r * param->anim / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * param->anim / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * param->anim / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * param->anim / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * param->anim / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * param->anim / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * param->anim / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * param->anim / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * param->anim / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * param->anim / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * param->anim / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * param->anim / 32 * alpha / 255;
    } else {
        quad->colors[0].r = def->colors[0].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].r = def->colors[3].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].r = def->colors[2].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].r = def->colors[1].r * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].g = def->colors[0].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].g = def->colors[3].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].g = def->colors[2].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].g = def->colors[1].g * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[0].b = def->colors[0].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[1].b = def->colors[3].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[2].b = def->colors[2].b * (64 - param->anim) / 32 * alpha / 255;
        quad->colors[3].b = def->colors[1].b * (64 - param->anim) / 32 * alpha / 255;
    }
}

/* from ovl/sento/work/port/WIN_CursorAnim.c */
/* Fades the cursor quad's four corner colours in and out over a 64-frame cycle, scaled by alpha. */
void WIN_CursorAnim(s32 primId, B3dRGBA *colors, s32 frame, s32 alpha)
{
    WinQuadPrim *quad = (WinQuadPrim *)B3D_Get2DDrawPrim(primId);

    if (frame < 0x20) {
        quad->color[0].r = colors[0].r * frame / 32 * alpha / 255;
        quad->color[1].r = colors[3].r * frame / 32 * alpha / 255;
        quad->color[2].r = colors[2].r * frame / 32 * alpha / 255;
        quad->color[3].r = colors[1].r * frame / 32 * alpha / 255;
        quad->color[0].g = colors[0].g * frame / 32 * alpha / 255;
        quad->color[1].g = colors[3].g * frame / 32 * alpha / 255;
        quad->color[2].g = colors[2].g * frame / 32 * alpha / 255;
        quad->color[3].g = colors[1].g * frame / 32 * alpha / 255;
        quad->color[0].b = colors[0].b * frame / 32 * alpha / 255;
        quad->color[1].b = colors[3].b * frame / 32 * alpha / 255;
        quad->color[2].b = colors[2].b * frame / 32 * alpha / 255;
        quad->color[3].b = colors[1].b * frame / 32 * alpha / 255;
    } else {
        quad->color[0].r = colors[0].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[1].r = colors[3].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[2].r = colors[2].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[3].r = colors[1].r * (0x40 - frame) / 32 * alpha / 255;
        quad->color[0].g = colors[0].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[1].g = colors[3].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[2].g = colors[2].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[3].g = colors[1].g * (0x40 - frame) / 32 * alpha / 255;
        quad->color[0].b = colors[0].b * (0x40 - frame) / 32 * alpha / 255;
        quad->color[1].b = colors[3].b * (0x40 - frame) / 32 * alpha / 255;
        quad->color[2].b = colors[2].b * (0x40 - frame) / 32 * alpha / 255;
        quad->color[3].b = colors[1].b * (0x40 - frame) / 32 * alpha / 255;
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __do_global_dtors);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __do_global_ctors);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __main);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __pack_d);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __unpack_d);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0058E580);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dpadd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dpsub);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dpmul);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dpdiv);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __fpcmp_parts_d);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dpcmp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", litodp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dptoli);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dptoul);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __negdf2);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __make_dp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", dptofp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __pack_f);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __unpack_f);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0058F248);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fpadd);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fpsub);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fpmul);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fpdiv);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __fpcmp_parts_f);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fpcmp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", sitofp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fptosi);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fptoui);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __negsf2);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __make_fp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", fptodp);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", __muldi3);
