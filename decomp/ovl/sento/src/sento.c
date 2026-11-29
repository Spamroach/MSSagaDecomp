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

/* from ovl/sento/work/q0001/Naibu_ItemZogen.c */
/* Adds num (may be negative) to the owned count of an item (99 at most) and keeps the item list in step: a new item goes into the first free slot, an item that runs out is taken out and the list closed up. */
void Naibu_ItemZogen(s32 itemArg, s32 num)
{
    u16 itemNo = itemArg;
    s32 i;
    s32 j;
    s32 total;
    u16 empty;

    if (GLB_ITEM_BOX->count[itemNo] <= 0) {
        if (num >= 0) {
            GLB_ITEM_BOX->count[itemNo] = num;
            for (i = 0; i < 983; i++) {
                if (GLB_ITEM_BOX->id[i] == 0xFFFF) {
                    GLB_ITEM_BOX->id[i] = itemNo;
                    break;
                }
            }
        }
    } else {
        total = GLB_ITEM_BOX->count[itemNo] + num;
        if (total >= 100) {
            GLB_ITEM_BOX->count[itemNo] = 99;
        } else if (total <= 0) {
            GLB_ITEM_BOX->count[itemNo] = 0;
            for (i = 0; i < 983; i++) {
                if (GLB_ITEM_BOX->id[i] == itemNo) {
                    for (j = i; j < 982 && GLB_ITEM_BOX->id[j] != 0xFFFF; j++) {
                        GLB_ITEM_BOX->id[j] = GLB_ITEM_BOX->id[j + 1];
                    }
                    /* The marker is assigned twice in a row: the dead first store keeps the loop
                       optimizer from sharing its register with the loop test's 0xFFFF. */
                    empty = 0;
                    empty = 0xFFFF;
                    GLB_ITEM_BOX->id[j] = empty;
                }
            }
        } else {
            GLB_ITEM_BOX->count[itemNo] = total;
        }
    }
}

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

/* from ovl/sento/work/q0001/Naibu_ItemUse.c */
/* Applies the effect of a consumable item to a unit (0xFE = all enemies, 0xFF = all party members): HP/TP recovery, revival, status cures and inflictions. */
void Naibu_ItemUse(u16 itemNo, u8 unitNo)
{
    s32 i;
    s32 side;
    s32 start;
    u8 kind;
    s32 end;
    s32 *flags;

    if (GLB_DATA->unk22FC[itemNo].unk1F != 0) {
        return;
    }
    kind = GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk0;
    if (kind == 1) {
        func_0((s16)itemNo, unitNo);
        return;
    }
    if (kind == 2) {
        return;
    }
    if (kind == 3) {
        return;
    }
    if (kind == 0) {
        switch (itemNo) {
        case 0x354:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_HpZogen(unitNo, 150);
            }
            break;
        case 0x355:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_HpZogen(unitNo, 500);
            }
            break;
        case 0x356:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_HpZogen(unitNo, 9999);
            }
            break;
        case 0x357:
            if (unitNo == 0xFE) {
                start = 6;
                end = 5;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_HpZogen(unitNo, 500);
                }
            }
            break;
        case 0x358:
            if (unitNo == 0xFE) {
                start = 6;
                end = 5;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_HpZogen(unitNo, 1000);
                }
            }
            break;
        case 0x359:
            if (unitNo == 0xFE) {
                start = 6;
                end = 5;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_HpZogen(unitNo, 9999);
                }
            }
            break;
        case 0x35A:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFBF;
            Naibu_HpZogen(unitNo, 50);
            break;
        case 0x35B:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFBF;
            Naibu_HpZogen(unitNo, 500);
            break;
        case 0x35C:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFBF;
            Naibu_HpZogen(unitNo, 9999);
            break;
        case 0x35D:
            side = TekiMikataHantei(unitNo);
            if (side == 1) {
                flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[unitNo]].unk8;
            } else if (side == 2) {
                flags = &GLB_DATA->unk12F60[unitNo - 6].unkC;
            } else {
                for (;;) {
                }
            }
            *flags &= 0xFFFFFFFE;
            break;
        case 0x360:
        case 0x361:
            if (unitNo == 0xFE) {
                start = 6;
                end = 11;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                Naibu_SetMsJyotaiKaijyo(unitNo, 0);
                Naibu_SetMsJyotaiKaijyo(unitNo, 2);
                Naibu_SetMsJyotaiKaijyo(unitNo, 4);
                break;
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_SetMsJyotaiKaijyo(unitNo, 0);
                    Naibu_SetMsJyotaiKaijyo(unitNo, 2);
                    Naibu_SetMsJyotaiKaijyo(unitNo, 4);
                }
            }
            break;
        case 0x36D:
            Naibu_SetCharJyotaiKaijyo(unitNo, 4);
            Naibu_SetCharJyotaiKaijyo(unitNo, 5);
            break;
        case 0x36E:
            Naibu_SetCharJyotaiKaijyo(unitNo, 10);
            break;
        case 0x36F:
            if (unitNo == 0xFE) {
                start = 6;
                end = 11;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                unitNo = i;
                if (TekiMikataHantei(unitNo) != -1) {
                    Naibu_SetCharJyotaiKaijyo(unitNo, 0);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 1);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 2);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 5);
                    Naibu_SetCharJyotaiKaijyo(unitNo, 4);
                }
            }
            break;
        case 0x370:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_TpZogen(unitNo, 30);
            }
            break;
        case 0x371:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_TpZogen(unitNo, 100);
            }
            break;
        case 0x372:
            if (TekiMikataHantei(unitNo) != -1) {
                Naibu_TpZogen(unitNo, 9999);
            }
            break;
        case 0x35E:
            Naibu_SetMsJyotaiKaijyo(unitNo, 0);
            break;
        case 0x35F:
            Naibu_SetMsJyotaiKaijyo(unitNo, 2);
            break;
        case 0x362:
            Naibu_SetMsJyotaiIjyo(unitNo, 9);
            break;
        case 0x363:
            Naibu_SetMsJyotaiIjyo(unitNo, 13);
            break;
        case 0x364:
            Naibu_SetMsJyotaiIjyo(unitNo, 17);
            break;
        case 0x365:
            Naibu_SetMsJyotaiIjyo(unitNo, 7);
            break;
        case 0x366:
            Naibu_SetMsJyotaiIjyo(unitNo, 11);
            break;
        case 0x367:
            Naibu_SetMsJyotaiIjyo(unitNo, 15);
            break;
        case 0x368:
            func_0051BDA0(unitNo, 3);
            break;
        case 0x369:
            func_0051BDA0(unitNo, 10);
            break;
        case 0x36A:
            if (unitNo == 0xFE) {
                start = 6;
                end = 11;
            } else if (unitNo == 0xFF) {
                start = 0;
                end = 6;
            } else {
                for (;;) {
                }
            }
            for (i = start; i < end; i++) {
                if (TekiMikataHantei(i) != -1) {
                    func_0051BDA0(unitNo, 10);
                }
            }
            break;
        case 0x36B:
            Naibu_SetCharJyotaiKaijyo(unitNo, 2);
            break;
        case 0x36C:
            Naibu_SetCharJyotaiKaijyo(unitNo, 0);
            Naibu_SetCharJyotaiKaijyo(unitNo, 1);
            break;
        case 0x373:
            GLB_DATA->unk22463[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unitNo].unk0].unk2] = 1;
            break;
        case 0x374:
            break;
        }
    }
}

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

/* from ovl/sento/work/q0001/Naibu_CharJyotaiChk.c */
/* Returns 1 if the unit's pilot has the given status ailment (10 = any ailment), 0 if not, -1 for an invalid unit. */
s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai)
{
    s8 list[6];
    s32 count;
    s32 i;

    count = Naibu_GetCharJyotaiIjyo(no, list);
    if (count == -1) {
        return -1;
    }
    if (jyotai == 10) {
        return count > 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/q0002/Naibu_SetMsJyotaiIjyo.c */
/* Gives the unit's MS a status ailment: returns 1 if it was set, 2 if the unit already has it (or a stronger one), 3 if the MS is immune, -1 for an invalid unit or ailment. */
s32 Naibu_SetMsJyotaiIjyo(u8 no, s8 jyotai)
{
    s8 list[6];
    s32 count;
    s32 i;
    s32 side;
    s32 *flags;

    count = Naibu_GetMsJyotaiIjyo(no, list);
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 2;
        }
    }
    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk8;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[no - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 2) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 1) != 0) {
            return 3;
        }
        *flags |= 1;
        return 1;
    case 1:
        if (Naibu_GetMsTokushu(no, 1) != 0) {
            return 2;
        }
        if (*flags & 2) {
            return 2;
        }
        *flags = (*flags & 0xFFFFFFFE) | 2;
        return 1;
    case 6:
        if (*flags & 0x40) {
            return 2;
        }
        *flags = 0x40;
        if (side == 1) {
            GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6 &= 0x30;
        } else {
            GLB_DATA->unk12F60[no - 6].unkA &= 0x30;
        }
        return 1;
    default:
        if (GLB_DATA->unk225AD == 5) {
            return SentoNaibu_SetMsJyotaiIjyo(no, jyotai);
        }
        return -1;
    }
}

/* from ovl/sento/work/port/Naibu_SetMsJyotaiFukusu.c */
/* Gives the unit's MS every status ailment of a -1 terminated list (at most 6). */
void Naibu_SetMsJyotaiFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiIjyo(no, list[i]);
    }
}

/* from ovl/sento/work/q0002/Naibu_SetCharJyotaiIjyo.c */
/* Gives the unit's pilot a status ailment (4 escalates to 5 when already present): returns 1 if it was set, 2 if the pilot already has it, 3 if immune, -1 for an invalid unit or ailment. */
s32 Naibu_SetCharJyotaiIjyo(u8 no, s8 jyotai)
{
    s8 list[4];
    s32 count;
    s32 i;
    s32 side;
    u16 *flags;

    count = Naibu_GetCharJyotaiIjyo(no, list);
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 2;
        }
    }
    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[no - 6].unkA;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 4:
        if (Naibu_GetMsTokushu(no, 9) != 0) {
            return 3;
        }
        if (*flags & 0x10) {
            *flags = (*flags & 0xFFEF) | 0x20;
        } else {
            if (*flags & 0x20) {
                return 2;
            }
            *flags |= 0x10;
        }
        return 1;
    case 5:
        if (*flags & 0x20) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 9) != 0) {
            return 3;
        }
        *flags = (*flags & 0xFFEF) | 0x20;
        return 1;
    default:
        if (GLB_DATA->unk225AD == 5) {
            return SentoNaibu_SetCharJyotaiIjyo(no, jyotai);
        }
        return -1;
    }
}

/* from ovl/sento/work/q0002/Naibu_SetCharJyotaiFukusu.c */
/* Gives the unit's pilot every status ailment of a -1 terminated list (at most 4). */
void Naibu_SetCharJyotaiFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 4 && list[i] != -1; i++) {
        Naibu_SetCharJyotaiIjyo(no, list[i]);
    }
}

/* from ovl/sento/work/q0002/Naibu_SetMsJyotaiKaijyo.c */
/* Cures one MS status ailment of a party member or enemy (22 = all of them); returns 1 if something was cured, 0 if not, -1 for an invalid unit or ailment. */
s32 Naibu_SetMsJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    s32 *flags;
    s32 bit;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[id - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 1) {
            *flags &= 0xFFFFFFFE;
            return 1;
        }
        return 0;
    case 6:
        if (*flags & 0x40) {
            *flags &= 0xFFFFFFBF;
            return 1;
        }
        return 0;
    case 22:
        if (*flags == 0) {
            return 0;
        }
        bit = 1;
        if (*flags & 0x40) {
            Naibu_HpZogen(id, 1);
        }
        for (i = 0; i < 19; i++) {
            if (GLB_DATA->unk225AD == 5) {
                SentoNaibu_DelMsTurn(id, jyotai);
            }
            *flags &= ~bit;
            bit <<= 1;
        }
        return 1;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
        if (GLB_DATA->unk225AD == 5) {
            return SentoNaibu_SetMsJyotaiKaijyo(id, jyotai);
        }
        return -1;
    }
    return -1;
}

/* from ovl/sento/work/q0002/Naibu_SetMsKaijyoFukusu.c */
/* Cures every MS status ailment of the unit that is in a -1 terminated list (at most 6). */
void Naibu_SetMsKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiKaijyo(no, list[i]);
    }
}

/* from ovl/sento/work/q0002/Naibu_SetCharJyotaiKaijyo.c */
/* Cures a pilot status ailment of a party member or enemy (10 = all, 4 and 5 = the two stages of one ailment); returns 1 if something was cured, 0 if not, -1 for an invalid unit. */
s32 Naibu_SetCharJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    u16 *flags;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[id - 6].unkA;
    } else {
        return -1;
    }
    if (jyotai == 10) {
        if (*flags != 0) {
            *flags = 0;
            if (GLB_DATA->unk225AD == 5) {
                SentoNaibu_DelCharTurn(id, 10);
                return 1;
            }
        }
    } else if (jyotai == 4) {
        if (*flags & 0x10) {
            *flags &= ~0x10;
            return 1;
        }
    } else if (jyotai == 5) {
        if (*flags & 0x20) {
            *flags &= ~0x20;
            *flags |= 0x10;
            return 1;
        }
    } else if (GLB_DATA->unk225AD == 5) {
        return SentoNaibu_SetCharJyotaiKaijyo(id, jyotai);
    }
    return 0;
}

/* from ovl/sento/work/q0002/Naibu_SetCharKaijyoFukusu.c */
/* Cures every pilot status ailment of the unit that is in a -1 terminated list (at most 4). */
void Naibu_SetCharKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 4 && list[i] != -1; i++) {
        Naibu_SetCharJyotaiKaijyo(no, list[i]);
    }
}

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

/* from ovl/sento/work/q0002/Naibu_GetMsShageki.c */
/* Returns the shooting attack value of the MS of a party member or of an enemy MS (-1 for an invalid unit). */
s32 Naibu_GetMsShageki(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 shageki;

    if (side == 1) {
        shageki = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[2];
    } else if (side == 2) {
        shageki = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[1];
    } else {
        return -1;
    }
    return shageki;
}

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

/* from ovl/sento/work/q0003/Naibu_GetMsSpeed.c */
/* Returns the speed value of the MS of a party member or of an enemy MS (-1 for an invalid unit). */
s32 Naibu_GetMsSpeed(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 speed;

    if (side == 1) {
        speed = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[4];
    } else if (side == 2) {
        speed = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[3];
    } else {
        return -1;
    }
    return speed;
}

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

/* from ovl/sento/work/q0003/Naibu_GetCharShageki.c */
/* Returns the shooting skill of a party member or enemy pilot, reduced by the first weakening status found (-1 for an invalid unit). */
s32 Naibu_GetCharShageki(u8 id)
{
    s8 list[16];
    s8 side;
    s16 shageki;
    s32 count;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        shageki = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk14[2];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else if (side == 2) {
        shageki = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk4].unk10[2];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else {
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            shageki -= shageki / 2;
            break;
        }
        if (list[i] == 4) {
            shageki -= shageki * 30 / 100;
            break;
        }
    }
    return shageki;
}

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

/* from ovl/sento/work/q0003/ComonNaibu_SetKakutokuExp.c */
/* Adds the gained experience to every joined character (not to party members flagged 0x40), capped at 5000000, then applies the level-ups: stat growth and the skill or technique learned at each new level. */
void ComonNaibu_SetKakutokuExp(s32 exp)
{
    s32 i;
    s32 bit;
    s32 idx;
    s32 slot;
    s32 skill;
    GlbRec1880 *chara;

    for (i = 0, bit = 1; i < 11; i++, bit <<= 1) {
        if (!(bit & (s16)GLB_DATA->unk22D24) && i != 0) {
            continue;
        }
        idx = GetPartyMemberIdx(i);
        if (idx < 0) {
            GLB_DATA->unk1880[i].unk10 += exp;
            if ((u32)GLB_DATA->unk1880[i].unk10 > 5000000) {
                GLB_DATA->unk1880[i].unk10 = 5000000;
            }
        } else if (!(GLB_DATA->unkB90[idx].unk8 & 0x40)) {
            GLB_DATA->unk1880[i].unk10 += exp;
            if ((u32)GLB_DATA->unk1880[i].unk10 > 5000000) {
                GLB_DATA->unk1880[i].unk10 = 5000000;
            }
        }
    }
    for (i = 0; i < 11; i++) {
        chara = &GLB_DATA->unk1880[i];
        while (chara->unkE < 50 && (u32)chara->unk10 >= glb_nextLvlExp[chara->unkE + 1]) {
            chara->unkE++;
            chara->unk14[0] += func_0051C040(glb_lvUpStatus[chara->unk74][0], chara->unkE);
            chara->unk14[1] += func_0051C040(glb_lvUpStatus[chara->unk74][1], chara->unkE);
            chara->unk14[2] += func_0051C040(glb_lvUpStatus[chara->unk74][2], chara->unkE);
            chara->unk14[3] += func_0051C040(glb_lvUpStatus[chara->unk74][3], chara->unkE);
            chara->unk14[4] += func_0051C040(glb_lvUpStatus[chara->unk74][4], chara->unkE);
            chara->unk14[5] += func_0051C040(glb_lvUpStatus[chara->unk74][5], chara->unkE);
            skill = glb_lvSkTbl[chara->unk75][chara->unkE - 2];
            if (skill != -1) {
                if ((u32)skill < 0x6F) {
                    for (slot = 0; slot < 14; slot++) {
                        if (chara->unk58[slot] == 0xFFFF) {
                            break;
                        }
                    }
                    if (slot < 14) {
                        chara->unk58[slot] = skill;
                    }
                } else if ((u32)(skill - 0x6F) < 0x46) {
                    for (slot = 0; slot < 28; slot++) {
                        if (chara->unk20[slot] == 0xFFFF) {
                            break;
                        }
                    }
                    if (slot < 28) {
                        chara->unk20[slot] = skill - 0x6F;
                    }
                }
            }
        }
    }
}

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

/* from ovl/sento/work/q0003/func_0051BDA0.c */
/* Adds to a unit's charge counter (party member or enemy), clamps it to 0..max (3 while status bit 2 is set) and returns the new value; -1 for an invalid unit. */
s32 func_0051BDA0(u8 id, s32 add)
{
    s32 max;
    s32 side;
    u8 *counter;

    max = SentoNaibu_GetMaxCharge(id);
    side = TekiMikataHantei(id);
    if (side == 1) {
        counter = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1;
        if (GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8 & 4) {
            max = 3;
        }
    } else if (side == 2) {
        counter = &GLB_DATA->unk12F60[id - 6].unk8;
        if (GLB_DATA->unk12F60[id - 6].unkC & 4) {
            max = 3;
        }
    } else {
        return -1;
    }
    *counter += add;
    if ((s8)*counter > max) {
        *counter = max;
    } else if ((s8)*counter < 0) {
        *counter = 0;
    }
    return (s8)*counter;
}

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

/* from ovl/sento/work/port/func_0051C040.c */
/* Level-up gain of one status: base + (base + 1) * level / 60 plus a random -1..+1, never negative. */
s32 func_0051C040(s32 base, s32 level)
{
    s32 random;
    s32 gain;

    random = ((RND_Godo0() >> 8) * 3 >> 24) - 1;
    gain = base + (base + 1) * level / 60 + random;
    return (gain >= 0) ? gain : 0;
}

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

/* from ovl/sento/work/q0003/func_0051C478.c */
/* Returns a character's shooting skill (parameter 2) adjusted by the party member's status (bit 5: -50%, bit 4: -30%). */
s32 func_0051C478(u16 charNo)
{
    s32 base;
    s32 value;
    s32 idx;
    s32 status;

    base = (s16)GLB_DATA->unk1880[charNo].unk14[2];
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

/* from ovl/sento/work/q0003/func_0051C620.c */
/* Returns a character's parameter 4 adjusted by the party member's status (bit 5: -50%, bit 4: -30%). */
s32 func_0051C620(u16 charNo)
{
    s32 base;
    s32 value;
    s32 idx;
    s32 status;

    base = (s16)GLB_DATA->unk1880[charNo].unk14[4];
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

/* from ovl/sento/work/n000/SentoMain_Init.c */
/* Sets up a battle: enemy records, party charge, the main battle task, its windows and the event handler. */
void SentoMain_Init(void)
{
    s8 unusedTbl[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    SentoMainWork *work;
    s32 i;
    s8 pose;
    s8 charge;

    SentoNaibu_Init();
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F54[i] == 0xFFFF) {
            GLB_DATA->unk12F60[i].unk0 = 0xFFFF;
        } else {
            GLB_DATA->unk12F60[i].unk0 = GLB_DATA->unk12F54[i];
            GLB_DATA->unk12F60[i].unk4 = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk14;
            GLB_DATA->unk12F60[i].unk2 = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk4].unk10[0];
            charge = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk13;
            if (charge > 10) {
                SentoNaibu_SetMaxCharge(i + 6, charge);
            }
            GLB_DATA->unk12F60[i].unk8 = charge;
            GLB_DATA->unk12F60[i].unkC = 0;
            GLB_DATA->unk12F60[i].unkA = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk1 = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk15;
        }
    }
    D_005DD800 = SYS_RgstTask(func_0051D7E0, 0x60, 0xFF);
    work = (SentoMainWork *)D_005DD800->state;
    work->state = 0;
    work->turn = 0;
    work->unk1 = 0;
    work->unk2 = 0;
    work->result = 0;
    work->unk18 = 0;
    work->unk1C = 0;
    work->unk3E = 0;
    for (i = 0; i < 3; i++) {
        work->unkC[i] = 0xFFFF;
        work->unk12[i] = 0xFFFF;
    }
    for (i = 0; i < 5; i++) {
        work->unk24[i] = -1;
        work->unk2E[i] = -1;
    }
    winPoseFlag = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F54[i] != 0xFFFF) {
            pose = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk12;
            if (pose != 0) {
                winPoseFlag |= pose;
            }
        }
    }
    work->unk40 = *(u8 *)0x01FFF878;
    work->unk4 = 0;
    sentoKekka = 0;
    INFOW_Init();
    SNTZENEIW_Init();
    SNTKOEIW_Init();
    SNTALLW_Init();
    SEM_InitSentoEnshutsu();
    SEM_LoadSentoData();
    EVMF_InitMsg(0x637D);
    EvtSet_EvtFunc(EVENT_funcS);
}

/* from ovl/sento/work/n000/Sento_EndChk.c */
/* Returns the battle result once the main battle task has finished (1 win, 2 lose, 3 escape) and deletes the task; -1 while it runs. */
s8 Sento_EndChk(void)
{
    SentoMainWork *work = (SentoMainWork *)D_005DD800->state;
    s32 result;

    if (work->state == 0xFE) {
        if (work->result == 4) {
            result = 1;
        } else if (work->result == 5) {
            result = 2;
        } else if (work->result == 6) {
            result = 3;
        }
        SYS_DelTask(D_005DD800);
        D_005DD800 = NULL;
        return result;
    }
    return -1;
}

/* from ovl/sento/work/n000/Sento_GetTekiKodo.c */
/* Returns the action chosen for enemy slot no (hangs on a bad slot). */
s8 Sento_GetTekiKodo(u8 no)
{
    if (no >= 5) {
        for (;;) {
        }
    }
    return teki[no];
}

/* from ovl/sento/work/n000/Sento_GetSentoTurn.c */
/* Returns the current battle turn. */
s16 Sento_GetSentoTurn(void)
{
    return ((SentoMainWork *)D_005DD800->state)->turn;
}

/* from ovl/sento/work/n000/Sento_GetSentoKekka.c */
/* Returns the battle result flag. */
s8 Sento_GetSentoKekka(void)
{
    return sentoKekka;
}

/* from ovl/sento/work/n000/Sento_GetShagekiChk.c */
/* Returns 1 if the character no has a shooting-type sort key (2..6), else 0. */
s32 Sento_GetShagekiChk(u16 no)
{
    s32 kinds[6] = { 2, 3, 4, 5, 6, -1 };
    s32 i;
    u8 key = GLB_DATA->unk12024[no].unk19;

    for (i = 0; kinds[i] >= 0; i++) {
        if (key == kinds[i]) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n000/Sento_GetSentoStat.c */
/* Returns 0 while the battle is in a state where it cannot be interrupted (5, 12..14), else 1. */
s32 Sento_GetSentoStat(void)
{
    switch (((SentoMainWork *)D_005DD800->state)->state) {
    case 5:
    case 12:
    case 13:
    case 14:
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/n000/Sento_SkipWinPose.c */
/* Requests that the victory pose be skipped. */
void Sento_SkipWinPose(void)
{
    winPoseFlag |= 2;
}

/* from ovl/sento/work/q0003/func_0051CC28.c */
/* Compares the average speed of the allies with the enemies' and rolls who acts first (0/1 allies, 2 enemies). */
s32 func_0051CC28(void)
{
    s32 i;
    s32 sum;
    s8 mikataNum;
    s8 tekiNum;
    f32 mikataAvg;
    f32 tekiAvg;
    f32 ratio;
    s32 border;
    s32 rnd;

    mikataNum = 0;
    sum = 0;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            sum += SentoNaibu_GetHayasa(i);
            mikataNum++;
        }
    }
    if (mikataNum == 0) {
        for (;;) {
        }
    }
    mikataAvg = sum / mikataNum;

    sum = 0;
    tekiNum = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F54[i] != 0xFFFF) {
            sum += SentoNaibu_GetHayasa(i + 6);
            tekiNum++;
        }
    }
    if (tekiNum == 0) {
        for (;;) {
        }
    }
    tekiAvg = sum / tekiNum;

    if (tekiAvg <= mikataAvg) {
        ratio = mikataAvg / tekiAvg;
        if (ratio > 5.0) {
            ratio = 5.0f;
        }
        border = ratio * 10.0f - 9.0f;
        rnd = ((RND_Godo0() >> 8) * 100) >> 24;
        return border < rnd;
    }
    ratio = tekiAvg / mikataAvg;
    if (ratio > 5.0) {
        ratio = 5.0f;
    }
    border = ratio * 10.0f - 5.0f;
    rnd = ((RND_Godo0() >> 8) * 100) >> 24;
    return (border < rnd) ? 1 : 2;
}

/* from ovl/sento/work/n001/func_0051CEA0.c */
/* Takes the items the acting characters chose (1 or 2 of them) out of the battle item counts. */
void func_0051CEA0(SentoMainWork *work, s8 num)
{
    s32 itemNo[2];
    s8 chara;
    s8 chara2;

    if (num == 1) {
        chara = work->unk3A[work->unk8 - 1];
        if (comd[chara].unkD == 4) {
            itemNo[0] = comd[chara].unkE;
            sentoItemCnt[num][itemNo[0]] = sentoItemCnt[chara][itemNo[0]] - 1;
        }
    } else if (num == 2) {
        chara = work->unk3A[work->unk8 - 2];
        chara2 = work->unk3A[work->unk8 - 1];
        if (comd[chara].unkD == 4) {
            itemNo[0] = comd[chara].unkE;
            sentoItemCnt[num][itemNo[0]] = sentoItemCnt[chara][itemNo[0]] - 1;
        }
        if (comd[chara2].unkD == 4) {
            itemNo[1] = comd[chara2].unkE;
            sentoItemCnt[num][itemNo[1]] = sentoItemCnt[chara2][itemNo[1]] - 1;
        }
    }
}

/* from ovl/sento/work/q0004/func_0051CFE0.c */
/* Picks up to three drops of the defeated enemies (listed in defeated) by their drop rates; unused slots get 0xFFFF. */
void func_0051CFE0(s16 *defeated, u16 *drops)
{
    s32 dropNo[4];
    s32 rate[4];
    s32 i;
    s32 j;
    s32 num;
    s32 count; /* enemies looked at, then drops chosen */
    s32 id;    /* last enemy id seen, then the drop being sorted */
    s32 flag;
    s32 value;
    s32 kind;
    s32 lo;
    s32 hi;

    count = 0;
    num = 0;
    id = -1;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF && id != GLB_DATA->unk12F60[i].unk0) {
            flag = 0;
            id = GLB_DATA->unk12F60[i].unk0;
            for (j = 0; j < 5; j++) {
                if (defeated[j] == id) {
                    flag = 1;
                    break;
                }
            }
            if (flag == 1) {
                value = GLB_DATA->unk12FB0[id].unkA;
                if ((u32)(value - 1) < 200) {
                    dropNo[num] = GLB_DATA->unk12FB0[id].unk6;
                    rate[num] = value;
                    num++;
                    if (num >= 4) {
                        break;
                    }
                }
                value = GLB_DATA->unk12FB0[id].unkB;
                if ((u32)(value - 1) < 200) {
                    dropNo[num] = GLB_DATA->unk12FB0[id].unk8;
                    rate[num] = value;
                    num++;
                    if (num >= 4) {
                        break;
                    }
                }
                count++;
                if (count >= 2) {
                    break;
                }
            }
        }
    }

    /* insertion sort, highest rate first */
    for (j = 1; j < num; j++) {
        value = rate[j];
        id = dropNo[j];
        for (i = j - 1; i >= 0 && rate[i] < value; i--) {
            rate[i + 1] = rate[i];
            dropNo[i + 1] = dropNo[i];
        }
        rate[i + 1] = value;
        dropNo[i + 1] = id;
    }

    count = 0;
    for (j = 0; j < num; j++) {
        if (rate[j] == 200) {
            drops[count++] = dropNo[j];
        } else if ((u32)(rate[j] - 1) < 199) {
            if (rate[j] < 101) {
                kind = ((RND_Godo0() >> 8) * 3) >> 24;
                flag = RND_Godo0() >> 31;
                if (kind == 0) {
                    if (flag == 1) {
                        kind = 1;
                    }
                } else {
                    s32 tails = flag ^ 1;

                    if (kind == 1) {
                        if (!tails) {
                            kind = 2;
                        }
                    } else if (kind == 2) {
                        if (!tails) {
                            kind = 0;
                        }
                    } else {
                        for (;;) {
                        }
                    }
                }
            } else {
                flag = RND_Godo0() >> 31;
                kind = flag * 2;
            }
            if (kind == 0) {
                hi = 200;
                lo = 200 - rate[j];
            } else if (kind == 1) {
                lo = 101 - rate[j] / 2;
                if (!(rate[j] & 1)) { /* kind doubles as the round-up bit here */
                    kind = 0;
                }
                hi = rate[j] / 2 + 100 + kind;
            } else if (kind == 2) {
                hi = rate[j];
                lo = 0;
            }
            value = ((RND_Godo0() >> 8) * 200) >> 24;
            if (value >= lo && value <= hi) {
                drops[count++] = dropNo[j];
            }
        }
        if (count >= 3) {
            break;
        }
    }
    for (; count < 3; count++) {
        drops[count] = 0xFFFF;
    }
}

/* from ovl/sento/work/n001/func_0051D3D8.c */
/* Normalizes up to three dropped items: converts item kinds, merges duplicates and caps each stack at 99 in total. */
void func_0051D3D8(u16 *items, u16 *nums)
{
    s32 i;
    s32 have;

    for (i = 0; i < 3 && items[i] != 0xFFFF; i++) {
        if ((u32)(items[i] - 0x3B0) < 0x27) {
            items[i] -= 0x33;
            nums[i] = 5;
        } else {
            nums[i] = 1;
        }
    }
    if (i == 0) {
        return;
    }
    if (i == 2) {
        if (items[0] == items[1]) {
            nums[0] += nums[1];
            nums[1] = 0;
            items[1] = 0xFFFF;
        }
    } else if (i == 3) {
        if (items[0] == items[1]) {
            nums[0] += nums[1];
            nums[1] = 0;
            items[1] = 0xFFFF;
        }
        if (items[0] == items[2]) {
            nums[0] += nums[2];
            nums[2] = 0;
            items[2] = 0xFFFF;
        }
        if (items[1] == items[2] && items[1] != 0xFFFF) {
            nums[1] += nums[2];
            nums[2] = 0;
            items[2] = 0xFFFF;
        }
    }
    if (items[1] == 0xFFFF && items[2] != 0xFFFF) {
        items[1] = items[2];
        nums[1] = nums[2];
        items[2] = 0xFFFF;
        nums[2] = 0;
    }
    have = Naibu_GetItemKosu(items[0]);
    if (have + nums[0] >= 100) {
        nums[0] = 99 - have;
    }
    if (items[1] != 0xFFFF) {
        have = Naibu_GetItemKosu(items[1]);
        if (have + nums[1] >= 100) {
            nums[1] = 99 - have;
        }
    }
    if (items[2] != 0xFFFF) {
        have = Naibu_GetItemKosu(items[2]);
        if (have + nums[2] >= 100) {
            nums[2] = 99 - have;
        }
    }
}

/* from ovl/sento/work/n001/func_0051D610.c */
/* Runs battle script event `kind`: starts it on the first call (returns 1), then returns 4 once it has finished, 0 while it runs. */
s32 func_0051D610(SentoMainWork *work, s8 kind)
{
    if (work->unk4 == 0) {
        EVTHI_StartEvent(sentoScriptBuf, kind);
        work->unk4 = 1;
        return 1;
    }
    if (EVTHI_EventMain() == 1) {
        work->unk4 = 0;
        return 4;
    }
    return 0;
}

/* from ovl/sento/work/n001/Sento_GetTokushu.c */
/* Returns the special-ability flags of the part an ally's MS has equipped at slot no (0 if the slot is empty). */
s32 Sento_GetTokushu(u8 id, s8 no)
{
    GlbRec1DA8 *ms;
    u16 partsNo;

    if (TekiMikataHantei(id) == 1) {
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0];
        switch (no) {
        case 0:
            partsNo = ms->unk52[6];
            break;
        case 1:
            partsNo = ms->unk52[7];
            break;
        case 2:
            partsNo = ms->unk52[8];
            break;
        case 3:
            partsNo = ms->unk52[9];
            break;
        case 4:
            partsNo = ms->unk52[1];
            break;
        case 5:
            partsNo = ms->unk52[2];
            break;
        case 6:
            partsNo = ms->unk52[3];
            break;
        case 7:
            partsNo = ms->unk52[4];
            break;
        case 8:
            partsNo = ms->unk52[5];
            break;
        case 9:
            partsNo = ms->unk52[0];
            break;
        default:
            PS2_SysError2("S-Main : partsPos Error [%d] (GetTokushu)\n", no);
            break;
        }
    } else {
        PS2_SysError2("S-Main : charNo Error [%d] (GetTokushu)\n", id);
    }
    if (partsNo != 0xFFFF) {
        return GLB_DATA->unkF6A8[GLB_DATA->unk22FC[partsNo].unk20].unk10;
    }
    return 0;
}

/* from ovl/sento/work/q0005/func_0051D7E0.c */
/* Main battle task: loads the battle, runs the turn loop (command input, battle logic, effects) and the win/lose/escape endings. */
/* Matching notes: the locals are reused the way the original does (i/j/no for every loop, `value` and `slot`
 * for several temporaries, in case 0x16 j is the unit and i the charge amount / inner counter); `order` is
 * set in the for-init of the reserve loop in cases 6/8. Splitting them changes the register allocation. */
void func_0051D7E0(Task *task)
{
    SentoNaibuCmd cmd;
    u16 endData[8];
    s32 info[2];
    s16 itemNo[2];
    s32 flag;
    SentoMainWork *work;
    SentoActResult *act;
    s8 *order;
    SentoMainWork *work2;
    s8 id;
    s8 stat;
    s32 done;
    s32 no;
    s32 i;
    s32 j;
    s32 tokushu;
    s32 value;
    u16 item;
    s32 tekiNo;
    s32 *tekiFlags;
    s32 slot;

    work = (SentoMainWork *)D_005DD800->state;
    work2 = work; /* the original reads the order list (case 5) and the dropped items (case 0x29) through a second pointer */
    switch (work->state) {
    case 0:
        if (SEM_CheckEndLoadSentoData() != 0) {
            work->unk9 = _DISC_RegistReadFile(0x4382, 4, (u32)sentoScriptBuf);
            if (work->unk9 >= 0) {
                if (GLB_DATA->unk12F53 == 0xFF) {
                    GLB_DATA->unk12F53 = func_0051CC28();
                }
                work->state = 1;
            }
        }
        break;
    case 1:
        SWEF_SwEffectTrigger();
        SNTZENEIW_Open();
        SNTKOEIW_Open();
        SEM_StartSentoEnshutsu();
        SNTSTW_Open();
        SEM_PlaySentoEnshutsu(1);
        if (GLB_DATA->unk12F53 == 0) {
            INFOW_Open(0x63, NULL);
            work->unk3E = 45;
        } else if (GLB_DATA->unk12F53 == 2) {
            INFOW_Open(0x64, NULL);
            work->unk3E = 45;
        } else {
            work->unk3E = -1;
        }
        work->state = 2;
        break;
    case 2:
        if (work->unk3E > 0) {
            work->unk3E--;
        } else {
            if (work->unk3E == 0) {
                INFOW_Close();
                work->unk3E = -1;
            }
            if (SEM_GetSentoEnshutsuPlayStat() == 0 && DISC_ReadEndChk(work->unk9) == 1 && EVMF_IsUseMsg() != 0) {
                ((s32 (*)(s32))EVMF_SetPriority)(0x80); /* returns a value in the original; the merged definition is void */
                work->unk3E = 0;
                work->state = 3;
            }
        }
        break;
    case 3:
        if (func_0051D610(work, 0) == 4) {
            if (GLB_DATA->unk12F53 == 0) {
                for (i = 6; i < 12; i++) {
                    comd[i].unk0 = 0xFF;
                    for (j = 0; j < 11; j++) {
                        comd[i].unk1[j] = 0xFF;
                    }
                    comd[i].unkD = 0xFF;
                    comd[i].unkE = 0xFFFF;
                    comd[i].unk10 = 0xFFFF;
                    teki[i - 6] = -1;
                }
                work->unk6 = 0;
                work->state = 6;
            } else if (GLB_DATA->unk12F53 == 1) {
                work->state = 8;
            } else {
                for (i = 0; i < 6; i++) {
                    comd[i].unk0 = 0xFF;
                    for (j = 0; j < 12; j++) {
                        comd[i].unk1[j] = 0xFF;
                    }
                    comd[i].unkD = 0xFF;
                    comd[i].unkE = 0xFFFF;
                    comd[i].unk10 = 0xFFFF;
                }
                work->state = 7;
            }
        }
        break;
    case 6:
        MakeTekiHenkanIdxTbl();
        work->unk1 = 0;
        if (Naibu_MsJyotaiChk(0, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(1, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(2, 6) == 0) {
            work->unk1++;
        }
        for (i = 3, order = work->unk3A; i < 6; i++) {
            comd[i].unk0 = 0xFF;
            for (j = 0; j < 11; j++) {
                comd[i].unk1[j] = 0xFF;
            }
            comd[i].unkD = 0xFF;
            comd[i].unkE = 0xFFFF;
            comd[i].unk10 = 0xFFFF;
        }
        flag = 0;
        work->unk8 = 0;
        for (no = 0; no < 3; no++) {
            if (SentoNaibu_KodoKanoChk(no) < 0) {
                if (Naibu_MsJyotaiChk(no, 6) != 0) {
                    comd[no].unk0 = 0xFF;
                } else {
                    comd[no].unk0 = no;
                }
                comd[no].unk1[0] = 0xFF;
                comd[no].unkD = 0;
                comd[no].unkE = 0xFFFF;
            } else {
                order[work->unk8] = no;
                work->unk8++;
                flag = 1;
            }
        }
        order[work->unk8] = -1;
        if (flag == 1) {
            SEM_PlaySentoEnshutsu(2);
            if (work->unk3E == 0) {
                INFOW_Open(-1, NULL);
            }
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 0x3D7; j++) {
                    sentoItemCnt[i][j] = GLB_DATA->unk7B2[j];
                }
            }
            work->unk6 = 0;
            work->state = 9;
            work->unk8 = 0;
        } else {
            work->state = 0xC;
            SEM_PlaySentoEnshutsu(2);
        }
        break;
    case 9:
        if (func_0051D610(work, 6) == 4) {
            SNTTEKIW_Open();
            work->state = 5;
        }
        break;
    case 7:
        MakeTekiHenkanIdxTbl();
        BLGF_BattleLogic(&comd[6], teki);
        SEM_PlaySentoEnshutsu(2);
        work->state = 0xA;
        break;
    case 0xA:
        if (func_0051D610(work, 6) == 4) {
            work->state = 0xC;
            return;
        }
        break;
    case 8:
        MakeTekiHenkanIdxTbl();
        BLGF_BattleLogic(&comd[6], teki);
        work->unk1 = 0;
        if (Naibu_MsJyotaiChk(0, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(1, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(2, 6) == 0) {
            work->unk1++;
        }
        for (i = 3, order = work->unk3A; i < 6; i++) {
            comd[i].unk0 = 0xFF;
            for (j = 0; j < 11; j++) {
                comd[i].unk1[j] = 0xFF;
            }
            comd[i].unkD = 0xFF;
            comd[i].unkE = 0xFFFF;
            comd[i].unk10 = 0xFFFF;
        }
        flag = 0;
        work->unk8 = 0;
        for (no = 0; no < 3; no++) {
            if (SentoNaibu_KodoKanoChk(no) < 0) {
                if (Naibu_MsJyotaiChk(no, 6) != 0) {
                    comd[no].unk0 = 0xFF;
                } else {
                    comd[no].unk0 = no;
                }
                comd[no].unk1[0] = 0xFF;
                comd[no].unkD = 0;
                comd[no].unkE = 0xFFFF;
            } else {
                order[work->unk8] = no;
                work->unk8++;
                flag = 1;
            }
        }
        order[work->unk8] = -1;
        work->state = 0xB;
        if (flag == 1) {
            SEM_PlaySentoEnshutsu(2);
            SNTSTW_Open();
            for (i = 0; i < 3; i++) {
                for (j = 0; j < 0x3D7; j++) {
                    sentoItemCnt[i][j] = GLB_DATA->unk7B2[j];
                }
            }
            work->unk8 = 0;
            work->unk3F = 5;
            work->unk6 = 0;
        } else {
            work->unk3F = 0xC;
            SEM_PlaySentoEnshutsu(2);
        }
        break;
    case 0xB:
        if (func_0051D610(work, 6) == 4) {
            if (work->unk3F == 5) {
                SNTTEKIW_Open();
            }
            work->state = work->unk3F;
        }
        break;
    case 5:
        id = work->unk3A[work->unk8];
        order = work2->unk3A;
        done = 0;
        switch (work->unk6) {
        case 0:
            if (func_0051D610(work, 3) == 4) {
                if (Naibu_CharJyotaiChk(id, 3) == 1) {
                    SentoNaibu_SetCommand(id, &cmd);
                    comd[id].unk0 = id;
                    for (i = 0; i < 12; i++) {
                        comd[id].unk1[i] = cmd.target[i];
                    }
                    comd[id].unkD = cmd.kind;
                    comd[id].unkE = cmd.waza;
                    comd[id].unk10 = cmd.unk4;
                    if (order[work->unk8 + 1] == -1) {
                        SNTTEKIW_Close();
                        if (work->unk8 > 0) {
                            INFOW_Close();
                        }
                        work->state = 0xC;
                        done = 1;
                        work->unk6 = 0x11;
                    } else {
                        work->unk8++;
                    }
                } else {
                    if (work->unk3E == 0) {
                        INFOW_Open(-1, NULL);
                    }
                    SNTCMD_Open(id);
                    SNTZENEIW_SetActive(id);
                    work->unk6 = 1;
                }
            }
            break;
        case 1:
            SNTCMD_GetInfo(id, info);
            if (info[0] == -1) {
                INFOW_ChangeMessage(info[1] + 0x1B, NULL);
                break;
            }
            if (info[0] == 2) {
                work->unk7 = 8;
            } else if (info[0] == 3) {
                work->unk7 = 9;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
                break;
            } else {
                work->unk7 = info[1];
            }
            switch (work->unk7) {
            case 0:
                comd[id].unkD = 1;
                comd[id].unk0 = id;
                SELLIST_BukiOpen(id, 0, 0xFFFF);
                SNTCMD_SuspendON(id);
                work->unk6 = 2;
                break;
            case 1:
                comd[id].unk0 = id;
                comd[id].unkD = 3;
                SELLIST_ChargeOpen(id);
                SNTCMD_SuspendON(id);
                work->unk6 = 3;
                break;
            case 2:
                comd[id].unkD = 2;
                comd[id].unk0 = id;
                SELLIST_TechnicOpen(id);
                SNTCMD_SuspendON(id);
                work->unk6 = 4;
                break;
            case 3:
                no = id;
                comd[no].unkD = 4;
                comd[no].unk0 = no;
                func_0051CEA0(work, no);
                SELLIST_ItemOpen(no, sentoItemCnt[no]);
                SNTCMD_SuspendON(no);
                work->unk6 = 5;
                break;
            case 4:
                comd[id].unk1[1] = 0xFF;
                comd[id].unk0 = id;
                comd[id].unk1[0] = id;
                comd[id].unkD = 5;
                comd[id].unkE = 0xFFFF;
                comd[id].unk10 = 0xFFFF;
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->unk8 = id;
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
                break;
            case 5:
                comd[id].unk1[1] = 0xFF;
                comd[id].unk0 = id;
                comd[id].unk1[0] = id;
                comd[id].unkD = 6;
                comd[id].unkE = 0xFFFF;
                comd[id].unk10 = 0xFFFF;
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->unk8 = id;
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
                break;
            case 6:
                SNTKOEISELW_Open();
                SNTCMD_DispOFF(id);
                work->unk6 = 8;
                break;
            case 7:
                comd[id].unk1[1] = 0xFF;
                comd[id].unk0 = id;
                comd[id].unk1[0] = id;
                comd[id].unkD = 8;
                comd[id].unkE = 0xFFFF;
                comd[id].unk10 = 0xFFFF;
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->unk8 = id;
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
                break;
            case 8:
                flag = 0;
                for (no = work->unk8 - 1; no >= 0; no--) {
                    if (order[no] >= 0) {
                        flag = 1;
                        break;
                    }
                }
                if (flag == 1) {
                    work->unk8 = no;
                    if (comd[order[work->unk8]].unkD == 4) {
                        itemNo[0] = comd[order[work->unk8]].unkE;
                        sentoItemCnt[id][itemNo[0]] = sentoItemCnt[order[work->unk8]][itemNo[0]];
                    }
                    SNTCMD_Close(id);
                    work->unk6 = 0;
                } else {
                    SNTCMD_SuspendOFF(id);
                    work->unk6 = 1;
                }
                break;
            case 9:
                SNTALLW_Open();
                SNTCMD_DispOFF(id);
                SNTTEKIW_Close();
                work->unk6 = 10;
                break;
            }
            break;
        case 2:
            SELLIST_BukiGetInfo(info);
            if (info[1] != 0xFFFF && work->unk3E == 0) {
                slot = GLB_DATA->unk22FC[info[1] & 0x7FFF].unk20;
                INFOW_ChangeMessage(slot + 0xCD, NULL);
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                comd[id].unk10 = 0xFF;
                SELLIST_BukiDispOFF();
                SNTTGTSEL_Start(id, 0, info[1] & 0x7FFF);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xB;
            } else if (info[0] == 2) {
                SELLIST_BukiClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 3:
            SELLIST_ChargeGetInfo(info);
            if (info[1] != 0xFFFF && work->unk3E == 0) {
                INFOW_ChangeMessage(info[1] + 0x324, NULL);
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                SELLIST_ChargeDispOFF();
                if (Sento_GetShagekiChk(info[1]) != 0) {
                    SELLIST_BukiOpen(id, 1, info[1]);
                    work->unk6 = 0xC;
                } else {
                    comd[id].unk10 = 0xFFFF;
                    SNTTGTSEL_Start(id, 3, info[1]);
                    SNTTEKIW_Close();
                    SNTCMD_DispOFF(id);
                    work->unk6 = 0xD;
                }
            } else if (info[0] == 2) {
                SELLIST_ChargeClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 4:
            SELLIST_TechnicGetInfo(info);
            if (work->unk3E == 0) {
                if (info[1] != 0xFFFF) {
                    INFOW_ChangeMessage(info[1] + 0x2E5, NULL);
                } else {
                    INFOW_ChangeMessage(-1, NULL);
                }
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                comd[id].unk10 = 0xFF;
                SELLIST_TechnicDispOFF();
                SNTTGTSEL_Start(id, 2, info[1]);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xE;
            } else if (info[0] == 2) {
                SELLIST_TechnicClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 5:
            SELLIST_ItemGetInfo(info);
            if (work->unk3E == 0) {
                if (info[1] != 0xFFFF) {
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_ChangeMessage(slot + 0x71, NULL);
                } else {
                    INFOW_ChangeMessage(-1, NULL);
                }
            }
            if (info[0] == 1) {
                comd[id].unkE = info[1];
                comd[id].unk10 = 0xFF;
                SELLIST_ItemDispOFF();
                SNTTGTSEL_Start(id, 1, info[1]);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xF;
            } else if (info[0] == 2) {
                SELLIST_ItemClose();
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 8:
            SNTKOEISELW_GetInfo(info);
            INFOW_ChangeMessage(0x23, NULL);
            if (info[0] == 1) {
                if ((s8)GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1 > 0) {
                    GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1--;
                }
                SNTKOEISELW_Close();
                SNTTEKIW_Close();
                SNTCMD_Close(id);
                SNTZENEIW_SetActive(-1);
                SNTZENEIW_Kotai(id, info[1]);
                SEM_StartCharaChange(id, info[1]);
                SentoNaibu_KotaiJikko(id, info[1]);
                INFOW_ChangeMessage(0x5F, NULL);
                SNTSTW_UpdateStatus(id);
                work->unk6 = 0x10;
            } else if (info[0] == 2) {
                SNTKOEISELW_Close();
                SNTCMD_DispON(id);
                SNTCMD_SuspendOFF(id);
                work->unk6 = 1;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 10:
            flag = SNTALLW_IsEnd();
            if (flag == 1) {
                SNTCMD_DispON(id);
                SNTCMD_SuspendOFF(id);
                SNTTEKIW_Open();
                work->unk6 = 1;
            }
            break;
        case 11:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_BukiClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTGTSEL_End();
                SNTTEKIW_Open();
                SNTCMD_DispON(id);
                SELLIST_BukiDispON();
                work->unk6 = 2;
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0xCD, NULL);
                }
            }
            break;
        case 12:
            SELLIST_BukiGetInfo(info);
            if (info[0] == 1) {
                comd[id].unk10 = info[1];
                SELLIST_BukiDispOFF();
                SNTTGTSEL_Start(id, 3, comd[id].unkE);
                SNTTEKIW_Close();
                SNTCMD_DispOFF(id);
                work->unk6 = 0xD;
            } else if (info[0] == 2) {
                SELLIST_BukiClose();
                SNTCMD_DispON(id);
                SELLIST_ChargeDispON();
                work->unk6 = 3;
            } else if (info[0] == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    INFOW_Open(-1, NULL);
                }
            }
            break;
        case 13:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                if (Sento_GetShagekiChk(comd[id].unkE) != 0) {
                    SELLIST_BukiClose();
                }
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_ChargeClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                if (Sento_GetShagekiChk(comd[id].unkE) != 0) {
                    SELLIST_BukiDispON();
                    SNTCMD_DispON(id);
                    work->unk6 = 0xC;
                } else {
                    SNTCMD_DispON(id);
                    SELLIST_ChargeDispON();
                    work->unk6 = 3;
                }
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0x324, NULL);
                }
            }
            break;
        case 14:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_TechnicClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SNTCMD_DispON(id);
                SELLIST_TechnicDispON();
                work->unk6 = 4;
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0x2E5, NULL);
                }
            }
            break;
        case 15:
            SNTTGTSEL_GetData(&flag, comd[id].unk1);
            if (flag == 1) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SELLIST_ItemClose();
                SNTCMD_DispON(id);
                SNTCMD_Close(id);
                if (order[work->unk8 + 1] == -1) {
                    done = 1;
                    SNTTEKIW_Close();
                    INFOW_Close();
                    work->state = 0xC;
                } else {
                    work->unk6 = 0;
                    work->unk8++;
                }
            } else if (flag == 2) {
                SNTTEKIW_Open();
                SNTTGTSEL_End();
                SNTCMD_DispON(id);
                SELLIST_ItemDispON();
                work->unk6 = 5;
            } else if (flag == 9) {
                if (work->unk3E == 0) {
                    work->unk3E = 1;
                    INFOW_Close();
                } else {
                    work->unk3E = 0;
                    info[1] = comd[id].unkE;
                    slot = GLB_DATA->unk22FC[info[1]].unk20;
                    INFOW_Open(slot + 0x71, NULL);
                }
            }
            break;
        case 16:
            if (SNTZENEIW_IsEndKotai() != 0 && SEM_CheckEndCharaChange() != 0) {
                SNTTEKIW_Open();
                work->unk6 = 0;
            }
            break;
        }
        if (done == 0) {
            break;
        }
    case 0xC:
        SK_ConfusionCheck(comd);
        if (GLB_DATA->unk12F53 == 1 || work->turn != 0) {
            BLGF_BattleLogic2(comd);
        }
        SK_SentoKeisanMain(comd);
        SEM_LoadTurnKodo1Data();
        work->state = 0xD;
        SEM_StopSentoEnshutsu();
    case 0xD:
        if (SNTCMD_IsEnd(work->unk3A[work->unk8]) != 0) {
            SNTZENEIW_SetActive(-1);
            work->state = 0xE;
        }
        break;
    case 0xE:
        if (SEM_GetSentoEnshutsuPlayStat() == 0 && func_0051D610(work, 4) == 4) {
            SEM_PlaySentoEnshutsu(3);
            work->state = 0x11;
        }
        break;
    case 0x11:
        stat = SEM_GetSentoEnshutsuPlayStat();
        if (stat == 0) {
            work->state = 0x12;
        } else if (stat == 4) {
            SEM_RestartPlaySentoEnshutsu();
        } else if (stat == 6) {
            work->state = 0x12;
        }
        break;
    case 0x12:
        work->unk1 = 0;
        if (Naibu_MsJyotaiChk(0, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(1, 6) == 0) {
            work->unk1++;
        }
        if (Naibu_MsJyotaiChk(2, 6) == 0) {
            work->unk1++;
        }
        work->unk2 = 0;
        for (i = 0; i < 5; i++) {
            if (Naibu_MsJyotaiChk(i + 6, 6) == 0) {
                work->unk24[work->unk2] = -1;
                work->unk2++;
            } else {
                work->unk24[i] = GLB_DATA->unk12F60[i].unk0;
            }
        }
        flag = 0;
        for (i = 0; i < 8; i++) {
            act = &actionResult[i];
            if (act->kind == 8 || (act->kind == 2 && act->waza == 0x3A) || (act->kind == 4 && act->waza == 0x374)) {
                if (act->chara[0] >= 6) {
                    no = work->unk2;
                    flag = 1;
                } else {
                    no = work->unk1;
                    flag = 2;
                }
                for (j = 0; j < no; j++) {
                    if (act->hit[act->chara[j + 1]].result == 9 || act->hit[act->chara[j + 1]].result == 0x1F) {
                        break;
                    }
                }
                if (j == no) {
                    if (flag == 1) {
                        work->unk2 = 0;
                    } else {
                        flag = 3;
                    }
                    break;
                }
            }
        }
        if (work->unk1 == 0) {
            SNDDRV_StopSound(GLB_DATA->unk22878);
            SNDDRV_StopSound(GLB_DATA->unk2287C);
            GAMEOVER_Init();
            sentoKekka = 2;
            work->state = 0x14;
            work->unk20 = 0;
        } else if (flag == 3) {
            sentoKekka = 3;
            SEM_PlaySentoEnshutsu(4);
            work->unk20 = 0;
            work->state = 0x1A;
        } else if (work->unk2 == 0) {
            work->unk18 = 0;
            for (i = 0; i < 5; i++) {
                if (work->unk24[i] != -1) {
                    work->unk18 += GLB_DATA->unk12FB0[work->unk24[i]].unkC;
                }
            }
            work->unk1C = 0;
            for (i = 0; i < 5; i++) {
                if (work->unk24[i] != -1) {
                    work->unk1C += GLB_DATA->unk12FB0[work->unk24[i]].unkE;
                }
            }
            func_0051CFE0(work->unk24, work->unkC);
            func_0051D3D8(work->unkC, work->unk12);
            sentoKekka = 1;
            work->state = 0x27;
        } else {
            work->state = 0x15;
        }
        break;
    case 0x15:
        if (func_0051D610(work, 2) == 4) {
            work->state = 0x16;
            return;
        }
        break;
    case 0x16:
        SentoNaibu_JyotaiJikko();
        for (j = 0; j < 3; j++) {
            if (GLB_DATA->unk12F53 != 2 || work->turn != 0) {
                if (Naibu_MsJyotaiChk(j, 6) == 0) {
                    slot = GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk0;
                    i = (GLB_DATA->unk1DA8[slot].unk74 & 0x02000000) ? 3 : 2;
                    SNTZENEIW_ChangeCharge(j, SentoNaibu_ChargeZogen(j, i));
                    SNTZENEIW_ChangeHP(j, Naibu_GetNowHp(j));
                    SNTZENEIW_ChangeTP(j, Naibu_GetNowTp(j));
                    SNTSTW_UpdateStatus(j);
                    SNTZENEIW_UpdateStatus(j);
                }
            } else if (Naibu_MsJyotaiChk(j, 6) == 0) {
                value = GLB_DATA->unkB89[j];
                SNTZENEIW_ChangeCharge(j, (s8)GLB_DATA->unkB90[value].unk1);
                SNTZENEIW_ChangeHP(j, Naibu_GetNowHp(j));
                SNTZENEIW_ChangeTP(j, Naibu_GetNowTp(j));
                SNTSTW_UpdateStatus(j);
                SNTZENEIW_UpdateStatus(j);
            }
        }
        if (GLB_DATA->unk12F53 != 2 || work->turn != 0) {
            for (j = 3; j < 6; j++) {
                if (Naibu_MsJyotaiChk(j, 6) == 0) {
                    slot = GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk0;
                    i = (GLB_DATA->unk1DA8[slot].unk74 & 0x01000000) ? 2 : 1;
                    SNTKOEIW_ChangeCharge(j, SentoNaibu_ChargeZogen(j, i));
                    value = 0;
                    for (i = 0; i < 10; i++) {
                        tokushu = Sento_GetTokushu(j, i);
                        if (tokushu & 0x80000) {
                            value += 5;
                        }
                        if (tokushu & 0x100000) {
                            value += 10;
                        }
                        if (tokushu & 0x200000) {
                            value += 20;
                        }
                    }
                    Naibu_HpZogen(j, Naibu_GetMaxHp(j) * value / 100);
                    if (GLB_DATA->unk1DA8[slot].unk74 & 0x400000) {
                        Naibu_SetMsJyotaiKaijyo(j, 0x14);
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFFEFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFFBFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFEFFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFFBFFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFEFFFF;
                        GLB_DATA->unkB90[GLB_DATA->unkB89[j]].unk8 &= 0xFFFBFFFF;
                    }
                    if (GLB_DATA->unk1DA8[slot].unk74 & 0x800000) {
                        Naibu_SetCharJyotaiKaijyo(j, 10);
                    }
                }
            }
        }
        if (GLB_DATA->unk12F53 != 0 || work->turn != 0) {
            for (j = 6; j < 11; j++) {
                if (Naibu_MsJyotaiChk(j, 6) == 0) {
                    tekiNo = GLB_DATA->unk12F60[j - 6].unk0;
                    tekiNo = GLB_DATA->unk12FB0[tekiNo].unk2;
                    tekiFlags = &GLB_DATA->unk1BAE8[tekiNo].unk60;
                    i = 2;
                    if (*tekiFlags & 0x80) {
                        i = 3;
                    }
                    if (*tekiFlags & 0x100) {
                        i += 2;
                    }
                    if (*tekiFlags & 0x200) {
                        i += 3;
                    }
                    SentoNaibu_ChargeZogen(j, i);
                    i = 0;
                    if (*tekiFlags & 0x400) {
                        i = 100;
                    }
                    if (*tekiFlags & 0x800) {
                        i = 300;
                    }
                    if (*tekiFlags & 0x1000) {
                        i = 500;
                    }
                    value = Naibu_GetNowHp(j);
                    SES_SetTurnRecoverHP(j, Naibu_HpZogen(j, i) - value);
                }
            }
        }
        if (work->turn < 0x7FFF) {
            work->turn++;
        } else {
            work->turn = 1;
        }
        SNTANALYSEW_SetEnemyInfo();
        work->state = 8;
        break;
    case 0x27:
        if (func_0051D610(work, 5) == 4) {
            if (winPoseFlag & 2) {
                work->unk20 = 80;
                work->unk40 = GLB_DATA->unk22878;
                work->state = 0x18;
                return;
            }
            work->unk20 = 0;
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk22878, 20);
            }
            if (EvtGetHairetsu(0x66, 1) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk2287C, 20);
            }
            work->state = 0x13;
        }
        break;
    case 0x13:
        if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
            if (GLB_DATA->unk22878 == 0x1D) {
                work->unk40 = 0x25;
            } else {
                work->unk40 = 0x26;
            }
            work->unk3E = 0;
            if (SNDDRV_RegistSndData_SYS((s8)work->unk40) == 0) {
                SNDDRVN_StreamPause((s8)work->unk40, 1);
                SNDDRV_StartSound((s8)work->unk40);
                work->state = 0x1B;
            }
        } else {
            work->state = 0x1B;
        }
        break;
    case 0x14:
        work->unk40 = 0x27;
        if (SNDDRV_RegistSndData_SYS(0x27) == 0) {
            SNDDRVN_StreamPause((s8)work->unk40, 1);
            SNDDRV_StartSound((s8)work->unk40);
            work->state = 0x1C;
        }
        break;
    case 0x1B:
        if (++work->unk3E >= 50 || SND_AllStopChk() != 0) {
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRVN_StreamPause((s8)work->unk40, 0);
            }
            work->unk20 = 0;
            SEM_PlaySentoEnshutsu(4);
            work->state = 0x18;
        }
        break;
    case 0x1C:
        if (SND_AllStopChk() != 0) {
            SNDDRVN_StreamPause((s8)work->unk40, 0);
            SND_SetEffect(8);
            GAMEOVER_Start();
            SEM_PlaySentoEnshutsu(4);
            work->unk20 = 0;
            work->state = 0x19;
        }
        break;
    case 0x18:
        if (++work->unk20 >= 80) {
            EDEF_EndEffectBoot();
            work->state = 0x21;
        }
        break;
    case 0x19:
        if (GAMEOVER_IsEnd() != 0) {
            work->state = 0x22;
        }
        break;
    case 0x1A:
        if (++work->unk20 >= 40) {
            EDEF_EndEffectBoot();
            work->state = 0x23;
        }
        break;
    case 0x21:
        if (EDEF_EndEffectQuery() == 0) {
            if (SEM_GetSentoEnshutsuPlayStat() != 0) {
                SEM_StopSentoEnshutsu();
            }
            work->state = 0x1E;
        }
        break;
    case 0x22:
        if (EDEF_EndEffectQuery() == 0) {
            if (SEM_GetSentoEnshutsuPlayStat() != 0) {
                SEM_StopSentoEnshutsu();
            }
            work->state = 0x1F;
        }
        break;
    case 0x23:
        if (EDEF_EndEffectQuery() == 0) {
            if (SEM_GetSentoEnshutsuPlayStat() != 0) {
                SEM_StopSentoEnshutsu();
            }
            work->state = 0x20;
        }
        break;
    case 0x1E:
        if (SEM_GetSentoEnshutsuPlayStat() == 0) {
            SNTZENEIW_Close();
            SNTKOEIW_Close();
            SNTSTW_Close();
            SEM_EndSentoEnshutsu();
            SNTEND_Init();
            endData[7] = work->unk18;
            endData[6] = work->unk1C;
            endData[0] = work->unkC[0];
            endData[1] = work->unk12[0];
            endData[2] = work->unkC[1];
            endData[3] = work->unk12[1];
            endData[4] = work->unkC[2];
            endData[5] = work->unk12[2];
            SNTEND_Start(endData);
            EDEF_EndEffectBreak();
            work->state = 0x29;
        }
        break;
    case 0x1F:
        if (SEM_GetSentoEnshutsuPlayStat() == 0) {
            SNTZENEIW_Close();
            SNTKOEIW_Close();
            SNTSTW_Close();
            GLB_DATA->unk225AE = 0;
            SEM_EndSentoEnshutsu();
            work->result = 5;
            work->state = 0x2A;
        }
        break;
    case 0x20:
        if (SEM_GetSentoEnshutsuPlayStat() == 0) {
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    j = GLB_DATA->unkB89[i];
                    GLB_DATA->unkB90[j].unk8 &= 0x41;
                    GLB_DATA->unkB90[j].unk1 = 10;
                    GLB_DATA->unkB90[j].unk6 &= 0x30;
                    if ((s16)GLB_DATA->unkB90[j].unk4 == 0) {
                        GLB_DATA->unkB90[j].unk8 &= 0xFFFFFFBF;
                        GLB_DATA->unkB90[j].unk4 = 1;
                    }
                }
            }
            SEM_EndSentoEnshutsu();
            SNTZENEIW_Close();
            SNTKOEIW_Close();
            SNTSTW_Close();
            work->state = 0x2A;
            work->result = 6;
        }
        break;
    case 0x29:
        if (SNTEND_IsEnd() == 1) {
            value = GLB_DATA->unk0;
            value += work->unk1C;
            if (value > 999998) {
                GLB_DATA->unk0 = 999999;
            } else {
                GLB_DATA->unk0 = value;
            }
            ComonNaibu_SetKakutokuExp(work->unk18);
            i = 0;
            do {
                if (work->unkC[i] == 0xFFFF) {
                    break;
                }
                item = work2->unkC[i];
                Naibu_ItemZogen(item, work->unk12[i]);
                if (GLB_DATA->unk22FC[item].unk1F == 2 && GLB_DATA->unkF6A8[GLB_DATA->unk22FC[item].unk20].unk0 == 0) {
                    for (j = 0; j < work->unk12[i]; j++) {
                        Naibu_SetStockUnitParts(-1, 9, item);
                    }
                }
                i++;
            } while (i < 3);
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    j = GLB_DATA->unkB89[i];
                    GLB_DATA->unkB90[j].unk8 &= 0x41;
                    GLB_DATA->unkB90[j].unk1 = 10;
                    GLB_DATA->unkB90[j].unk6 &= 0x30;
                    if ((s16)GLB_DATA->unkB90[j].unk4 == 0) {
                        GLB_DATA->unkB90[j].unk8 &= 0xFFFFFFBF;
                        GLB_DATA->unkB90[j].unk4 = 1;
                    }
                }
            }
            for (i = 0; i < 5; i++) {
                value = GLB_DATA->unk12F60[i].unk0;
                if (value != 0xFFFF) {
                    if (value < 0x100) {
                        EvtSetHairetsu(0x67, value, 1);
                    } else {
                        EvtSetHairetsu(0x68, value - 0x100, 1);
                    }
                }
            }
            work->result = 4;
            work->state = 0x2A;
        }
        break;
    case 0x2A:
        if ((value = SNTZENEIW_IsEnd()) == 1 && SNTKOEIW_IsEnd() == 1) {
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk1 = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk15;
                }
            }
            if (work->result == 5) {
                work->state = 0x2C;
            } else if (work->result == 6) {
                work->state = 0x2D;
            } else {
                work->state = 0x2B;
            }
        }
        break;
    case 0x2B:
        if (SEM_CheckEndSentoEnshutsu() == 1) {
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRV_FadeOut((s8)work->unk40, 15);
            }
            SEM_EndSentoEnshutsuCamera();
            work->state = 0x2E;
        }
        break;
    case 0x2C:
        if (SEM_CheckEndSentoEnshutsu() == 1) {
            SNDDRV_FadeOut((s8)work->unk40, 15);
            SEM_EndSentoEnshutsuCamera();
            GAMEOVER_End();
            work->state = 0x2E;
        }
        break;
    case 0x2D:
        if (SEM_CheckEndSentoEnshutsu() == 1) {
            if (GLB_DATA->unk22D21 == 0 && EvtGetHairetsu(0x66, 0) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk22878, 15);
            }
            if (EvtGetHairetsu(0x66, 1) == 0) {
                SNDDRV_FadeOut(GLB_DATA->unk2287C, 15);
            }
            SEM_EndSentoEnshutsuCamera();
            EDEF_EndEffectBreak();
            work->state = 0x2E;
        }
        break;
    case 0x2E:
        GLB_DATA->unk12F52 = 0;
        GLB_DATA->unk12F53 = 0xFF;
        GLB_DATA->unk12F5E = 0xFF;
        for (i = 0; i < 5; i++) {
            GLB_DATA->unk12F54[i] = 0xFFFF;
        }
        WINCMN_DelTexture();
        SND_StopAllSE();
        EVMF_ExitMsg();
        work->state = 0x2F;
        break;
    case 0x2F:
        if (sentoKekka != 2) {
            work->state = 0x30;
        } else {
            work->state = 0xFE;
        }
        break;
    case 0x30:
        if (func_0051D610(work, 1) == 4) {
            work->state = 0xFE;
        }
        break;
    case 0xFE:
        GLB_DATA->unk12F53 = 0xFF;
        break;
    }
}

/* from ovl/sento/work/n003/func_00520218.c */
/* Sets a per-unit flag byte (kind 2 -> byte 0, kind 4 -> byte 1) to 3 for a party member or enemy; hangs on an invalid unit number. */
void func_00520218(u8 id, s8 kind)
{
    s32 side;
    u8 slot;

    if (id >= 11) {
        for (;;) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    }
    switch (kind) {
    case 2:
        D_005DD808[slot][0] = 3;
        break;
    case 4:
        D_005DD808[slot][1] = 3;
        break;
    }
}

/* from ovl/sento/work/n003/func_005202F0.c */
/* Sets a per-unit flag byte (kind 0 -> byte 0 = 5, kind 1 -> byte 1 = 3, kind 2 -> byte 2 = 1) for a party member or enemy; hangs on an invalid unit number. */
void func_005202F0(u8 id, s8 kind)
{
    s32 side;
    u8 slot;

    if (id >= 11) {
        for (;;) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    }
    switch (kind) {
    case 0:
        D_005DD820[slot][0] = 5;
        break;
    case 1:
        D_005DD820[slot][1] = 3;
        break;
    case 2:
        D_005DD820[slot][2] = 1;
        break;
    }
}

/* from ovl/sento/work/n004/func_005203F8.c */
/* Checks whether unit id's equipped weapons/parts allow technique techNo: 0 = usable, -1 = not usable. */
s32 func_005203F8(u8 id, u16 techNo)
{
    u16 items[8];
    u16 kinds[8];
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    GlbPartEntry *part;
    GlbRecBFA8 *info;
    u16 msKind;
    u16 infoA;
    u16 infoB;
    s32 side;
    s32 count;
    s32 found;
    s32 i;
    u8 type;
    GlbData *glb;

    if (techNo >= 0x6F) {
        for (;;) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0];
        count = SentoNaibu_GetSobiBuki(id, items, kinds);
        part = ms->unk22;
    } else if (side == 2) {
        msKind = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2;
        count = SentoNaibu_GetSobiBuki(id, items, kinds);
        teki = &GLB_DATA->unk1BAE8[msKind];
        part = teki->unk22;
    } else {
        return -1;
    }

    glb = GLB_DATA;
    switch (glb->unk12024[techNo].unk19) {
    case 0:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unkE == 0 && (info->unkF == 1 || info->unkF == 2)) {
                return 0;
            }
        }
        break;
    case 1:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unkE == 0) {
                if (info->unkF == 1) {
                    return 0;
                }
                if (info->unkF == 3) {
                    return 0;
                }
            }
        }
        break;
    case 2:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 4) {
                type = info->unkF;
                if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                    return 0;
                }
            }
        }
        break;
    case 3:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 5) {
                type = info->unkF;
                if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                    return 0;
                }
            }
        }
        break;
    case 4:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 6) {
                type = info->unkF;
                if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                    return 0;
                }
            }
        }
        break;
    case 5:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            type = info->unkF;
            if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                return 0;
            }
        }
        break;
    case 6:
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk0 < 4 && (u32)(info->unkF - 5) < 0xC) {
                return 0;
            }
        }
        break;
    case 7:
        found = 0;
        for (i = 0; i < 6; i++) {
            if (part[i].type == 0xFFFF) {
                continue;
            }
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[i].part].unk20];
            if (part[i].type == 3 && (info->unkF == 0x1E || part[i].part == 0x1BD)) {
                if (found) {
                    return 0;
                }
                found = 1;
            }
            if (part[i].type == 4 && (u32)(part[i].part - 0x19C) < 0x22) {
                if (found) {
                    return 0;
                }
                found = 1;
            }
        }
        break;
    case 8:
        if (side == 1) {
            infoB = glb->unk22FC[ms->unk52[4]].unk20;
            infoA = glb->unk22FC[ms->unk52[3]].unk20;
        } else if (LDMS_CheckEnemyMS(msKind) == 0) {
            infoB = glb->unk22FC[teki->unk3A[4]].unk20;
            infoA = glb->unk22FC[teki->unk3A[3]].unk20;
        } else {
            return 0;
        }
        for (i = 0; i < count; i++) {
            if (kinds[i] >= 3 && kinds[i] <= 4
                && (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20].unk10 & 1)) {
                return -1;
            }
        }
        if (GLB_DATA->unkF6A8[infoB].unk10 & 0x40000000) {
            return -1;
        }
        return (GLB_DATA->unkF6A8[infoA].unk10 & 0x40000000) ? -1 : 0;
    case 9:
        found = 0;
        for (i = 0; i < count; i++) {
            if (kinds[i] >= 3 && kinds[i] <= 4) {
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
                type = info->unkF;
                if ((type >= 0x11 && type <= 0x18) || (type >= 0x1F && type <= 0x22)) {
                    if (found) {
                        return 0;
                    }
                    found = 1;
                }
            }
        }
        break;
    case 10:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if ((u32)(info->unkF - 5) < 0xC) {
                if (found) {
                    return 0;
                }
                found = 1;
            }
        }
        break;
    case 11:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            type = info->unkF;
            if ((type >= 0x11 && type <= 0x18) || (type >= 0x1F && type <= 0x22)) {
                if (found == 2) {
                    return 0;
                } else if (found == 1) {
                    found = 2;
                } else {
                    found = 1;
                }
            }
        }
        break;
    case 12:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            type = info->unkF;
            if ((type >= 5 && type <= 0x1A) || (type >= 0x1F && type <= 0x22) || type == 0x24) {
                if (found == 3) {
                    return 0;
                } else if (found == 2) {
                    found = 3;
                } else if (found == 1) {
                    found = 2;
                } else {
                    found = 1;
                }
            }
        }
        break;
    case 13:
        found = 0;
        for (i = 0; i < count; i++) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
            if (info->unk4 != 0) {
                if (found == 3) {
                    return 0;
                } else if (found == 2) {
                    found = 3;
                } else if (found == 1) {
                    found = 2;
                } else {
                    found = 1;
                }
            }
        }
        break;
    case 18:
        for (i = 0; i < count; i++) {
            if (kinds[i] == 0) {
                return 0;
            }
        }
        break;
    case 19:
        for (i = 0; i < count; i++) {
            if (ComonNaibu_NaizoKakutoChk(items[i]) != 0) {
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[items[i]].unk20];
                if (info->unkF == 0) {
                    return 0;
                }
                if (info->unkF == 4) {
                    return 0;
                }
            }
        }
        break;
    case 0xFF:
        return 0;
    default:
        return -1;
    }
    return -1;
}

/* from ovl/sento/work/n004/func_00520F18.c */
/* Returns 0 for the special items 0x3B..0x3E, 1 for every other item. */
s32 func_00520F18(u16 itemNo)
{
    if (itemNo - 0x3B < 2U || itemNo == 0x3E || itemNo == 0x3D) {
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/n004/KogekiKanoBukiChk.c */
/* Returns whether weapon item itemNo can be used for an attack (non-weapon items always can). */
s32 KogekiKanoBukiChk(u16 itemNo)
{
    if (itemNo - 0x19C < 0x22U) {
        return GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20].unk4 != 0;
    }
    return 1;
}

/* from ovl/sento/work/n005/SentoNaibu_Init.c */
/* Resets the battle-internal per-unit tables: MS/character turns, counters, flags and the enemies' max charge (10). */
void SentoNaibu_Init(void)
{
    s32 i;
    s32 j;

    for (i = 0; i < 11; i++) {
        for (j = 0; j < 2; j++) {
            D_005DD808[i][j] = 0xFF;
        }
        for (j = 0; j < 4; j++) {
            D_005DD820[i][j] = 0xFF;
        }
        D_005DD850[i] = 0;
        for (j = 0; j < 10; j++) {
            D_005DD880[i][j] = 0;
        }
    }
    for (i = 0; i < 5; i++) {
        D_005DD8F0[i] = 10;
    }
}

/* from ovl/sento/work/n005/RpgNaibu_GetMikataData.c */
/* Gets pointers to a party member's character record and its MS records (out[0..2]); returns 0, or -1 if the unit is not a party member. */
s32 RpgNaibu_GetMikataData(u8 id, void **out)
{
    u8 chara;

    if (TekiMikataHantei(id) == 1) {
        chara = GLB_DATA->unkB89[id];
        out[0] = &GLB_DATA->unkB90[chara];
        out[1] = &GLB_DATA->unk1880[GLB_DATA->unkB90[chara].unk0];
        out[2] = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[chara].unk0];
        return 0;
    }
    return -1;
}

/* from ovl/sento/work/n005/RpgNaibu_GetTekiData.c */
/* Gets pointers to an enemy's battle record and its type records (out[0..2]); returns 0, or -1 if the unit is not an enemy. */
s32 RpgNaibu_GetTekiData(u8 id, void **out)
{
    u16 kind;

    if (TekiMikataHantei(id) == 2) {
        id -= 6;
        kind = GLB_DATA->unk12F60[id].unk0;
        out[0] = &GLB_DATA->unk12F60[id];
        out[1] = &GLB_DATA->unk144C8[GLB_DATA->unk12FB0[kind].unk4];
        out[2] = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[kind].unk2];
        return 0;
    }
    return -1;
}

/* from ovl/sento/work/n005/SentoNaibu_DelMsTurn.c */
/* Clears a unit's pending MS turn: kind 2 clears slot 0, kind 4 slot 1, kind 0x16 both (party members are indexed by character). */
void SentoNaibu_DelMsTurn(u8 id, s8 kind)
{
    s32 side;
    u8 idx;

    if (id >= 11) {
        while (1) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        idx = GLB_DATA->unkB89[id];
    } else if (side == 2) {
        idx = id;
    } else {
        return;
    }
    switch (kind) {
    case 2:
        D_005DD808[idx][0] = 0xFF;
        break;
    case 4:
        D_005DD808[idx][1] = 0xFF;
        break;
    case 0x16:
        D_005DD808[idx][0] = 0xFF;
        D_005DD808[idx][1] = 0xFF;
        break;
    default:
        while (1) {
        }
    }
}

/* from ovl/sento/work/n005/SentoNaibu_DelCharTurn.c */
/* Clears a unit's pending character turn: kinds 0-2 clear that slot, kind 10 clears all four (party members are indexed by character). */
void SentoNaibu_DelCharTurn(u8 id, s8 kind)
{
    s32 side;
    u8 idx;

    if (id >= 11) {
        while (1) {
        }
    }
    side = TekiMikataHantei(id);
    if (side == 1) {
        idx = GLB_DATA->unkB89[id];
    } else if (side == 2) {
        idx = id;
    }
    switch (kind) {
    case 0:
        D_005DD820[idx][0] = 0xFF;
        break;
    case 1:
        D_005DD820[idx][1] = 0xFF;
        break;
    case 2:
        D_005DD820[idx][2] = 0xFF;
        break;
    case 10:
        D_005DD820[idx][0] = 0xFF;
        D_005DD820[idx][1] = 0xFF;
        D_005DD820[idx][2] = 0xFF;
        D_005DD820[idx][3] = 0xFF;
        break;
    default:
        while (1) {
        }
    }
}

/* from ovl/sento/work/n005/SentoNaibu_GetNowCharge.c */
/* Returns the current charge of a party member or enemy (-1 if the unit does not exist). */
s32 SentoNaibu_GetNowCharge(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
    }
    if (side == 2) {
        id -= 6;
        return NAIBU_DATA->teki[id].charge;
    }
    return -1;
}

/* from ovl/sento/work/n005/SentoNaibu_GetMaxCharge.c */
/* Returns the maximum charge of a unit: always 10 for party members, the per-enemy value for enemies, -1 if the unit does not exist. */
s32 SentoNaibu_GetMaxCharge(u8 id)
{
    s32 side = TekiMikataHantei(id);

    if (side == 1) {
        return 10;
    }
    if (side == 2) {
        id -= 6;
        return D_005DD8F0[id];
    }
    return -1;
}

/* from ovl/sento/work/n005/SentoNaibu_SetMaxCharge.c */
/* Sets an enemy's maximum charge (must be < 100; party members cannot be set). Returns 0, or -1 if the unit does not exist. */
s32 SentoNaibu_SetMaxCharge(u8 id, u8 charge)
{
    s32 side;

    if (charge < 100) {
        side = TekiMikataHantei(id);
        if (side == 2) {
            D_005DD8F0[id - 6] = charge;
            return 0;
        }
        if (side == 1) {
            while (1) {
            }
        }
        return -1;
    }
    while (1) {
    }
}

/* from ovl/sento/work/n006/SentoNaibu_ChargeZogen.c */
/* Adds delta to a unit's charge gauge, clamped to 0..max; returns the new charge (-1 for a bad id). */
s32 SentoNaibu_ChargeZogen(u8 id, s32 delta)
{
    s32 maxCharge = SentoNaibu_GetMaxCharge(id);
    s32 side = TekiMikataHantei(id);
    s8 *charge;
    s32 value;

    if (side == 1) {
        charge = (s8 *)&GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk1;
    } else if (side == 2) {
        charge = (s8 *)&GLB_DATA->unk12F60[id - 6].unk8;
    } else {
        return -1;
    }
    value = *charge;
    value += delta;
    if (maxCharge < value) {
        *charge = maxCharge;
    } else if (value < 0) {
        *charge = 0;
    } else {
        *charge = value;
    }
    return *charge;
}

/* from ovl/sento/work/q0006/SentoNaibu_GetSobiBuki.c */
/* Lists the weapons a unit can attack with (weapon numbers in bukiList, mount positions in posList, 0xFFFF-terminated); returns their number (-1 for a bad id). */
s32 SentoNaibu_GetSobiBuki(u8 id, u16 *bukiList, u16 *posList)
{
    s32 side = TekiMikataHantei(id);
    GlbPartEntry *parts;
    u16 msNo;
    s32 sobi0;
    s32 sobi3;
    s32 sobi4;
    u16 buki;
    s32 count;
    s32 i;

    if (side == 1) {
        msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0;
        parts = GLB_DATA->unk1DA8[msNo].unk22;
        sobi0 = GLB_DATA->unk1DA8[msNo].unk52[0];
        sobi3 = GLB_DATA->unk1DA8[msNo].unk52[3];
        sobi4 = GLB_DATA->unk1DA8[msNo].unk52[4];
    } else if (side == 2) {
        id -= 6;
        msNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id].unk0].unk2;
        parts = GLB_DATA->unk1BAE8[msNo].unk22;
        for (i = 0; i < 6 && parts[i].type != 0xFFFF; i++) {
            bukiList[i] = parts[i].part;
            posList[i] = parts[i].type;
        }
        return i;
    } else {
        return -1;
    }

    if (bukiList == NULL) {
        count = 0;
        for (i = 0; i < 6; i++) {
            if (parts[i].type != 0xFFFF) {
                count++;
            }
        }
        return count;
    }
    count = 0;
    for (i = 0; i < 6 && (buki = parts[i].part) != 0xFFFF; i++) {
        if (buki >= 0x19C && buki < 0x1BE) {
            if (KogekiKanoBukiChk(parts[i].part) != 0) {
                bukiList[count] = buki;
                posList[count] = parts[i].type;
                count++;
            } else if (parts[i].type == 3) {
                if (sobi3 != 0xFFFF) {
                    buki = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi3].unk20].unkE;
                    if (buki != 0xFFFF && ComonNaibu_NaizoKakutoChk(buki) == 0) {
                        bukiList[count] = buki;
                        posList[count] = parts[i].type;
                        count++;
                    }
                }
            } else if (parts[i].type == 4) {
                if (sobi4 != 0xFFFF) {
                    buki = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi4].unk20].unkE;
                    if (buki != 0xFFFF && ComonNaibu_NaizoKakutoChk(buki) == 0) {
                        bukiList[count] = buki;
                        posList[count] = parts[i].type;
                        count++;
                    }
                }
            }
        } else if (ComonNaibu_NaizoKakutoChk(parts[i].part) == 0) {
            bukiList[count] = buki;
            posList[count] = parts[i].type;
            count++;
        } else if (side != 1 || ComonNaibu_NackleSobiChk(&GLB_DATA->unk1DA8[msNo]) >= 0) {
            bukiList[count] = buki;
            posList[count] = parts[i].type;
            count++;
        }
    }

    if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi0].unk20].unkE != 0xFFFF) {
        buki = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[sobi0].unk20].unkE;
        side = 0; /* reused as the 'already listed' flag */
        for (i = 0; i < 6; i++) {
            if (buki == parts[i].part) {
                side = 1;
                break;
            }
        }
        if (!side) {
            bukiList[count] = buki;
            posList[count] = 5;
            count++;
        }
    }
    if (count < 7) {
        ((s16 *)bukiList)[count] = -1;
    }
    return count;
}

/* from ovl/sento/work/n006/SentoNaibu_BukiShiyoChk.c */
/* Checks whether a unit can use a weapon now (attack command allowed, special weapon enabled, enough charge): 0 = yes, -1 = no. */
s32 SentoNaibu_BukiShiyoChk(u8 id, u16 bukiNo)
{
    u16 bukiIdx;
    u8 needCharge;
    u8 nowCharge;

    if (SentoNaibu_KogekiCmdChk(id) == -1) {
        return -1;
    }
    bukiIdx = GLB_DATA->unk22FC[bukiNo].unk20;
    needCharge = GLB_DATA->unkBFA8[bukiIdx].unk0;
    nowCharge = SentoNaibu_GetNowCharge(id);
    if (bukiNo >= 0x19C && bukiNo < 0x1BE && GLB_DATA->unkBFA8[bukiIdx].unk4 == 0) {
        return -1;
    }
    return (nowCharge < needCharge) ? -1 : 0;
}

/* from ovl/sento/work/q0006/SentoNaibu_ChargeBukiChk.c */
/* Checks whether a charge skill can be used with a weapon (weapon kind fits the skill, weapon charge cost within the skill level): 0 = yes, -1 = no. */
s32 SentoNaibu_ChargeBukiChk(u8 id, u16 bukiNo, u16 chargeNo)
{
    u16 bukiIdx;
    u8 kind;
    u8 needCharge;

    if (SentoNaibu_KogekiCmdChk(id) == -1) {
        return -1;
    }
    bukiIdx = GLB_DATA->unk22FC[bukiNo].unk20;
    needCharge = GLB_DATA->unkBFA8[bukiIdx].unk0;
    kind = GLB_DATA->unkBFA8[bukiIdx].unkF;
    SentoNaibu_GetNowCharge(id);
    switch (chargeNo) {
    case 0x15:
    case 0x16:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        if (needCharge > 3) {
            return -1;
        }
        return 0;
    case 0x17:
    case 0x18:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        if (needCharge > 4) {
            return -1;
        }
        return 0;
    case 0x19:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        if (needCharge > 5) {
            return -1;
        }
        return 0;
    case 0x1A:
    case 0x1B:
        if (!(kind >= 5 && kind <= 0x1A) && !(kind >= 0x1F && kind <= 0x22)) {
            if (kind != 0x24) {
                return -1;
            }
        }
        return 0;
    case 0x1C:
    case 0x1D:
    case 0x1E:
    case 0x1F:
    case 0x20:
    case 0x21:
    case 0x22:
        if (!(kind >= 5 && kind <= 0x10)) {
            return -1;
        }
        if (needCharge > 3) {
            return -1;
        }
        return 0;
    case 0x31:
    case 0x32:
    case 0x33:
    case 0x34:
    case 0x35:
    case 0x39:
    case 0x3C:
    case 0x3D:
    case 0x3E:
    case 0x3F:
    case 0x40:
    case 0x41:
    case 0x43:
    case 0x44:
    case 0x45:
    case 0x48:
    case 0x49:
    case 0x4C:
    case 0x4D:
    case 0x4F:
    case 0x52:
    case 0x53:
    case 0x55:
    case 0x59:
    case 0x60:
    case 0x64:
    case 0x66:
    case 0x69:
    case 0x6B:
    case 0x6E:
        return 0;
    default:
        return -1;
    }
}

/* from ovl/sento/work/n006/SentoNaibu_SelectBukiTaishoChk.c */
/* Checks whether a unit may attack a target with a weapon (target exists and is not destroyed): 0 = yes, -1 = no. */
s32 SentoNaibu_SelectBukiTaishoChk(u8 id, u8 target, u16 bukiNo)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 i;

    Naibu_GetMsJyotaiIjyo(target, msJyotai);
    if (Naibu_GetCharJyotaiIjyo(target, charJyotai) == -1) {
        return -1;
    }
    if (SentoNaibu_BukiShiyoChk(id, bukiNo) == -1) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        if (msJyotai[i] == 6) {
            return -1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n006/SentoNaibu_GetShutokuCharge.c */
/* Gets the charge skills a unit has learned: copies them (0xFFFF-terminated) to list when given, returns their number (-1 for a bad id). */
s32 SentoNaibu_GetShutokuCharge(u8 id, u16 *list)
{
    s32 side = TekiMikataHantei(id);
    u16 *charge;
    s32 count;
    s32 i;

    if (side == 1) {
        charge = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk58;
    } else if (side == 2) {
        id -= 6;
        charge = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id].unk0].unk4].unk54;
    } else {
        return -1;
    }
    if (list == NULL) {
        count = 0;
        for (i = 0; i < 14; i++) {
            if (charge[i] != 0xFFFF) {
                count++;
            }
        }
        return count;
    }
    count = 0;
    for (i = 0; i < 14; i++) {
        if (charge[i] != 0xFFFF) {
            list[count] = charge[i];
            count++;
        }
    }
    if (count < 14) {
        list[count] = 0xFFFF;
    }
    return count;
}

/* from ovl/sento/work/n006/SentoNaibu_ChargeShiyoChk.c */
/* Checks whether a unit can use a charge skill now (charge command allowed, enough charge, no blocking status): 0 = yes, -1 = no. */
s32 SentoNaibu_ChargeShiyoChk(u8 id, u16 chargeNo)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 side;
    u8 needCharge;
    s32 msCount;
    s32 charCount;
    s32 i;

    side = TekiMikataHantei(id);
    if (side < 0) {
        return -1;
    }
    if (SentoNaibu_ChargeCmdChk(id) == -1) {
        return -1;
    }
    needCharge = GLB_DATA->unk12024[chargeNo].unk18;
    if ((u8)SentoNaibu_GetNowCharge(id) < needCharge) {
        return -1;
    }
    msCount = Naibu_GetMsJyotaiIjyo(id, msJyotai);
    charCount = Naibu_GetCharJyotaiIjyo(id, charJyotai);
    for (i = 0; i < msCount; i++) {
        if (msJyotai[i] == 4) {
            return -1;
        }
        if (msJyotai[i] == 2 && side == 1) {
            return -1;
        }
    }
    for (i = 0; i < charCount; i++) {
        if (charJyotai[i] == 2) {
            return -1;
        }
    }
    return func_005203F8(id, chargeNo);
}

/* from ovl/sento/work/n006/SentoNaibu_SelectChargeTaishoChk.c */
/* Checks whether a unit may use a charge skill on a target (destroyed targets only for skills 0x23, 0x24, 0x27): 0 = yes, -1 = no. */
s32 SentoNaibu_SelectChargeTaishoChk(u8 id, u8 target, u16 chargeNo)
{
    s8 msJyotai[16];

    if (Naibu_GetMsJyotaiIjyo(target, msJyotai) == -1) {
        return -1;
    }
    if (SentoNaibu_ChargeShiyoChk(id, chargeNo) == -1) {
        return -1;
    }
    /* a destroyed target (status 6) only takes the revival-type skills; "while" is what the original compiled from */
    while (msJyotai[0] == 6) {
        if (chargeNo == 0x23 || chargeNo == 0x24 || chargeNo == 0x27) {
            return 0;
        }
        return -1;
    }
    return 0;
}

/* from ovl/sento/work/n007/SentoNaibu_ChargeHangekiChk.c */
/* Returns 1 if the character can counterattack (kinds 0/2/4/6/7 without slot value 0x38), 0 if not, -1 for a bad number. */
s32 SentoNaibu_ChargeHangekiChk(u16 charNo)
{
    GlbRec12024 *chara;
    s32 i;

    if (charNo >= 0x6F) {
        return -1;
    }
    chara = &GLB_DATA->unk12024[charNo];
    switch (chara->unk1A) {
    case 0:
    case 2:
    case 4:
    case 6:
    case 7:
        for (i = 0; i < 3; i++) {
            if (chara->unk1C[i] == 0x38) {
                goto cannot;
            }
        }
        return 1;
    }
cannot:
    return 0;
}

/* from ovl/sento/work/n007/SentoNaibu_GetShutokuTech.c */
/* Counts the usable techniques a unit has learned; with a list, also copies them (0xFFFF-terminated). Returns -1 for no unit. */
s32 SentoNaibu_GetShutokuTech(u8 id, u16 *list)
{
    u16 *tech;
    s32 count;
    s32 i;
    s32 side;

    side = TekiMikataHantei(id);
    if (side == 1) {
        tech = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk20;
    } else if (side != 2) {
        return -1;
    } else {
        id -= 6;
        tech = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id].unk0].unk4].unk1C;
    }
    if (list == NULL) {
        count = 0;
        for (i = 0; i < 28; i++) {
            if (tech[i] != 0xFFFF) {
                if (func_00520F18(tech[i]) != 0) {
                    count++;
                }
            }
        }
    } else {
        count = 0;
        for (i = 0; i < 28; i++) {
            if (tech[i] != 0xFFFF) {
                if (func_00520F18(tech[i]) != 0) {
                    list[count++] = tech[i];
                }
            }
        }
        if (count < 0xE) {
            list[count] = 0xFFFF;
        }
    }
    return count;
}

/* from ovl/sento/work/n007/SentoNaibu_TechShiyoChk.c */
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

/* from ovl/sento/work/q0041/esc_search/SentoNaibu_SelectTechTaishoChk.c */
/* Checks whether a unit can use a technique on a target: 0 = valid target, -1 = not.
 * A confused user (flag 2) may also target the other side for most techniques. The 64-bit konran/one
 * and the "do { } while (0)" around the mask are what the original compiled from (the loop notes keep
 * the conditional move of konran in front of the TP cost lookup). */
s32 SentoNaibu_SelectTechTaishoChk(u8 userNo, u8 targetNo, u16 techNo)
{
    s32 userSide;
    s32 targetSide;
    s32 status;
    u16 flags;
    s64 konran;
    s32 cost;
    s32 slot;
    s64 one;

    userSide = TekiMikataHantei(userNo);
    targetSide = TekiMikataHantei(targetNo);
    if (userSide == -1) {
        return -1;
    }
    if (targetSide == -1) {
        return -1;
    }
    konran = 0;
    if (targetSide == 1) {
        slot = NAIBU_DATA->mikata[targetNo];
        status = NAIBU_DATA->chara[slot].unk8;
    } else {
        slot = targetNo - 6;
        status = NAIBU_DATA->teki[slot].unkC;
    }
    if (userSide == 1) {
        flags = NAIBU_DATA->chara[NAIBU_DATA->mikata[userNo]].flags;
    } else {
        flags = NAIBU_DATA->teki[userNo - 6].flags;
    }
    one = 1;
    do {
        flags &= 2;
    } while (0);
    if (flags) {
        konran = one;
    }
    cost = GLB_DATA->unk116D8[techNo].unk18;
    if (userSide == 1) {
        if (NAIBU_DATA->chara[NAIBU_DATA->mikata[userNo]].tp < cost) {
            return -1;
        }
    } else {
        if (NAIBU_DATA->teki[userNo - 6].tp < cost) {
            return -1;
        }
    }
    switch (techNo) {
    case 0x12: case 0x13: case 0x14: case 0x15: case 0x16: case 0x17: case 0x18: case 0x19:
    case 0x1A: case 0x1B: case 0x1C: case 0x1D: case 0x1E: case 0x1F: case 0x20: case 0x21:
    case 0x22: case 0x23: case 0x24: case 0x25: case 0x26: case 0x27:
        /* own side only (any side when confused) */
        if (userSide == targetSide || konran) {
            return 0;
        }
        break;
    case 0x34: case 0x35: case 0x36: case 0x37: case 0x38:
        if (userSide == targetSide || konran) {
            return 0;
        }
        break;
    case 0x3F: case 0x40: case 0x41:
        if (userSide == targetSide || konran) {
            return 0;
        }
        break;
    case 0x43: case 0x44: case 0x45:
        if (userSide == targetSide || konran) {
            return 0;
        }
        break;
    case 0x39:
        /* party member on an enemy (any target when confused) */
        if ((userSide == 1 && targetSide == 2) || konran) {
            return (status & 0x40) ? -1 : 0;
        }
        return -1;
    case 0x3A:
        return GLB_DATA->unk12F5E ? -1 : 0;
    case 0x28: case 0x2C: case 0x2D: case 0x2E: case 0x2F: case 0x30: case 0x31:
        if (userSide != targetSide || konran) {
            if (status & 0x40) {
                return -1;
            }
            return 0;
        }
        return -1;
    case 0x32:
        /* party member on the party (any target when confused) */
        if ((userSide == targetSide && userSide == 1) || konran) {
            if (status & 0x40) {
                return -1;
            }
            return 0;
        }
        return -1;
    case 0x29: case 0x2A: case 0x2B:
        /* other side only */
        if (userSide != targetSide) {
            if (status & 0x40) {
                return -1;
            }
            return 0;
        }
        return -1;
    case 0x00: case 0x01: case 0x02: case 0x03: case 0x04: case 0x05: case 0x06: case 0x07:
    case 0x08: case 0x09: case 0x0A: case 0x0B: case 0x0C: case 0x0D: case 0x0E: case 0x0F:
    case 0x10: case 0x11: case 0x42:
        /* other side only (any side when confused) */
        if (userSide != targetSide || konran) {
            if (status & 0x40) {
                return -1;
            }
            return 0;
        }
        return -1;
    case 0x33:
        if (status & 0x40) {
            return -1;
        }
        return 0;
    }
    return -1;
}

/* from ovl/sento/work/q0006/SentoNaibu_ItemShiyoChk.c */
/* Checks whether a party member can use an item now: 0 = usable on some target, -1 = not. */
s32 SentoNaibu_ItemShiyoChk(u8 id, u16 itemNo)
{
    s32 i;
    s32 status;
    u16 flags;

    if (TekiMikataHantei(id) == 1) {
        if (NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge > 0) {
            status = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].unk8;
            flags = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].flags;
            if (!(status & 0x10)) {
                if (flags & 4) {
                    return -1;
                }
                for (i = 0; i < 11; i++) {
                    if (SentoNaibu_SelectItemTaishoChk(i, itemNo) == 0) {
                        return 0;
                    }
                }
            }
        }
    }
    return -1;
}

/* from ovl/sento/work/n007/SentoNaibu_SelectItemTaishoChk.c */
/* Checks whether an item can be used on a target: 0 = valid target, -1 = not. */
s32 SentoNaibu_SelectItemTaishoChk(u8 id, u16 itemNo)
{
    s32 side;

    side = TekiMikataHantei(id);
    if (side < 0) {
        return -1;
    }
    switch (itemNo) {
    case 0x354 ... 0x372:
        return 0;
    case 0x374:
        return GLB_DATA->unk12F5E ? -1 : 0;
    case 0x373:
        if (side != 2) {
            return -1;
        }
        id -= 6;
        return (NAIBU_DATA->teki[id].unkC & 0x40) ? -1 : 0;
    }
    return -1;
}

/* from ovl/sento/work/n008/SentoNaibu_SetMsJyotaiIjyo.c */
/* Battle version: gives the unit's MS a status ailment or stat change (stat ups/downs cancel or step each other); returns 1 if applied, 2 if already in effect, 3 if immune, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetMsJyotaiIjyo(u8 no, s8 jyotai)
{
    s32 side;
    u32 *flags;

    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = (u32 *)&GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk8;
    } else if (side == 2) {
        flags = (u32 *)&GLB_DATA->unk12F60[no - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 2:
        if (*flags & 8) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 3) != 0) {
            return 3;
        }
        *flags |= 4;
        func_00520218(no, jyotai);
        return 1;
    case 3:
        if (Naibu_GetMsTokushu(no, 3) == 0) {
            if (!(*flags & 8)) {
                *flags = (*flags & ~4) | 8;
                SentoNaibu_DelMsTurn(no, 2);
                return 1;
            }
        }
        return 2;
    case 4:
        if (*flags & 0x20) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 5) != 0) {
            return 3;
        }
        *flags |= 0x10;
        func_00520218(no, jyotai);
        return 1;
    case 5:
        if (Naibu_GetMsTokushu(no, 5) == 0) {
            if (!(*flags & 0x20)) {
                *flags = (*flags & ~0x10) | 0x20;
                SentoNaibu_DelMsTurn(no, 4);
                return 1;
            }
        }
        return 2;
    case 7:
        switch (*flags & 0x780) {
        case 0x80:
            return 2;
        case 0x200:
            *flags = (*flags & ~0x200) | 0x80;
            return 1;
        case 0x400:
            *flags = (*flags & ~0x400) | 0x200;
            return 1;
        case 0x100:
            *flags &= ~0x100;
            return 1;
        default:
            *flags |= 0x80;
            return 1;
        }
    case 8:
        if (*flags & 0x100) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 0x1E) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x780) {
        case 0x100:
            return 2;
        case 0x80:
            *flags &= ~0x80;
            return 1;
        case 0x200:
            *flags = (*flags & ~0x200) | 0x400;
            return 1;
        case 0x400:
            *flags = (*flags & ~0x400) | 0x100;
            return 1;
        default:
            *flags |= 0x100;
            return 1;
        }
    case 9:
        switch (*flags & 0x780) {
        case 0x80:
            return 3;
        case 0x200:
            return 2;
        case 0x400:
            *flags &= ~0x400;
            return 1;
        case 0x100:
            *flags = (*flags & ~0x100) | 0x400;
            return 1;
        default:
            *flags |= 0x200;
            return 1;
        }
    case 10:
        if (Naibu_GetMsTokushu(no, 0x1E) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x780) {
        case 0x80:
            *flags = (*flags & ~0x80) | 0x200;
            return 1;
        case 0x100:
            return 3;
        case 0x200:
            *flags &= ~0x200;
            return 1;
        case 0x400:
            return 2;
        default:
            *flags |= 0x400;
            return 1;
        }
    case 11:
        if (*flags & 0x800) {
            return 2;
        }
        switch (*flags & 0x7800) {
        case 0x800:
            return 2;
        case 0x2000:
            *flags = (*flags & ~0x2000) | 0x800;
            return 1;
        case 0x4000:
            *flags = (*flags & ~0x4000) | 0x2000;
            return 1;
        case 0x1000:
            *flags &= ~0x1000;
            return 1;
        default:
            *flags |= 0x800;
            return 1;
        }
    case 12:
        if (*flags & 0x1000) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 0x1F) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x7800) {
        case 0x1000:
            return 2;
        case 0x800:
            *flags &= ~0x800;
            return 1;
        case 0x2000:
            *flags = (*flags & ~0x2000) | 0x4000;
            return 1;
        case 0x4000:
            *flags = (*flags & ~0x4000) | 0x1000;
            return 1;
        default:
            *flags |= 0x1000;
            return 1;
        }
    case 13:
        switch (*flags & 0x7800) {
        case 0x800:
            return 3;
        case 0x2000:
            return 2;
        case 0x4000:
            *flags &= ~0x4000;
            return 1;
        case 0x1000:
            *flags = (*flags & ~0x1000) | 0x4000;
            return 1;
        default:
            *flags |= 0x2000;
            return 1;
        }
    case 14:
        if (Naibu_GetMsTokushu(no, 0x1F) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x7800) {
        case 0x800:
            *flags = (*flags & ~0x800) | 0x2000;
            return 1;
        case 0x1000:
            return 3;
        case 0x2000:
            *flags &= ~0x2000;
            return 1;
        case 0x4000:
            return 2;
        default:
            *flags |= 0x4000;
            return 1;
        }
    case 15:
        if (!(*flags & 0x8000)) {
            switch (*flags & 0x78000) {
            case 0x8000:
                return 2;
            case 0x20000:
                *flags = (*flags & ~0x20000) | 0x8000;
                return 1;
            case 0x40000:
                *flags = (*flags & ~0x40000) | 0x20000;
                return 1;
            case 0x10000:
                *flags &= ~0x10000;
                return 1;
            default:
                *flags |= 0x8000;
                return 1;
            }
        }
        return 2;
    case 16:
        if (*flags & 0x10000) {
            return 2;
        }
        if (Naibu_GetMsTokushu(no, 0x20) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x78000) {
        case 0x10000:
            return 2;
        case 0x8000:
            *flags &= ~0x8000;
            return 1;
        case 0x20000:
            *flags = (*flags & ~0x20000) | 0x40000;
            return 1;
        case 0x40000:
            *flags = (*flags & ~0x40000) | 0x10000;
            return 1;
        default:
            *flags |= 0x10000;
            return 1;
        }
    case 17:
        switch (*flags & 0x78000) {
        case 0x8000:
            return 3;
        case 0x20000:
            return 2;
        case 0x40000:
            *flags &= ~0x40000;
            return 1;
        case 0x10000:
            *flags = (*flags & ~0x10000) | 0x40000;
            return 1;
        default:
            *flags |= 0x20000;
            return 1;
        }
    case 18:
        if (Naibu_GetMsTokushu(no, 0x20) != 0) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 0x21) != 0) {
            return 3;
        }
        switch (*flags & 0x78000) {
        case 0x8000:
            *flags = (*flags & ~0x8000) | 0x20000;
            return 1;
        case 0x10000:
            return 3;
        case 0x20000:
            *flags &= ~0x20000;
            return 1;
        case 0x40000:
            return 2;
        default:
            *flags |= 0x40000;
            return 1;
        }
    default:
        for (;;) {
        }
    }
}

/* from ovl/sento/work/n009/SentoNaibu_SetMsJyotaiKaijyo.c */
/* Battle version: cures one MS status ailment or stat change of a unit (20 = ailments 0, 2 and 4, 21 = all stat changes) and clears its turn counter; 1 if cured, 0 if not present, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetMsJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    u32 *flags;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = (u32 *)&GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8;
    } else if (side == 2) {
        flags = (u32 *)&GLB_DATA->unk12F60[id - 6].unkC;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 0x1) {
            *flags &= 0xFFFFFFFE;
            return 1;
        }
        return 0;
    case 1:
        if (*flags & 0x2) {
            *flags &= 0xFFFFFFFD;
            return 1;
        }
        return 0;
    case 2:
        if (*flags & 0x4) {
            *flags &= 0xFFFFFFFB;
            SentoNaibu_DelMsTurn(id, jyotai);
            return 1;
        }
        return 0;
    case 3:
        if (*flags & 0x8) {
            *flags &= 0xFFFFFFF7;
            return 1;
        }
        return 0;
    case 4:
        if (*flags & 0x10) {
            *flags &= 0xFFFFFFEF;
            SentoNaibu_DelMsTurn(id, jyotai);
            return 1;
        }
        return 0;
    case 5:
        if (*flags & 0x20) {
            *flags &= 0xFFFFFFDF;
            return 1;
        }
        return 0;
    case 20:
        if (*flags & 0x15) {
            *flags &= 0xFFFFFFFE;
            *flags &= 0xFFFFFFFB;
            *flags &= 0xFFFFFFEF;
            SentoNaibu_DelMsTurn(id, 2);
            SentoNaibu_DelMsTurn(id, 4);
            return 1;
        }
        return 0;
    case 21:
        if (*flags & 0x7FF80) {
            *flags &= 0xFFF8007F;
            return 1;
        }
        return 0;
    case 8:
        if (*flags & 0x80) {
            *flags &= 0xFFFFFF7F;
            return 1;
        }
        return 0;
    case 9:
        if (*flags & 0x100) {
            *flags &= 0xFFFFFEFF;
            return 1;
        }
        return 0;
    case 10:
        if (*flags & 0x200) {
            *flags &= 0xFFFFFDFF;
            return 1;
        }
        return 0;
    case 11:
        if (*flags & 0x400) {
            *flags &= 0xFFFFFBFF;
            return 1;
        }
        return 0;
    case 12:
        if (*flags & 0x800) {
            *flags &= 0xFFFFF7FF;
            return 1;
        }
        return 0;
    case 13:
        if (*flags & 0x1000) {
            *flags &= 0xFFFFEFFF;
            return 1;
        }
        return 0;
    case 14:
        if (*flags & 0x2000) {
            *flags &= 0xFFFFDFFF;
            return 1;
        }
        return 0;
    case 15:
        if (*flags & 0x4000) {
            *flags &= 0xFFFFBFFF;
            return 1;
        }
        return 0;
    case 16:
        if (*flags & 0x8000) {
            *flags &= 0xFFFF7FFF;
            return 1;
        }
        return 0;
    case 17:
        if (*flags & 0x10000) {
            *flags &= 0xFFFEFFFF;
            return 1;
        }
        return 0;
    case 18:
        if (*flags & 0x20000) {
            *flags &= 0xFFFDFFFF;
            return 1;
        }
        return 0;
    case 19:
        if (*flags & 0x40000) {
            *flags &= 0xFFFBFFFF;
            return 1;
        }
        return 0;
    case 6:
        if (*flags & 0x40) {
            *flags &= 0xFFFFFFBF;
            return 1;
        }
        return 0;
    default:
        for (;;) {
        }
    }
}

/* from ovl/sento/work/n009/SentoNaibu_SetCharJyotaiIjyo.c */
/* Battle version: gives the unit's pilot a status ailment (0-2 also start its turn counter, 8 is a separate flag); 1 if set, 2 if already set, 3 if immune or blocked, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetCharJyotaiIjyo(u8 no, s8 jyotai)
{
    s32 side;
    u16 *flags;

    side = TekiMikataHantei(no);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[no - 6].unkA;
    } else {
        return -1;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 0x104) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 3;
        }
        *flags |= 1;
        func_005202F0(no, 0);
        return 1;
    case 1:
        if (*flags & 0x104) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 3;
        }
        *flags |= 2;
        func_005202F0(no, 1);
        return 1;
    case 2:
        if (*flags & 0x100) {
            return 3;
        }
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 3;
        }
        *flags |= 4;
        func_005202F0(no, 2);
        return 1;
    case 8:
        if (Naibu_GetMsTokushu(no, 7) != 0) {
            return 2;
        }
        if (*flags & 0x100) {
            return 2;
        }
        *flags |= 0x100;
        return 1;
    default:
        for (;;) {
        }
    }
}

/* from ovl/sento/work/n009/SentoNaibu_SetCharJyotaiKaijyo.c */
/* Battle version: cures a pilot status ailment (9 = ailments 0-2 together) and clears its turn counter; 1 if cured, 0 if not present, -1 for an invalid unit; hangs on an unknown ailment. */
s32 SentoNaibu_SetCharJyotaiKaijyo(u8 id, s8 jyotai)
{
    s32 side;
    u16 *flags;

    side = TekiMikataHantei(id);
    if (side == 1) {
        flags = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk6;
    } else if (side == 2) {
        flags = &GLB_DATA->unk12F60[id - 6].unkA;
    } else {
        return -1;
    }
    if (jyotai == 9) {
        if (*flags & 7) {
            *flags &= 0xFFFE;
            SentoNaibu_DelCharTurn(id, 0);
            *flags &= 0xFFFD;
            SentoNaibu_DelCharTurn(id, 1);
            *flags &= 0xFFFB;
            SentoNaibu_DelCharTurn(id, 2);
            return 1;
        }
        return 0;
    }
    switch (jyotai) {
    case 0:
        if (*flags & 1) {
            *flags &= 0xFFFE;
            SentoNaibu_DelCharTurn(id, 0);
            return 1;
        }
        return 0;
    case 1:
        if (*flags & 2) {
            *flags &= 0xFFFD;
            SentoNaibu_DelCharTurn(id, 1);
            return 1;
        }
        return 0;
    case 2:
        if (*flags & 4) {
            *flags &= 0xFFFB;
            SentoNaibu_DelCharTurn(id, 2);
            return 1;
        }
        return 0;
    case 8:
        if (*flags & 0x100) {
            *flags &= 0xFEFF;
            return 1;
        }
        return 0;
    default:
        for (;;) {
        }
    }
}

/* from ovl/sento/work/q0006/SentoNaibu_SentoTokushuChk.c */
/* Returns whether a unit has battle special state `kind` (bits 0-18 in a flag word, 19+ in a byte table); -1 for an invalid unit. */
s32 SentoNaibu_SentoTokushuChk(u8 id, s8 kind)
{
    s32 side;
    u8 slot;

    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    } else {
        return -1;
    }
    if (kind < 19) {
        return D_005DD850[slot] & (1 << kind);
    }
    kind -= 19;
    return D_005DD880[0][slot * 10 + kind] != 0;
}

/* from ovl/sento/work/q0006/SentoNaibu_SetSentoTokushu.c */
/* Gives a unit battle special state `kind` (flag bit, or a turn counter for kinds 19-24); 2 if already set, -1 for an invalid unit. */
s32 SentoNaibu_SetSentoTokushu(u8 id, s8 kind)
{
    s32 side;
    u8 slot;
    s32 idx;

    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    } else {
        return -1;
    }
    if (kind < 19) {
        s32 bit = 1 << kind;
        s32 *flags = &D_005DD850[slot];

        if (*flags & bit) {
            return 2;
        }
        *flags |= bit;
        return 1;
    }

    switch (kind) {
    case 19:
    case 21:
    case 23:
        kind -= 19;
        idx = slot * 10 + kind;
        D_005DD880[0][idx] = 6;
        return 1;
    case 20:
    case 22:
    case 24:
        kind -= 19;
        idx = slot * 10 + kind;
        D_005DD880[0][idx] = 2;
        return 1;
    default:
        for (;;) {
        }
    }
}

/* from ovl/sento/work/q0007/SentoNaibu_SentoTokushuKaijyo.c */
/* Removes battle special state `kind` from a unit (turn-limited kinds also cure the MS ailments they caused); 1 if removed, 0 if not set, -1 for an invalid unit. */
s32 SentoNaibu_SentoTokushuKaijyo(u8 id, s8 kind)
{
    s32 side;
    u8 slot;
    s32 row;
    s32 no; /* the flag bit, then the turn counter index */
    side = TekiMikataHantei(id);
    if (side == 1) {
        slot = NAIBU_DATA->mikata[id];
    } else if (side == 2) {
        slot = id;
    } else {
        return -1;
    }
    if (kind < 19) {
        s32 *flags = &D_005DD850[slot];
        no = 1 << kind;
        if (*flags & no) {
            *flags &= ~no;
            return 1;
        }
        return 0;
    }
    no = kind - 19;
    row = slot * 10;
    switch (kind) {
    case 19:
        return SentoNaibu_SetMsJyotaiKaijyo(id, 16);
    case 20:
    case 22:
        if (D_005DD880[0][row + no] == 0) {
            return 0;
        }
        D_005DD880[0][row + no] = 0;
        return 1;
    case 21:
        if (D_005DD880[0][row + no] != 0) {
            SentoNaibu_SetMsJyotaiKaijyo(id, 16);
            SentoNaibu_SetMsJyotaiKaijyo(id, 8);
            D_005DD880[0][row + no] = 0;
            return 1;
        }
        return 0;
    case 23:
        if (D_005DD880[0][row + no] != 0) {
            SentoNaibu_SetMsJyotaiKaijyo(id, 16);
            SentoNaibu_SetMsJyotaiKaijyo(id, 12);
            SentoNaibu_SetMsJyotaiKaijyo(id, 8);
            D_005DD880[0][row + 23] = 0; /* sic: clears an entry of the next unit */
            return 1;
        }
        return 0;
    case 24:
        if (D_005DD880[0][row + no] == 0) {
            return 0;
        }
        D_005DD880[0][row + no] = 0;
        return 1;
    default:
        for (;;) {
        }
    }
}

/* from ovl/sento/work/n010/SentoNaibu_KogekiCmdChk.c */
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

/* from ovl/sento/work/n010/SentoNaibu_ChargeCmdChk.c */
/* Returns 0 if a unit has learned a charge skill (charge command available), else -1. */
s32 SentoNaibu_ChargeCmdChk(u8 id)
{
    u16 list[16];

    TekiMikataHantei(id);
    if (SentoNaibu_GetShutokuCharge(id, list)) {
        return 0;
    }
    return -1;
}

/* from ovl/sento/work/n010/SentoNaibu_TechCmdChk.c */
/* Returns 0 if a unit has a learned technique it can use now (tech command available), else -1. */
s32 SentoNaibu_TechCmdChk(u8 id)
{
    u16 tech[32];
    s32 num;
    s32 i;

    num = SentoNaibu_GetShutokuTech(id, tech);
    if (num == 0) {
        return -1;
    }
    for (i = 0; i < num; i++) {
        if (func_00520F18(tech[i]) != 0) {
            return 0;
        }
    }
    return -1;
}

/* from ovl/sento/work/n010/SentoNaibu_ItemCmdChk.c */
/* Returns 0 if a party member can use the item command (any item in stock), else -1; enemies never can. */
s32 SentoNaibu_ItemCmdChk(u8 id)
{
    s32 i;

    if (id >= 6) {
        return -1;
    }
    for (i = 0; i < 0x3D7; i++) {
        if (NAIBU_DATA->itemKosu[i] > 0) {
            return 0;
        }
    }
    return -1;
}

/* from ovl/sento/work/n010/SentoNaibu_BogyoCmdChk.c */
/* Returns 0 if a unit can choose the defend command (charge not negative, no blocking status), else -1. */
s32 SentoNaibu_BogyoCmdChk(u8 id)
{
    s8 msIjyo[16];
    s8 charIjyo[16];
    s32 side;
    s32 charge;
    s32 msNum;
    s32 charNum;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        charge = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
    } else if (side == 2) {
        charge = NAIBU_DATA->teki[id - 6].charge;
    } else {
        return -1;
    }
    if (charge < 0) {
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
    }
    for (i = 0; i < charNum; i++) {
        if (charIjyo[i] == 2) {
            return -1;
        }
    }
    return 0;
}

/* from ovl/sento/work/q0007/SentoNaibu_TameruCmdChk.c */
/* Checks whether a unit may use the "charge" command: 0 if allowed, -1 if its charge is negative, the MS has ailment 4, the pilot has ailment 2, or the unit is invalid. */
s32 SentoNaibu_TameruCmdChk(u8 id)
{
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 side;
    s32 charge;
    s32 msNum;
    s32 charNum;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        charge = NAIBU_DATA->chara[NAIBU_DATA->mikata[id]].charge;
    } else if (side == 2) {
        charge = NAIBU_DATA->teki[id - 6].charge;
    } else {
        return -1;
    }
    if (charge < 0) {
        return -1;
    }
    msNum = Naibu_GetMsJyotaiIjyo(id, msJyotai);
    charNum = Naibu_GetCharJyotaiIjyo(id, charJyotai);
    if (msNum == 0 && charNum == 0) {
        return 0;
    }
    for (i = 0; i < msNum; i++) {
        if (msJyotai[i] == 4) {
            return -1;
        }
    }
    for (i = 0; i < charNum; i++) {
        if (charJyotai[i] == 2) {
            return -1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n010/SentoNaibu_KotaiCmdChk.c */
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

/* from ovl/sento/work/n010/SentoNaibu_NigeruCmdChk.c */
/* Returns 0 if escaping from this battle is allowed (flag byte unk12F5E != 1), else -1. */
s32 SentoNaibu_NigeruCmdChk(void)
{
    if (GLB_DATA->unk12F5E != 1) {
        return 0;
    }
    return -1;
}

/* from ovl/sento/work/n010/SentoNaibu_KotaiJikko.c */
/* Swaps the party slots of two front-line positions (unit change). */
void SentoNaibu_KotaiJikko(u8 a, u8 b)
{
    u8 tmp = NAIBU_DATA->mikata[a];

    NAIBU_DATA->mikata[a] = NAIBU_DATA->mikata[b];
    NAIBU_DATA->mikata[b] = tmp;
}

/* from ovl/sento/work/n011/SentoNaibu_GetKakutoKogeki.c */
/* Returns the melee attack power of a unit with weapon bukiNo, adjusted by the first attack up/down status found. */
s32 SentoNaibu_GetKakutoKogeki(u8 id, u16 bukiNo)
{
    s8 list[16];
    s32 kogeki;
    s32 count;
    s32 change;
    s32 minus;
    s32 i;

    kogeki = Naibu_GetMsKakuto(id);
    if (kogeki < 0) {
        kogeki = 0;
    }
    if (bukiNo != 0x7FFF) {
        if (bukiNo < 983) {
            kogeki += (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[bukiNo].unk20].unk2;
        } else {
            PS2_SysError2("S-Naibu:bukiNo Error %d (GetKakutoKogeki)\n", bukiNo);
        }
    }
    kogeki += Naibu_GetCharKakuto(id);
    count = Naibu_GetMsJyotaiIjyo(id, list);
    minus = 1;
    if (kogeki >= 0) {
        minus = 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 7) {
            change = kogeki / 4;
            if (minus) {
                kogeki -= change;
            } else {
                kogeki += change;
            }
            break;
        }
        if (list[i] == 8) {
            change = kogeki / 4;
            if (minus) {
                kogeki += change;
            } else {
                kogeki -= change;
            }
            break;
        }
        if (list[i] == 9) {
            change = kogeki * 15 / 100;
            if (minus) {
                kogeki -= change;
            } else {
                kogeki += change;
            }
            break;
        }
        if (list[i] == 10) {
            change = kogeki * 15 / 100;
            if (minus) {
                kogeki += change;
            } else {
                kogeki -= change;
            }
            break;
        }
    }
    return kogeki;
}

/* from ovl/sento/work/n011/SentoNaibu_GetShagekiKogeki.c */
/* Returns the ranged attack power of a unit with weapon bukiNo, adjusted by the first attack up/down status found. */
s32 SentoNaibu_GetShagekiKogeki(u8 id, u16 bukiNo)
{
    s8 list[16];
    s32 kogeki;
    s32 count;
    s32 change;
    s32 minus;
    s32 i;

    kogeki = Naibu_GetMsShageki(id);
    if (kogeki < 0) {
        kogeki = 0;
    }
    kogeki += (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[bukiNo].unk20].unk2;
    kogeki += Naibu_GetCharShageki(id);
    count = Naibu_GetMsJyotaiIjyo(id, list);
    minus = 1;
    if (kogeki >= 0) {
        minus = 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 7) {
            change = kogeki / 4;
            if (minus) {
                kogeki -= change;
            } else {
                kogeki += change;
            }
            break;
        }
        if (list[i] == 8) {
            change = kogeki / 4;
            if (minus) {
                kogeki += change;
            } else {
                kogeki -= change;
            }
            break;
        }
        if (list[i] == 9) {
            change = kogeki * 15 / 100;
            if (minus) {
                kogeki -= change;
            } else {
                kogeki += change;
            }
            break;
        }
        if (list[i] == 10) {
            change = kogeki * 15 / 100;
            if (minus) {
                kogeki += change;
            } else {
                kogeki -= change;
            }
            break;
        }
    }
    return kogeki;
}

/* from ovl/sento/work/n011/SentoNaibu_GetHayasa.c */
/* Returns the speed of a unit (MS speed plus pilot reaction), adjusted by the first speed up/down status found; hangs if the reaction is 0. */
s32 SentoNaibu_GetHayasa(u8 id)
{
    s8 list[16];
    s32 hayasa;
    s32 count;
    s32 change;
    s32 work; /* the pilot's reaction, then the negative-speed flag */
    s32 i;

    hayasa = Naibu_GetMsSpeed(id);
    if (hayasa < 0) {
        hayasa = 0;
    }
    work = Naibu_GetCharHanno(id);
    if (work == 0) {
        while (1) {
        }
    }
    hayasa += work;
    count = Naibu_GetMsJyotaiIjyo(id, list);
    work = 1;
    if (hayasa >= 0) {
        work = 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 15) {
            change = hayasa * 40 / 100;
            if (work) {
                hayasa -= change;
            } else {
                hayasa += change;
            }
            break;
        }
        if (list[i] == 16) {
            change = hayasa * 40 / 100;
            if (work) {
                hayasa += change;
            } else {
                hayasa -= change;
            }
            break;
        }
        if (list[i] == 17) {
            change = hayasa / 5;
            if (work) {
                hayasa -= change;
            } else {
                hayasa += change;
            }
            break;
        }
        if (list[i] == 18) {
            change = hayasa / 5;
            if (work) {
                hayasa += change;
            } else {
                hayasa -= change;
            }
            break;
        }
    }
    return hayasa;
}

/* from ovl/sento/work/n011/SentoNaibu_GetKakutoCritical.c */
/* Returns the melee critical value of a unit: its speed plus the pilot's melee skill. */
s32 SentoNaibu_GetKakutoCritical(u8 id)
{
    s32 hayasa = SentoNaibu_GetHayasa(id);

    return hayasa + (s16)Naibu_GetCharKakuto(id);
}

/* from ovl/sento/work/q0007/SentoNaibu_GetShagekiCritical.c */
/* Critical-hit base value of a unit for shooting attacks: its speed plus the pilot's shooting skill. */
s32 SentoNaibu_GetShagekiCritical(u8 id)
{
    s32 hayasa = SentoNaibu_GetHayasa(id);

    return hayasa + (s16)Naibu_GetCharShageki(id);
}

/* from ovl/sento/work/n011/SentoNaibu_KodoKanoChk.c */
/* Returns 0 if the unit can act this turn, -1 if it cannot (reserve member, invalid unit, or blocked by its flags/status). */
s32 SentoNaibu_KodoKanoChk(u8 id)
{
    s32 side;
    s32 flags;
    u16 status;

    side = TekiMikataHantei(id);
    if (side == 1) {
        if (id >= 3 && id < 6) {
            return -1;
        }
        flags = GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk8;
        status = GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk6;
    } else if (side == 2) {
        id -= 6;
        status = GLB_DATA->unk12F60[id].unkA;
        flags = GLB_DATA->unk12F60[id].unkC;
    } else {
        return -1;
    }
    if (flags & 0x10) {
        return -1;
    }
    if (flags & 0x40) {
        return -1;
    }
    if (status & 4) {
        return -1;
    }
    return 0;
}

/* from ovl/sento/work/n011/SentoNaibu_SetCommand.c */
/* Builds a random attack command for a unit: a random equipped weapon aimed at a random enemy it can reach. */
void SentoNaibu_SetCommand(u8 id, SentoNaibuCmd *cmd)
{
    u16 items[8];
    u16 kinds[8];
    u8 targets[16];
    s32 count;
    s32 num;
    s32 i;
    u16 buki;
    u8 target;

    num = 0;
    count = SentoNaibu_GetSobiBuki(id, items, kinds);
    buki = items[((RND_Godo0() >> 8) * count) >> 24];
    for (i = 6; i < 11; i++) {
        if (SentoNaibu_SelectBukiTaishoChk(id, i, buki) == 0) {
            targets[num] = i;
            num++;
        }
    }
    target = targets[((RND_Godo0() >> 8) * num) >> 24];
    cmd->waza = buki;
    cmd->unk4 = 0xFFFF;
    cmd->kind = 1;
    cmd->target[0] = target;
    for (i = 1; i < 12; i++) {
        cmd->target[i] = 0xFF;
    }
}

/* from ovl/sento/work/n011/SentoNaibu_JyotaiJikko.c */
/* Turn end: counts down the timed status effects of every unit and clears those that run out. */
void SentoNaibu_JyotaiJikko(void)
{
    s32 i;
    s32 j;
    s32 side;
    s32 slot;
    s32 *flags;
    u16 *status;

    for (i = 0; i < 11; i++) {
        side = TekiMikataHantei(i);
        if (side == 1) {
            slot = GLB_DATA->unkB89[i];
            flags = &GLB_DATA->unkB90[slot].unk8;
            status = &GLB_DATA->unkB90[slot].unk6;
        } else if (side == 2) {
            flags = &GLB_DATA->unk12F60[i - 6].unkC;
            status = &GLB_DATA->unk12F60[i - 6].unkA;
            slot = i;
        } else {
            continue;
        }
        if (*flags & 4) {
            if (--D_005DD808[slot][0] == 0) {
                *flags &= 0xFFFFFFFB;
                D_005DD808[slot][0] = 0xFF;
            }
        }
        if (*flags & 0x10) {
            if (--D_005DD808[slot][1] == 0) {
                *flags &= 0xFFFFFFEF;
                D_005DD808[slot][1] = 0xFF;
            }
        }
        if (*status & 1) {
            if (--D_005DD820[slot][0] == 0) {
                *status &= ~1;
                D_005DD820[slot][0] = 0xFF;
            }
        }
        if (*status & 2) {
            if (--D_005DD820[slot][1] == 0) {
                *status &= ~2;
                D_005DD820[slot][1] = 0xFF;
            }
        }
        if (*status & 4) {
            if (--D_005DD820[slot][2] == 0) {
                *status &= ~4;
                D_005DD820[slot][2] = 0xFF;
            }
        }
        for (j = 0; j < 10; j++) {
            if (D_005DD880[slot][j] != 0) {
                if (--D_005DD880[slot][j] == 0) {
                    SentoNaibu_SentoTokushuKaijyo(i, j + 0x13);
                }
            }
        }
    }
}

/* from ovl/sento/work/n011/SentoNaibu_ItemShojiKanoChk.c */
/* Checks which of three items (0xFFFF = none) can still be carried (fewer than 99 in stock, counting duplicates); result[i] = 1 or -1, returns how many can. */
s32 SentoNaibu_ItemShojiKanoChk(u16 *items, s8 *result)
{
    SentoItemStock stock[3];
    s32 count;
    s32 found;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        if (items[i] == 0xFFFF) {
            stock[i].itemNo = -1;
            stock[i].kosu = -1;
        } else {
            stock[i].itemNo = items[i];
            stock[i].kosu = NAIBU_DATA->itemKosu[items[i]];
        }
    }
    count = 0;
    for (i = 0; i < 3; i++) {
        if (items[i] == 0xFFFF) {
            result[i] = -1;
            continue;
        }
        found = 0;
        for (j = i; j < 3; j++) {
            if (stock[j].itemNo >= 0 && (u32)stock[j].kosu < 99 && stock[j].itemNo == items[i]) {
                found = 1;
                stock[j].kosu++;
            }
        }
        if (found) {
            result[i] = 1;
            count++;
        } else {
            result[i] = -1;
        }
    }
    return count;
}

/* from ovl/sento/work/n012/BLGF_BattleLogic.c */
/* Runs the battle logic for a command (normal mode) in a temporary FIFO work area; returns its result byte. */
u8 BLGF_BattleLogic(SentoComd *cmd, s8 *tekiKodo)
{
    s32 handle;
    u8 result;

    handle = FIFO_GetMemory(0xD804, 0x8678);
    FIFO_LockMemory(handle);
    BLGV_man = FIFO_GetAddress(handle);
    memset(BLGV_man, 0, 0x8678);
    BLGV_man->unk8C = 0;
    func_00525598();
    func_00525BD0();
    func_00527268();
    func_00528A40();
    func_00527EA8(cmd, tekiKodo);
    result = BLGV_man->unk3;
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
    return result;
}

/* from ovl/sento/work/n012/BLGF_BattleLogic2.c */
/* Runs the battle logic in the second mode (for the player's commands) in a temporary FIFO work area. */
void BLGF_BattleLogic2(SentoComd *cmd)
{
    s32 handle;

    handle = FIFO_GetMemory(0xD804, 0x8678);
    FIFO_LockMemory(handle);
    BLGV_man = FIFO_GetAddress(handle);
    memset(BLGV_man, 0, 0x8678);
    BLGV_man->unk8C = 1;
    func_00525598();
    func_00525BD0();
    func_00527268();
    func_005282A0(cmd);
    func_00528E98();
    func_00527EA8(&cmd[6], NULL);
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
}

/* from ovl/sento/work/n012/BLGF_InsSortS8.c */
/* Insertion sort of an s8 key array (ascending if order == 1, else descending), moving the s8 values along. */
void BLGF_InsSortS8(s8 *keys, s8 *values, s8 count, s32 order)
{
    s8 i;
    s8 j;
    s8 key;
    s8 value;

    if (order == 1) {
        for (i = 1; i < count; i++) {
            key = keys[i];
            value = values[i];
            for (j = i - 1; j >= 0 && keys[j] >= key; j--) {
                keys[j + 1] = keys[j];
                values[j + 1] = values[j];
            }
            keys[j + 1] = key;
            values[j + 1] = value;
        }
    } else {
        for (i = 1; i < count; i++) {
            key = keys[i];
            value = values[i];
            for (j = i - 1; j >= 0 && keys[j] <= key; j--) {
                keys[j + 1] = keys[j];
                values[j + 1] = values[j];
            }
            keys[j + 1] = key;
            values[j + 1] = value;
        }
    }
}

/* from ovl/sento/work/n012/BLGF_InsSortS32.c */
/* Insertion sort of an s32 key array (ascending if order == 1, else descending), moving the s32 values along. */
void BLGF_InsSortS32(s32 *keys, s32 *values, s32 count, s32 order)
{
    s32 i;
    s32 j;
    s32 key;
    s32 value;

    if (order == 1) {
        for (i = 1; i < count; i++) {
            key = keys[i];
            value = values[i];
            for (j = i - 1; j >= 0 && keys[j] >= key; j--) {
                keys[j + 1] = keys[j];
                values[j + 1] = values[j];
            }
            keys[j + 1] = key;
            values[j + 1] = value;
        }
    } else {
        for (i = 1; i < count; i++) {
            key = keys[i];
            value = values[i];
            for (j = i - 1; j >= 0 && keys[j] <= key; j--) {
                keys[j + 1] = keys[j];
                values[j + 1] = values[j];
            }
            keys[j + 1] = key;
            values[j + 1] = value;
        }
    }
}

/* from ovl/sento/work/n012/BLGF_Rand.c */
/* Random integer in [min, max] (min itself when the range is empty). */
s32 BLGF_Rand(s32 min, s32 max)
{
    if (min >= max) {
        return min;
    }
    return (RND_Godo0() >> 1) % (u32)(max - min + 1) + min;
}

/* from ovl/sento/work/n012/BLGF_PercentTest.c */
/* Chance test: true when a random roll in [0, range) falls in a random window of width percent (wrapping). */
s32 BLGF_PercentTest(s32 range, s32 percent)
{
    s32 start;
    s32 end;
    s32 wrap;
    s32 roll;

    wrap = -1;
    if (percent == 0) {
        return 0;
    }
    if (range < 2) {
        return 1;
    }
    start = BLGF_Rand(0, range - 1);
    end = start + (percent - 1);
    if (end >= range) {
        wrap = end - range;
        end = range - 1;
    }
    roll = BLGF_Rand(0, range - 1);
    if (wrap < 0) {
        if (roll >= start && roll <= end) {
            return 1;
        }
        return 0;
    }
    if (roll <= wrap || roll >= start) {
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/n013/func_00525598.c */
/* Fills the battle logic's member table with the parameters of every active party member (HP, TP, status flags, average attack powers). */
void func_00525598(void)
{
    MikataData data;
    s8 list[0x20];
    BlgMember *m;
    s32 n;
    s32 i;
    s32 j;
    s32 count;
    u16 chara;
    s32 no;
    GlbRec1DA8 *ms;
    s32 type;
    s32 kakutoNum;
    s32 kakutoSum;
    s32 shagekiNum;
    s32 shagekiSum;
    u8 tp;

    n = 0;
    for (i = 0; i < 3; i++) {
        if (RpgNaibu_GetMikataData(i, (void **)&data) < 0) {
            continue;
        }
        if (GLB_DATA->unkB89[i] == 0xFF) {
            continue;
        }
        if (Naibu_MsJyotaiChk(i, 6) == 1) {
            continue;
        }
        m = &BLGV_man->unkA4[n];
        m->id = i;
        m->no = n;
        chara = data.chara->unk0;
        m->charNo = chara;
        m->nowTp = Naibu_GetNowTp(i);
        m->maxTp = Naibu_GetMaxTp(i);
        m->charNo2 = chara;
        m->nowHp = Naibu_GetNowHp(i);
        m->maxHp = Naibu_GetMaxHp(i);
        m->nowCharge = SentoNaibu_GetNowCharge(i);
        m->maxCharge = SentoNaibu_GetMaxCharge(i);
        if (m->maxHp != 0) {
            m->hpRate = m->nowHp * 100 / m->maxHp;
        }
        count = Naibu_GetCharJyotaiIjyo(i, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                m->charaJyotai |= 0x8000;
            } else if (list[j] == 1) {
                m->charaJyotai |= 0x4000;
            } else if (list[j] == 2) {
                m->charaJyotai |= 0x2000;
            } else if (list[j] == 4 || list[j] == 5) {
                m->charaJyotai |= 0x1000;
            } else if (list[j] == 3) {
                m->charaJyotai |= 0x80;
            } else if (list[j] == 6) {
                m->charaJyotai |= 0x40;
            } else if (list[j] == 7) {
                m->charaJyotai |= 0x20;
            } else if (list[j] == 8) {
                m->charaJyotai |= 0x10;
            }
        }
        count = Naibu_GetMsJyotaiIjyo(i, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                m->msJyotai |= 0x80000000;
            } else if (list[j] == 1) {
                m->msJyotai |= 0x40000000;
            } else if (list[j] == 2) {
                m->msJyotai |= 0x20000000;
            } else if (list[j] == 3) {
                m->msJyotai |= 0x10000000;
            } else if (list[j] == 4) {
                m->msJyotai |= 0x8000000;
            } else if (list[j] == 5) {
                m->msJyotai |= 0x4000000;
            } else if (list[j] == 7 || list[j] == 9) {
                m->msJyotai |= 0x800000;
            } else if (list[j] == 8 || list[j] == 10) {
                m->msJyotai |= 0x400000;
            } else if (list[j] == 11 || list[j] == 13) {
                m->msJyotai |= 0x200000;
            } else if (list[j] == 12 || list[j] == 14) {
                m->msJyotai |= 0x100000;
            } else if (list[j] == 15 || list[j] == 17) {
                m->msJyotai |= 0x80000;
            } else if (list[j] == 16 || list[j] == 18) {
                m->msJyotai |= 0x40000;
            }
        }
        ms = data.msRec;
        if (ms->unk74 & 0x3) {
            m->msJyotai |= 0x40000000;
        }
        if (ms->unk74 & 0xC) {
            m->msJyotai |= 0x10000000;
        }
        if (ms->unk74 & 0x30) {
            m->msJyotai |= 0x4000000;
        }
        if (ms->unk74 & 0xC0) {
            m->charaJyotai |= 0x10;
        }
        m->kakutoKogeki = 0;
        m->shagekiKogeki = 0;
        shagekiNum = 0;
        shagekiSum = 0;
        kakutoNum = 0;
        kakutoSum = 0;
        for (j = 0; j < 6; j++) {
            no = data.msRec->unk22[j].part;
            if (no == 0xFFFF) {
                continue;
            }
            if (!(GLB_DATA->unk22FC[no].unk1F & 1)) {
                continue;
            }
            type = BLGF_QueryWeapon(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF);
            if (type < 0) {
                continue;
            }
            if (type == 0) {
                kakutoNum++;
                kakutoSum += SentoNaibu_GetKakutoKogeki(i, no);
            } else {
                shagekiNum++;
                shagekiSum += SentoNaibu_GetShagekiKogeki(i, no);
            }
        }
        if (kakutoNum != 0) {
            m->kakutoKogeki = kakutoSum / kakutoNum;
        }
        if (shagekiNum != 0) {
            m->shagekiKogeki = shagekiSum / shagekiNum;
        }
        m->soko = Naibu_GetMsSoko(i);
        m->chiryoku = Naibu_GetCharChiryoku(i);
        m->seishin = Naibu_GetCharSeishin(i);
        m->hayasa = SentoNaibu_GetHayasa(i);
        for (j = 0; j < 28; j++) {
            no = data.charRec->unk20[j];
            if (no == 0xFFFF) {
                continue;
            }
            if (no < 0x12) {
                continue;
            }
            if (no >= 0x16 && no != 0x34) {
                continue;
            }
            tp = GLB_DATA->unk116D8[no].unk18;
            if (m->nowTp >= tp && m->maxTechTp < tp) {
                m->maxTechTp = tp;
            }
        }
        n++;
    }
    BLGV_man->unk2 = n;
}

/* from ovl/sento/work/q0007/func_00525BD0.c */
/* Fills the battle logic's enemy table with the parameters of every active enemy (HP, TP, status flags, attack powers, weapon lists). */
void func_00525BD0(void)
{
    TekiData data;
    s8 list[0x20];
    BlgManager *man;
    BlgEnemy *e;
    s32 n;
    s32 i;
    s32 j;
    s32 count;
    s32 id;
    GlbRec1BAE8 *ms;
    s32 no; /* weapon part number, then pilot technique number */
    s32 val; /* scratch value: weapon type, then the flag stored to unk45 */
    s32 kakutoNum;
    s32 kakutoSum;
    s32 shagekiNum;
    s32 shagekiSum;
    u8 tp;
    s32 kind;
    s32 tekiNo;
    s32 msNo;
    s32 r;
    u16 *save;

    man = BLGV_man;
    man->turn = Sento_GetSentoTurn() + 1;
    if (man->turn == 1 && man->unk8C == 0) {
        memset(BLGV_save, 0, 0xC0);
    }
    for (i = 0, n = 0; i < 5; i++) {
        id = i + 6;
        if (RpgNaibu_GetTekiData(id, (void **)&data) < 0) {
            continue;
        }
        kind = GLB_DATA->unk12F60[i].unk0;
        if (kind == 0xFFFF) {
            continue;
        }
        r = Naibu_MsJyotaiChk(id, 6);
        if (r == 1) {
            man->unk8A |= r << i;
            continue;
        }
        msNo = GLB_DATA->unk12FB0[kind].unk2;
        e = &BLGV_man->unk158[n];
        e->msNo = msNo;
        e->unkA = GLB_DATA->unk1BAE8[msNo].unk3A[0];
        e->nowHp = Naibu_GetNowHp(id);
        e->maxHp = Naibu_GetMaxHp(id);
        e->nowCharge = SentoNaibu_GetNowCharge(id);
        e->maxCharge = SentoNaibu_GetMaxCharge(id);
        if (e->maxHp != 0) {
            e->hpRate = e->nowHp * 100 / e->maxHp;
        }
        e->id = i;
        e->no = n;
        tekiNo = GLB_DATA->unk12FB0[kind].unk4;
        e->tekiNo = tekiNo;
        e->nowTp = e->maxTp = Naibu_GetMaxTp(id);
        count = Naibu_GetCharJyotaiIjyo(id, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                e->charaJyotai |= 0x8000;
            } else if (list[j] == 1) {
                e->charaJyotai |= 0x4000;
            } else if (list[j] == 2) {
                e->charaJyotai |= 0x2000;
            } else if (list[j] == 4 || list[j] == 5) {
                e->charaJyotai |= 0x1000;
            } else if (list[j] == 3) {
                e->charaJyotai |= 0x80;
            } else if (list[j] == 6) {
                e->charaJyotai |= 0x40;
            } else if (list[j] == 7) {
                e->charaJyotai |= 0x20;
            } else if (list[j] == 8) {
                e->charaJyotai |= 0x10;
            }
        }
        count = Naibu_GetMsJyotaiIjyo(id, list);
        for (j = 0; j < count; j++) {
            if (list[j] == 0) {
                e->msJyotai |= 0x80000000;
            } else if (list[j] == 1) {
                e->msJyotai |= 0x40000000;
            } else if (list[j] == 2) {
                e->msJyotai |= 0x20000000;
            } else if (list[j] == 3) {
                e->msJyotai |= 0x10000000;
            } else if (list[j] == 4) {
                e->msJyotai |= 0x8000000;
            } else if (list[j] == 5) {
                e->msJyotai |= 0x4000000;
            } else if (list[j] == 7 || list[j] == 9) {
                e->msJyotai |= 0x800000;
            } else if (list[j] == 8 || list[j] == 10) {
                e->msJyotai |= 0x400000;
            } else if (list[j] == 11 || list[j] == 13) {
                e->msJyotai |= 0x200000;
            } else if (list[j] == 12 || list[j] == 14) {
                e->msJyotai |= 0x100000;
            } else if (list[j] == 15 || list[j] == 17) {
                e->msJyotai |= 0x80000;
            } else if (list[j] == 16 || list[j] == 18) {
                e->msJyotai |= 0x40000;
            }
        }
        ms = data.ms;
        if (ms->unk5C & 0x3) {
            e->msJyotai |= 0x40000000;
        }
        if (ms->unk5C & 0xC) {
            e->msJyotai |= 0x10000000;
        }
        if (ms->unk5C & 0x30) {
            e->msJyotai |= 0x4000000;
        }
        if (ms->unk5C & 0xC0) {
            e->charaJyotai |= 0x10;
        }
        e->kakutoKogeki = 0;
        e->shagekiKogeki = 0;
        shagekiNum = 0;
        shagekiSum = 0;
        kakutoNum = 0;
        kakutoSum = 0;
        for (j = 0; j < 6; j++) {
            no = data.ms->unk22[j].part;
            if (no == 0xFFFF) {
                continue;
            }
            if (!(GLB_DATA->unk22FC[no].unk1F & 1)) {
                continue;
            }
            val = BLGF_QueryWeapon(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[no].unk20].unkF);
            if (val < 0) {
                continue;
            }
            if (val == 0) {
                kakutoNum++;
                kakutoSum += SentoNaibu_GetKakutoKogeki(id, no);
            } else {
                shagekiNum++;
                shagekiSum += SentoNaibu_GetShagekiKogeki(id, no);
            }
        }
        if (kakutoNum != 0) {
            e->kakutoKogeki = kakutoSum / kakutoNum;
        }
        if (shagekiNum != 0) {
            e->shagekiKogeki = shagekiSum / shagekiNum;
        }
        e->soko = Naibu_GetMsSoko(id);
        e->chiryoku = Naibu_GetCharChiryoku(id);
        e->seishin = Naibu_GetCharSeishin(id);
        e->hayasa = SentoNaibu_GetHayasa(id);
        for (j = 0; j < 28; j++) {
            no = data.kind->unk1C[j];
            if (no == 0xFFFF) {
                continue;
            }
            if (no < 0x12) {
                continue;
            }
            if (no >= 0x16 && no != 0x34) {
                continue;
            }
            tp = GLB_DATA->unk116D8[no].unk18;
            if (e->nowTp >= tp && e->maxTechTp < tp) {
                e->maxTechTp = tp;
            }
        }
        if (man->turn == 1 && man->unk8C == 0) {
            save = D_0060A380[e->id];
            for (j = 0; j < 14; j++) {
                save[j] = (save[j] & 1) | (GLB_DATA->unk144C8[e->tekiNo].unk54[j] << 1);
            }
        }
        e->unk44 = GLB_DATA->unk12FB0[kind].unk11;
        e->unk45 = GLB_DATA->unk12FB0[kind].unk10;
        e->unk46 = GLB_DATA->unk12FB0[kind].unk12;
        e->unk47 = GLB_DATA->unk12FB0[kind].unk13;
        if (e->charaJyotai & 0x4000) {
            e->unk44 = 0;
            val = 1; /* through the scratch variable: a literal 1 here gets hoisted out of the enemy loop */
            e->unk45 = val;
        }
        e->maxWeaponCharge = 0;
        func_005263D0(e, msNo);
        func_005266F8(e, tekiNo);
        func_005269D8(e, tekiNo);
        n++;
    }
    BLGV_man->unk3 = n;
}

/* from ovl/sento/work/n014/func_005263D0.c */
/* Builds an enemy's melee/ranged weapon lists from its MS parts (usable with its charge), shuffles equal-cost ones and picks the list with the dearest weapon. */
void func_005263D0(BlgEnemy *e, s32 msNo)
{
    s32 saved[6];
    s8 keys[6];
    s8 order[6];
    BlgWeaponList *list;
    BlgWeapon *entry;
    u16 weaponNo;
    s32 i;
    s32 j;
    s32 n;
    s32 r;
    s32 type;
    s8 tmp;
    u16 part;
    s32 best;
    s32 bestList;

    for (i = 0; i < 6; i++) {
        part = GLB_DATA->unk1BAE8[msNo].unk22[i].part;
        if (part == 0xFFFF) {
            continue;
        }
        type = -1;
        if (!(GLB_DATA->unk22FC[part].unk1F & 1)) {
            continue;
        }
        weaponNo = GLB_DATA->unk22FC[part].unk20;
        r = BLGF_QueryWeapon(GLB_DATA->unkBFA8[weaponNo].unkF);
        if (r >= 0) {
            if (r == 0) {
                type = 0;
            } else {
                type = 1;
            }
        }
        if (type < 0) {
            continue;
        }
        if (e->maxWeaponCharge < GLB_DATA->unkBFA8[weaponNo].unk0) {
            e->maxWeaponCharge = GLB_DATA->unkBFA8[weaponNo].unk0;
        }
        if (e->nowCharge < GLB_DATA->unkBFA8[weaponNo].unk0) {
            continue;
        }
        list = &e->weapons[type];
        if (list->count < 6) {
            list->entry[list->count].part = part;
            list->entry[list->count].charge = GLB_DATA->unkBFA8[weaponNo].unk0;
            list->entry[list->count].flag = 0;
            if (GLB_DATA->unk1BAE8[msNo].unk22[i].type == 4) {
                list->entry[list->count].flag = 1;
            }
            list->count++;
        }
    }

    bestList = -1;
    best = -1;
    for (i = 0; i < 2; i++) {
        list = &e->weapons[i];
        entry = list->entry;
        if (list->count == 0) {
            continue;
        }
        for (j = 0; j < list->count; j++) {
            keys[j] = entry[j].charge;
            order[j] = j;
            saved[j] = *(s32 *)&entry[j];
        }
        BLGF_InsSortS8(keys, order, list->count, 0);
        for (n = 1; n < list->count && keys[0] == keys[n]; n++) {
        }
        for (j = 0; j < n; j++) {
            r = BLGF_Rand(0, n - 1);
            tmp = order[r];
            order[r] = order[j];
            order[j] = tmp;
        }
        for (j = 0; j < list->count; j++) {
            *(s32 *)&entry[j] = saved[order[j]];
        }
        if (best < entry[0].charge) {
            best = entry[0].charge;
            bestList = i;
        }
    }
    e->bestList = bestList;
}

/* from ovl/sento/work/q0008/func_005266F8.c */
/* Builds an enemy's technique lists by category from its MS's learned techniques, sorts/shuffles them and picks the list with the best priority. */
void func_005266F8(BlgEnemy *e, s32 msNo)
{
    BlgCmd saved[8];
    s8 keys[8];
    s8 order[8];
    BlgTechList *list;
    BlgCmd *cmd;
    s32 i;
    s32 j;
    s32 n;
    s32 r;
    s32 kind;
    s32 effect;
    s8 tmp;
    s32 tech;
    s32 best;
    s32 bestList;

    if (SentoNaibu_TechCmdChk(e->id + 6) < 0) {
        return;
    }
    for (i = 0; i < 28; i++) {
        tech = GLB_DATA->unk144C8[msNo].unk1C[i];
        if (tech == 0xFFFF) {
            continue;
        }
        if (SentoNaibu_TechShiyoChk(e->id + 6, tech) < 0) {
            continue;
        }
        effect = 0xFF;
        kind = func_00526E78(tech, &effect);
        if (kind < 0) {
            continue;
        }
        list = &e->techs[kind];
        if (list->count < 8) {
            cmd = &list->entry[list->count];
            cmd->f.no = tech;
            cmd->f.priority = GLB_DATA->unk116D8[tech].unk18;
            cmd->f.target = BLGF_GetTarget(GLB_DATA->unk116D8[tech].unk1B);
            cmd->f.effect = effect;
            list->count++;
        }
    }

    bestList = -1;
    best = -1;
    for (i = 0; i < 16; i++) {
        list = &e->techs[i];
        cmd = list->entry;
        if (list->count == 0) {
            continue;
        }
        for (j = 0; j < list->count; j++) {
            keys[j] = cmd[j].f.priority;
            order[j] = j;
            saved[j].w[0] = cmd[j].w[0];
            saved[j].w[1] = cmd[j].w[1];
        }
        BLGF_InsSortS8(keys, order, list->count, 0);
        n = list->count;
        if (i < 9 || i > 13) {
            for (j = 0; j < n; j++) {
                r = BLGF_Rand(0, n - 1);
                tmp = order[r];
                order[r] = order[j];
                order[j] = tmp;
            }
        }
        for (j = 0; j < list->count; j++) {
            cmd[j].w[0] = saved[order[j]].w[0];
            cmd[j].w[1] = saved[order[j]].w[1];
        }
        if (best < cmd[0].f.priority) {
            best = cmd[0].f.priority;
            bestList = i;
        }
    }
    e->bestTechs = bestList;
}

/* from ovl/sento/work/q0008/func_005269D8.c */
/* Builds an enemy's charge-skill lists by category (with the weapon to use for each), shuffles equal-priority ones and picks the best list. */
void func_005269D8(BlgEnemy *e, s32 msNo)
{
    BlgCmd saved[14];
    s8 keys[14];
    s8 order[14];
    u8 flag;
    s32 r;
    s32 kind;
    s32 wtype;
    s32 best;
    s32 charge;
    s32 n;
    s32 weapon;
    s32 bestList;
    s32 i;
    s32 j;
    s32 k;
    BlgCmd *cmd;
    BlgChargeList *list;
    s8 tmp;
    s32 effect;
    BlgWeaponList *wlist;
    u16 part;
    s32 noWeapon; /* -1: the skill has no usable weapon list */

    if (SentoNaibu_ChargeCmdChk(e->id + 6) < 0) {
        return;
    }
    for (i = 0; i < 14; i++) {
        charge = GLB_DATA->unk144C8[msNo].unk54[i];
        if (charge == 0xFFFF) {
            continue;
        }
        if (BLGF_QueryHistoryCharge(e, charge, 0) == 1) {
            continue;
        }
        if (e->maxWeaponCharge < GLB_DATA->unk12024[charge].unk18) {
            e->maxWeaponCharge = GLB_DATA->unk12024[charge].unk18;
        }
        if (SentoNaibu_ChargeShiyoChk(e->id + 6, charge) < 0) {
            continue;
        }
        effect = 0xFF;
        kind = func_00526FB8(charge, &effect, &weapon);
        if (kind < 0) {
            continue;
        }
        list = &e->charges[kind];
        if (list->count < 14) {
            cmd = &list->entry[list->count];
            wlist = &list->weapons[list->count];
            cmd->f.no = charge;
            cmd->f.priority = GLB_DATA->unk12024[charge].unk18;
            cmd->f.target = BLGF_GetTarget(GLB_DATA->unk12024[charge].unk1B);
            cmd->f.effect = effect;
            cmd->f.weaponIdx = list->count;
            if (weapon >= 0 && e->weapons[weapon].count == 0) {
                noWeapon = -1;
                weapon = noWeapon;
            }
            wtype = weapon;
            cmd->f.weaponList = wtype;
            if (wtype >= 0) {
                if (wlist->count < 6) {
                    part = e->weapons[wtype].entry[0].part;
                    k = 0;
                    if (wtype == 1) {
                        /* ranged: the first weapon this charge skill can be used with */
                        while (k < e->weapons[wtype].count) {
                            part = e->weapons[wtype].entry[k].part;
                            if (SentoNaibu_ChargeBukiChk(e->id + 6, part, charge) == 0) {
                                break;
                            }
                            k++;
                        }
                        if (k == e->weapons[wtype].count) {
                            k = 0;
                            part = e->weapons[wtype].entry[0].part;
                        }
                    }
                    flag = e->weapons[wtype].entry[k].flag;
                    wlist->entry[wlist->count].part = part;
                    wlist->entry[wlist->count].charge = 0;
                    wlist->entry[wlist->count].flag = flag;
                    wlist->count++;
                }
            } else {
                noWeapon = -1;
                cmd->f.weaponIdx = noWeapon;
            }
            list->count++;
        }
    }

    bestList = -1;
    best = -1;
    for (i = 0; i < 11; i++) {
        list = &e->charges[i];
        if (list->count == 0) {
            continue;
        }
        cmd = list->entry;
        for (j = 0; j < list->count; j++) {
            keys[j] = cmd[j].f.priority;
            order[j] = j;
            saved[j].w[0] = cmd[j].w[0];
            saved[j].w[1] = cmd[j].w[1];
        }
        BLGF_InsSortS8(keys, order, list->count, 0);
        for (n = 1; n < list->count && keys[0] == keys[n]; n++) {
        }
        for (j = 0; j < n; j++) {
            r = BLGF_Rand(0, n - 1);
            tmp = order[r];
            order[r] = order[j];
            order[j] = tmp;
        }
        for (j = 0; j < list->count; j++) {
            cmd[j].w[0] = saved[order[j]].w[0];
            cmd[j].w[1] = saved[order[j]].w[1];
        }
        if (best < cmd[0].f.priority) {
            best = cmd[0].f.priority;
            bestList = i;
        }
    }
    e->bestCharges = bestList;
}

/* from ovl/sento/work/n015/func_00526E78.c */
/* Returns the AI category of a technique (by its type byte in the technique table); optionally the category of its effects. */
s32 func_00526E78(s32 techNo, s32 *effectKind)
{
    s32 kind;

    switch (GLB_DATA->unk116D8[techNo].unk1A) {
    case 0:
        kind = 0;
        break;
    case 1:
    case 16:
    case 17:
        kind = 1;
        break;
    case 2:
        kind = 3;
        goto get_effect;
    case 3:
        kind = 2;
        goto get_effect;
    case 5:
        kind = 4;
        goto get_effect;
    case 4:
        kind = 6;
        goto get_effect;
    case 6:
        kind = 5;
        goto get_effect;
    case 11:
        kind = 8;
        goto get_effect;
    case 12:
        kind = 7;
        goto get_effect;
    case 7:
    case 8:
        switch (techNo) {
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x34:
        case 0x40:
            kind = 0xB;
            break;
        case 0x16:
        case 0x17:
        case 0x41:
            kind = 0xC;
            break;
        case 0x26:
        case 0x27:
        case 0x43:
        case 0x44:
        case 0x45:
            kind = 0xD;
            break;
        default:
            kind = 0xA;
            goto get_effect;
        }
        break;
    case 9:
    case 10:
        kind = 9;
        goto get_effect;
    case 13:
        kind = 0xE;
    get_effect:
        /* techniques with an effect list also report its category */
        if (effectKind != NULL) {
            *effectKind = func_00527128(GLB_DATA->unk116D8[techNo].unk1C, 3);
        }
        break;
    case 14:
        kind = 0xF;
        break;
    default:
        kind = -1;
        break;
    }
    return kind;
}

/* from ovl/sento/work/n015/func_00526FB8.c */
/* Returns the AI category of a charge skill (by its type byte), sets *weaponList to the weapon list it uses (0 melee, 1 ranged, -1 none), optionally the effect category. */
s32 func_00526FB8(s32 chargeNo, s32 *effectKind, s32 *weaponList)
{
    s32 kind;

    *weaponList = -1;
    switch (GLB_DATA->unk12024[chargeNo].unk1A) {
    case 0:
    case 2:
    case 4:
    case 5:
    case 7:
        *weaponList = 0;
        kind = 0;
        break;
    case 1:
    case 3:
    case 8:
        kind = 1;
        *weaponList = 1;
        break;
    case 6:
        switch (chargeNo) {
        case 0x2C:
        case 0x2D:
        case 0x2E:
        case 0x2F:
        case 0x30:
        case 0x36:
        case 0x37:
        case 0x4E:
        case 0x51:
        case 0x63:
            kind = 3;
            *weaponList = 1;
            break;
        default:
            *weaponList = 0;
            kind = 2;
            break;
        }
        break;
    case 14:
        kind = 4;
        goto get_effect;
    case 13:
        kind = 6;
        goto get_effect;
    case 15:
        kind = 5;
        goto get_effect;
    case 12:
        kind = 7;
        goto get_effect;
    case 9:
        kind = 8;
        goto set_weapon;
    case 11:
        kind = 9;
        goto set_weapon;
    case 10:
        kind = 0xA;
    set_weapon:
        switch (chargeNo) {
        case 0x0F:
        case 0x5B:
            *weaponList = 0;
            break;
        case 0x1C:
        case 0x1D:
        case 0x1E:
        case 0x1F:
        case 0x20:
        case 0x21:
        case 0x22:
            *weaponList = 1;
            break;
        }
    get_effect:
        /* charge skills with an effect list also report its category */
        if (effectKind != NULL) {
            *effectKind = func_00527128(GLB_DATA->unk12024[chargeNo].unk1C, 3);
        }
        break;
    default:
        kind = -1;
        break;
    }
    return kind;
}

/* from ovl/sento/work/n015/func_00527128.c */
/* Scans a list of effect codes (0xFF = empty) and returns the category of the first valid one, -1 if none. */
s32 func_00527128(u8 *effects, s32 num)
{
    s32 kind;
    s32 i;

    kind = -1;
    for (i = 0; i < num; i++) {
        if (effects[i] == 0xFF) {
            continue;
        }
        switch (effects[i]) {
        case 0x15:
        case 0x16:
        case 0x29:
            kind = 0;
            break;
        case 0x17:
        case 0x2A:
            kind = 1;
            break;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x2B:
            kind = 2;
            break;
        case 0x1B:
        case 0x1C:
        case 0x2C:
            kind = 3;
            break;
        case 0x23:
            kind = 9;
            break;
        case 0x1D:
            kind = 7;
            break;
        case 0x1E:
            kind = 8;
            break;
        case 0x1F:
            kind = 6;
            break;
        case 0x2D:
            kind = 4;
            break;
        case 0x2E:
            kind = 5;
            break;
        case 0x0C:
        case 0x20:
        case 0x24:
            kind = 0xA;
            break;
        case 0x0D:
        case 0x0E:
        case 0x0F:
        case 0x10:
        case 0x21:
        case 0x25:
            kind = 0xB;
            break;
        case 0x11:
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x22:
        case 0x26:
            kind = 0xC;
            break;
        case 0x00:
        case 0x01:
        case 0x06:
        case 0x07:
            kind = 0xF;
            break;
        case 0x02:
        case 0x03:
        case 0x08:
        case 0x09:
            kind = 0x10;
            break;
        case 0x04:
        case 0x05:
        case 0x0A:
        case 0x0B:
            kind = 0x11;
            break;
        case 0x28:
            kind = 0xD;
            break;
        case 0x2F:
        case 0x3C:
            kind = 0x12;
            break;
        case 0x33:
            kind = 0x13;
            break;
        case 0x32:
            kind = 0x14;
            break;
        case 0x30:
        case 0x36:
        case 0x39:
            kind = 0x15;
            break;
        case 0x31:
        case 0x37:
        case 0x3B:
            kind = 0x16;
            break;
        case 0x38:
            kind = 0x17;
            break;
        case 0x3A:
            kind = 0x18;
            break;
        case 0x34:
            kind = 0x19;
            break;
        case 0x35:
            kind = 0x1A;
            break;
        default:
            kind = 0xFF;
            break;
        }
        if (kind >= 0) {
            break;
        }
    }
    return kind;
}

/* from ovl/sento/work/q0042/func_00527268.c */
/* Collects battle statistics: which member/enemy has the lowest/highest stats, status slots, side averages and damage/speed ratios. */
void func_00527268(void)
{
    BlgManager *man;
    BlgMember *mem;
    BlgEnemy *ene;
    s32 i;
    s32 flags;
    s32 lowHp, lowCharge, lowKakuto, lowShageki, lowSoko, lowChiryoku, lowSeishin, lowHayasa;
    s32 topTechTp, topHp, topKakuto, topShageki, topSoko, topChiryoku, topSeishin, topHayasa;

    man = BLGV_man;

    lowHp = 0x7FFF;
    lowCharge = lowKakuto = lowShageki = lowSoko = lowChiryoku = lowSeishin = lowHayasa = 0x7FFFFFFF;
    topTechTp = 0;
    man->memTopTechTp = -1;
    for (i = 0; i < man->unk2; i++) {
        mem = &BLGV_man->unkA4[i];
        if (mem->nowHp < lowHp) {
            lowHp = mem->nowHp;
            man->memLowHp = i;
        }
        if (mem->nowCharge < lowCharge) {
            lowCharge = mem->nowCharge;
            man->memLowCharge = i;
        }
        if (mem->kakutoKogeki < lowKakuto) {
            lowKakuto = mem->kakutoKogeki;
            man->memLowKakuto = i;
        }
        if (mem->shagekiKogeki < lowShageki) {
            lowShageki = mem->shagekiKogeki;
            man->memLowShageki = i;
        }
        if (mem->soko < lowSoko) {
            lowSoko = mem->soko;
            man->memLowSoko = i;
        }
        if (mem->chiryoku < lowChiryoku) {
            lowChiryoku = mem->chiryoku;
            man->memLowChiryoku = i;
        }
        if (mem->seishin < lowSeishin) {
            lowSeishin = mem->seishin;
            man->memLowSeishin = i;
        }
        if (mem->hayasa < lowHayasa) {
            lowHayasa = mem->hayasa;
            man->memLowHayasa = i;
        }
        if (topTechTp < mem->maxTechTp) {
            topTechTp = mem->maxTechTp;
            man->memTopTechTp = i;
        }
        man->memAvg.hp += mem->nowHp;
        man->memAvg.charge += mem->nowCharge;
        man->memAvg.kakuto += mem->kakutoKogeki;
        man->memAvg.shageki += mem->shagekiKogeki;
        man->memAvg.soko += mem->soko;
        man->memAvg.chiryoku += mem->chiryoku;
        man->memAvg.seishin += mem->seishin;
        man->memAvg.hayasa += mem->hayasa;
    }

    lowHp = 0x7FFF;
    lowCharge = lowKakuto = lowShageki = lowSoko = lowChiryoku = lowSeishin = lowHayasa = 0x7FFFFFFF;
    topTechTp = topHp = topKakuto = topShageki = topSoko = topChiryoku = topSeishin = topHayasa = 0;
    man->eneTopTechTp = -1;
    man->eneJyotaiA[0] = -1;
    man->eneJyotaiA[1] = -1;
    man->eneJyotaiA[2] = -1;
    man->eneJyotaiA[3] = -1;
    man->eneJyotaiA[4] = -1;
    man->eneJyotaiB[0] = -1;
    man->eneJyotaiB[1] = -1;
    man->eneJyotaiB[2] = -1;
    man->eneJyotaiB[3] = -1;
    man->eneFirstA = -1;
    man->eneFirstB = -1;
    for (i = 0; i < man->unk3; i++) {
        ene = &BLGV_man->unk158[i];
        if (ene->nowHp < lowHp) {
            lowHp = ene->nowHp;
            man->eneLowHp = i;
        }
        if (ene->nowCharge < lowCharge) {
            lowCharge = ene->nowCharge;
            man->eneLowCharge = i;
        }
        if (ene->kakutoKogeki < lowKakuto) {
            lowKakuto = ene->kakutoKogeki;
            man->eneLowKakuto = i;
        }
        if (ene->shagekiKogeki < lowShageki) {
            lowShageki = ene->shagekiKogeki;
            man->eneLowShageki = i;
        }
        if (ene->soko < lowSoko) {
            lowSoko = ene->soko;
            man->eneLowSoko = i;
        }
        if (ene->chiryoku < lowChiryoku) {
            lowChiryoku = ene->chiryoku;
            man->eneLowChiryoku = i;
        }
        if (ene->seishin < lowSeishin) {
            lowSeishin = ene->seishin;
            man->eneLowSeishin = i;
        }
        if (ene->hayasa < lowHayasa) {
            lowHayasa = ene->hayasa;
            man->eneLowHayasa = i;
        }
        if (topTechTp < ene->maxTechTp) {
            topTechTp = ene->maxTechTp;
            man->eneTopTechTp = i;
        }
        if (topHp < ene->nowHp) {
            topHp = ene->nowHp;
            man->eneTopHp = i;
        }
        if (topKakuto < ene->kakutoKogeki) {
            topKakuto = ene->kakutoKogeki;
            man->eneTopKakuto = i;
        }
        if (topShageki < ene->shagekiKogeki) {
            topShageki = ene->shagekiKogeki;
            man->eneTopShageki = i;
        }
        if (topSoko < ene->soko) {
            topSoko = ene->soko;
            man->eneTopSoko = i;
        }
        if (topChiryoku < ene->chiryoku) {
            topChiryoku = ene->chiryoku;
            man->eneTopChiryoku = i;
        }
        if (topSeishin < ene->seishin) {
            topSeishin = ene->seishin;
            man->eneTopSeishin = i;
        }
        if (topHayasa < ene->hayasa) {
            topHayasa = ene->hayasa;
            man->eneTopHayasa = i;
        }
        flags = ene->msJyotai & 0xF000;
        if (flags != 0) {
            if (man->eneJyotaiA[0] < 0 && flags == 0x8000) {
                man->eneJyotaiA[0] = i;
            } else if (man->eneJyotaiA[1] < 0 && flags == 0x4000) {
                man->eneJyotaiA[1] = i;
            } else if (man->eneJyotaiA[2] < 0 && flags == 0x2000) {
                man->eneJyotaiA[2] = i;
            } else if (man->eneJyotaiA[3] < 0 && flags == 0x1000) {
                man->eneJyotaiA[3] = i;
            } else if (man->eneJyotaiA[4] < 0) {
                man->eneJyotaiA[4] = i;
            }
        }
        flags = ene->msJyotai & 0xA8000000;
        if (flags != 0) {
            if (man->eneJyotaiB[0] < 0 && flags == 0x80000000) {
                man->eneJyotaiB[0] = i;
            } else if (man->eneJyotaiB[1] < 0 && flags == 0x20000000) {
                man->eneJyotaiB[1] = i;
            } else if (man->eneJyotaiB[2] < 0 && (flags & 0x08000000)) {
                man->eneJyotaiB[2] = i;
            } else if (man->eneJyotaiB[3] < 0) {
                man->eneJyotaiB[3] = i;
            }
        }
        man->eneAvg.hp += ene->nowHp;
        man->eneAvg.charge += ene->nowCharge;
        man->eneAvg.kakuto += ene->kakutoKogeki;
        man->eneAvg.shageki += ene->shagekiKogeki;
        man->eneAvg.soko += ene->soko;
        man->eneAvg.chiryoku += ene->chiryoku;
        man->eneAvg.seishin += ene->seishin;
        man->eneAvg.hayasa += ene->hayasa;
        if (man->eneFirstA < 0 && ene->unk45 == 1 && ene->unk46 != 7) {
            man->eneFirstA = i;
        }
        if (man->eneFirstB < 0 && ene->unk45 == 3 && ene->maxTechTp != 0) {
            man->eneFirstB = i;
        }
    }

    man->memAvg.hp /= man->unk2;
    man->memAvg.charge /= man->unk2;
    man->memAvg.kakuto /= man->unk2;
    man->memAvg.shageki /= man->unk2;
    man->memAvg.soko /= man->unk2;
    man->memAvg.chiryoku /= man->unk2;
    man->memAvg.seishin /= man->unk2;
    man->memAvg.hayasa /= man->unk2;
    man->eneAvg.hp /= man->unk3;
    man->eneAvg.charge /= man->unk3;
    man->eneAvg.kakuto /= man->unk3;
    man->eneAvg.shageki /= man->unk3;
    man->eneAvg.soko /= man->unk3;
    man->eneAvg.chiryoku /= man->unk3;
    man->eneAvg.seishin /= man->unk3;
    man->eneAvg.hayasa /= man->unk3;

    man->memKakutoDmg = man->memAvg.kakuto - man->eneAvg.soko;
    if (man->memKakutoDmg < 0) {
        man->memKakutoDmg = 0;
    }
    man->memShagekiDmg = man->memAvg.shageki - man->eneAvg.soko;
    if (man->memShagekiDmg < 0) {
        man->memShagekiDmg = 0;
    }
    man->eneKakutoDmg = man->eneAvg.kakuto - man->memAvg.soko;
    if (man->eneKakutoDmg < 0) {
        man->eneKakutoDmg = 0;
    }
    man->eneShagekiDmg = man->eneAvg.shageki - man->memAvg.soko;
    if (man->eneShagekiDmg < 0) {
        man->eneShagekiDmg = 0;
    }
    if (man->memKakutoDmg != 0) {
        man->kakutoDmgRate = man->eneKakutoDmg * 100 / man->memKakutoDmg;
    }
    if (man->memShagekiDmg != 0) {
        man->shagekiDmgRate = man->eneShagekiDmg * 100 / man->memShagekiDmg;
    }
    man->dmgRate = (man->kakutoDmgRate + man->shagekiDmgRate) / 2;
    if (man->memAvg.hayasa != 0) {
        man->hayasaRate = man->eneAvg.hayasa * 100 / man->memAvg.hayasa;
    }
}

/* from ovl/sento/work/n016/BLGF_GetTarget.c */
/* Returns the target side of an action kind: 1 = own side, 2 = enemy side. */
s32 BLGF_GetTarget(s32 kind)
{
    s32 target;

    target = 1;
    switch (kind) {
    case 1:
    case 4:
    case 5:
    case 6:
    case 10:
        target = 2;
        break;
    }
    return target;
}

/* from ovl/sento/work/n016/BLGF_QueryWeapon.c */
/* Classifies a weapon kind: 0 = melee, 1 = shooting, -1 = unknown. */
s32 BLGF_QueryWeapon(s32 kind)
{
    switch (kind) {
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 35:
        return 0;
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 31:
    case 32:
    case 33:
    case 34:
    case 36:
        return 1;
    }
    return -1;
}

/* from ovl/sento/work/n016/BLGF_QueryBullet.c */
/* Classifies a bullet kind: 0 for kinds 0-4, 1 for kinds 5-8, -1 otherwise. */
s32 BLGF_QueryBullet(s32 kind)
{
    if (kind < 5) {
        return 0;
    }
    if (kind < 9) {
        return 1;
    }
    return -1;
}

/* from ovl/sento/work/q0009/BLGF_GetTechnicCategory.c */
/* Finds the technic group that holds command id and returns its category (0-3, 15 = other), -1 if not found. */
s32 BLGF_GetTechnicCategory(BlgEnemy *e, s32 id)
{
    BlgCmd *entry;
    s32 num;
    s32 group;
    s32 i;

    for (group = 0; group < 16; group++) {
        num = e->techs[group].count;
        entry = e->techs[group].entry;
        for (i = 0; i < num; i++, entry++) {
            if (id == entry->f.no) {
                if ((u32)group < 5) {
                    return 0;
                }
                if ((u32)(group - 5) < 4) {
                    return 1;
                }
                if ((u32)(group - 9) < 5) {
                    return 2;
                }
                if (group == 14) {
                    return 3;
                }
                return 15;
            }
        }
    }
    return -1;
}

/* from ovl/sento/work/q0009/BLGF_GetTechnicAttckDamage.c */
/* Returns 1 if command id is in one of the first two (attack damage) technic groups, else 0. */
s32 BLGF_GetTechnicAttckDamage(BlgEnemy *e, s32 id)
{
    BlgCmd *entry;
    s32 num;
    s32 group;
    s32 i;

    for (group = 0; group < 16; group++) {
        num = e->techs[group].count;
        entry = e->techs[group].entry;
        for (i = 0; i < num; i++, entry++) {
            if (id == entry->f.no) {
                if ((u32)group < 2) {
                    return 1;
                }
                return 0;
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/q0009/BLGF_GetChargeCategory.c */
/* Finds the charge group that holds command id and returns its category (0-2), -1 if not found. */
s32 BLGF_GetChargeCategory(BlgEnemy *e, s32 id)
{
    BlgCmd *entry;
    s32 num;
    s32 group;
    s32 i;

    for (group = 0; group < 11; group++) {
        num = e->charges[group].count;
        entry = e->charges[group].entry;
        for (i = 0; i < num; i++, entry++) {
            if (id == entry->f.no) {
                if ((u32)group < 5) {
                    return 0;
                }
                if ((u32)(group - 5) < 3) {
                    return 1;
                }
                return 2;
            }
        }
    }
    return -1;
}

/* from ovl/sento/work/n017/BLGF_QueryHistoryCharge.c */
/* Looks up a charge part in the enemy's charge history: mode 1 marks it used (clearing all marks once enough were used), -1 unmarks it, otherwise returns whether it is marked. */
s32 BLGF_QueryHistoryCharge(BlgEnemy *e, s32 partNo, s32 mode)
{
    u16 *history;
    s32 i;
    s32 j;
    s32 usable;
    s32 used;

    history = D_0060A380[e->id];
    if (BLGV_man->unk8C == 0 || mode == -1) {
        for (i = 0; i < 14; i++) {
            if ((history[i] >> 1) == partNo) {
                if (mode == 1) {
                    history[i] |= 1;
                    usable = 0;
                    used = 0;
                    for (j = 0; j < 14; j++) {
                        used += history[j] & 1;
                        if ((history[j] & 0xFFFE) != 0xFFFE && func_00527E60(history[j] >> 1) != 2) {
                            usable++;
                        }
                    }
                    if (used >= usable || used >= 5) {
                        for (j = 0; j < 14; j++) {
                            history[j] &= 0xFFFE;
                        }
                    }
                    return 0;
                } else if (mode == -1) {
                    history[i] &= 0xFFFE;
                } else if (history[i] & 1) {
                    return 1;
                }
                break;
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/n017/func_00527E60.c */
/* Classifies a part by its use category: 0 for categories below 5, 1 for 5..7, 2 otherwise. */
s32 func_00527E60(s32 partNo)
{
    s32 effectKind;
    s32 flag;
    u32 kind;

    kind = func_00526FB8(partNo, &effectKind, &flag);
    if (kind < 5) {
        return 0;
    }
    if (kind - 5 < 3) {
        return 1;
    }
    return 2;
}

/* from ovl/sento/work/n017/func_00527EA8.c */
/* Writes each enemy's decided action into its battle command (kind, target list, technique) and its action code into tekiKodo. */
void func_00527EA8(SentoComd *cmd, s8 *tekiKodo)
{
    BlgManager *man;
    BlgEnemy *e;
    BlgDecision *d;
    SentoComd *c;
    s8 *kodo;
    s32 i;
    s32 n;
    s32 k;

    man = BLGV_man;
    e = man->unk158;
    d = man->unk8650;
    if (man->unk8C == 0) {
        memset(cmd, 0xFF, 0x5A);
        memset(tekiKodo, 0xFF, 5);
    }
    for (i = 0; i < man->unk3; i++, e++, d++) {
        c = &cmd[e->id];
        if (man->unk8C != 0) {
            if (e->unk45 == 0 || d->kind != 3) {
                continue;
            }
            memset(c, 0xFF, 0x12);
        }
        kodo = NULL;
        if (tekiKodo != NULL) {
            kodo = &tekiKodo[e->id];
        }
        c->unk0 = e->id + 6;
        c->unkD = d->kind;
        if (d->target < 11) {
            if (d->target < 6) {
                c->unk1[0] = BLGV_man->unkA4[d->target].id;
            } else if ((man->unk8B >> e->no) & 1) {
                c->unk1[0] = d->target;
            } else {
                c->unk1[0] = BLGV_man->unk158[d->target - 6].id + 6;
            }
            c->unk1[1] = 0xFF;
        } else if (d->target == 11) {
            for (n = 0; n < man->unk2; n++) {
                c->unk1[n] = BLGV_man->unkA4[n].id;
            }
            c->unk1[n] = 0xFF;
        } else if (d->target == 12) {
            if ((man->unk8B >> e->no) & 1) {
                for (k = 0, n = 0; k < 5; k++) {
                    if ((BLGV_man->unk8A >> k) & 1) {
                        c->unk1[n++] = k + 6;
                    }
                }
            } else {
                for (n = 0; n < man->unk3; n++) {
                    c->unk1[n] = BLGV_man->unk158[n].id + 6;
                }
            }
            c->unk1[n] = 0xFF;
        } else if (d->target == 13) {
            for (n = 0; n < man->unk2; n++) {
                c->unk1[n] = BLGV_man->unkA4[n].id;
            }
            for (; n < man->unk2 + man->unk3; n++) {
                c->unk1[n] = BLGV_man->unk158[n - man->unk2].id + 6;
            }
            c->unk1[n] = 0xFF;
        } else {
            c->unk1[0] = 0xFF;
        }
        c->unkE = d->waza;
        c->unk10 = d->unk4;
        if (d->kodo != 5 && kodo != NULL) {
            *kodo = d->kodo;
        }
    }
}

/* from ovl/sento/work/n018/func_005282A0.c */
/* Collects the turn's statistics for the battle logic: which party members attack with which weapon
 * classes and at which enemies, which enemies attack with melee weapons, and each enemy's decision. */
void func_005282A0(SentoComd *cmd)
{
    BlgManager *man = BLGV_man;
    u8 order[16];
    SentoComd *c;
    SentoComd *tekiCmd;
    BlgMember *m;
    BlgEnemy *e;
    BlgDecision *d;
    s32 weapon;
    s32 type;
    s32 i;
    s32 j;
    s32 n;
    s32 mikata;
    s32 teki;

    i = 0;
    SK_TurnUserMake(order, cmd);
    n = 0;
    if (order[0] != 0xFF) {
        do {
            if (order[i] < 6 && n < 3) {
                m = BLGV_man->unkA4;
                for (j = 0; j < man->unk2; j++, m++) {
                    if (m->id == order[i]) {
                        man->unk9F[n++] = m->no;
                    }
                }
            }
            i++;
        } while (i < 11 && order[i] != 0xFF);
    }

    m = BLGV_man->unkA4;
    for (i = 0; i < man->unk2; i++, m++) {
        c = &cmd[m->id];
        if (c->unkD == 1) {
            weapon = GLB_DATA->unk22FC[c->unkE & 0x7FFF].unk20;
        } else if (c->unkD == 3 && c->unk10 != 0xFFFF && func_00527E60(c->unkE) != 2) {
            weapon = GLB_DATA->unk22FC[c->unk10 & 0x7FFF].unk20;
        } else {
            continue;
        }
        type = BLGF_QueryWeapon(GLB_DATA->unkBFA8[weapon].unkF);
        if (type == 0) {
            man->unk8D++;
            man->unk8E |= 1 << m->no;
            for (j = 0; c->unk1[j] != 0xFF; j++) {
                if (c->unk1[j] - 6 >= 0 && !((man->unk98 >> func_005289B8(c->unk1[j])) & 1)) {
                    man->unk97++;
                    man->unk98 |= 1 << func_005289B8(c->unk1[j]);
                }
            }
        } else if (type == 1) {
            man->unk8F++;
            man->unk90 |= 1 << m->no;
            for (j = 0; c->unk1[j] != 0xFF; j++) {
                if (c->unk1[j] - 6 >= 0 && !((man->unk9A >> func_005289B8(c->unk1[j])) & 1)) {
                    man->unk99++;
                    man->unk9A |= 1 << func_005289B8(c->unk1[j]);
                }
            }
            type = BLGF_QueryBullet(GLB_DATA->unkBFA8[weapon].unk14);
            if (type == 0) {
                man->unk91++;
                man->unk92 |= 1 << m->no;
                for (j = 0; c->unk1[j] != 0xFF; j++) {
                    if (c->unk1[j] - 6 >= 0 && !((man->unk9C >> func_005289B8(c->unk1[j])) & 1)) {
                        man->unk9B++;
                        man->unk9C |= 1 << func_005289B8(c->unk1[j]);
                    }
                }
            } else if (type == 1) {
                man->unk93++;
                man->unk94 |= 1 << m->no;
                for (j = 0; c->unk1[j] != 0xFF; j++) {
                    if (c->unk1[j] - 6 >= 0 && !((man->unk9E >> func_005289B8(c->unk1[j])) & 1)) {
                        man->unk9D++;
                        man->unk9E |= 1 << func_005289B8(c->unk1[j]);
                    }
                }
            }
        }
    }

    tekiCmd = cmd + 6;
    e = BLGV_man->unk158;
    for (i = 0; i < man->unk3; i++, e++) {
        c = &tekiCmd[e->id];
        if (c->unkD == 1) {
            weapon = GLB_DATA->unk22FC[c->unkE & 0x7FFF].unk20;
        } else if (c->unkD == 3 && c->unk10 != 0xFFFF && func_00527E60(c->unkE) != 2) {
            weapon = GLB_DATA->unk22FC[c->unk10 & 0x7FFF].unk20;
        } else {
            continue;
        }
        if (BLGF_QueryWeapon(GLB_DATA->unkBFA8[weapon].unkF) == 0) {
            man->unk95++;
            man->unk96 |= 1 << e->no;
        }
    }

    d = BLGV_man->unk8650;
    e = BLGV_man->unk158;
    for (i = 0; i < man->unk3; i++, e++, d++) {
        c = &tekiCmd[e->id];
        mikata = 0;
        teki = 0;
        d->kind = c->unkD;
        for (j = 0; c->unk1[j] != 0xFF; j++) {
            if (c->unk1[j] < 6) {
                mikata++;
            } else {
                teki++;
            }
        }
        if (mikata != 0 && teki != 0) {
            d->target = 0xD;
        } else if (mikata >= 2 && teki == 0) {
            d->target = 0xB;
        } else if (mikata == 0 && teki >= 2) {
            d->target = 0xC;
        } else if (mikata != 0) {
            d->target = func_005289B8(c->unk1[0]);
        } else if (teki != 0) {
            d->target = func_005289B8(c->unk1[0]) + 6;
        } else {
            d->target = 0xE;
        }
        d->waza = c->unkE;
        d->unk4 = c->unk10;
    }
}

/* from ovl/sento/work/n018/func_005289B8.c */
/* Maps a battle id to its slot number: ids 0-5 are party members, 6 and up are enemies (0 if not found). */
u8 func_005289B8(s32 id)
{
    BlgManager *man = BLGV_man;
    s32 tekiId = id - 6;
    s32 i;

    if (tekiId >= 0) {
        BlgEnemy *e = man->unk158;
        for (i = 0; i < man->unk3; i++, e++) {
            if (tekiId == e->id) {
                return e->no;
            }
        }
    } else {
        BlgMember *m = man->unkA4;
        for (i = 0; i < man->unk2; i++, m++) {
            if (id == m->id) {
                return m->no;
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/q0043/func_00528A40.c */
/* Decides every enemy's action for the turn: enemies act in speed order (kind-7 enemies last), each runs
 * its charge logic and then its logic pattern; the save block's per-enemy flag bits are updated. */
void func_00528A40(void)
{
    BlgManager *man = BLGV_man;
    s32 speed[8];
    s32 order[8];
    s8 last[8];
    BlgEnemy *e;
    BlgDecision *d;
    BlgLogicPtn *ptn;
    s32 ptnNo;
    s32 n;
    s32 i;
    s32 idx;
    s8 nLast;

    i = 0;
    nLast = 0;
    BLGF_LogicReviseClearFlag();
    e = BLGV_man->unk158;
    n = 0;
    for (i = 0; i < man->unk3; i++, e++) {
        if (e->unk46 == 7) {
            last[nLast++] = i;
        } else {
            speed[n] = e->hayasa;
            order[n] = i;
            n++;
        }
    }
    i = 0;
    BLGF_InsSortS32(speed, order, man->unk3 - nLast, 0);
    for (i = 0; i < nLast; i++) {
        order[man->unk3 - nLast + i] = last[i];
    }

    for (i = 0; i < man->unk3; i++) {
        idx = order[i];
        d = &BLGV_man->unk8650[idx];
        e = &BLGV_man->unk158[idx];
        d->target = 14;
        d->kodo = 5;
        d->kind = 0;
        d->waza = 0xFFFF;
        d->unk4 = 0xFFFF;
        d->unk7 = 9;
        if ((e->charaJyotai & 0x2000) || (e->msJyotai & 0x8000000)) {
            BLGV_save[0xB4] |= 1 << e->id;
            continue;
        }
        if (!(e->charaJyotai & 0xC000) && !(e->msJyotai & 0x20000000) && ((BLGV_save[0xB6] >> e->id) & 1)) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        if ((BLGV_save[0xB5] >> e->id) & 1) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        if ((SK_GetCancelEnemy() >> e->id) & 1) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        if ((SK_GetChargeEnemy() >> e->id) & 1) {
            BLGV_save[0xB4] |= 1 << e->id;
        }
        e->usableCharge = BLGF_LogicGetUsableCharge(e);
        if (e->usableCharge < 0) {
            if (BLGF_LogicCharge(e, d) == 1) {
                goto decided;
            }
            e->usableCharge = e->nowCharge;
        }
        switch (e->unk45) {
        case 0:
            ptnNo = 0;
            break;
        case 1:
            ptnNo = 1;
            break;
        case 2:
            ptnNo = 2;
            break;
        case 3:
            ptnNo = 3;
            break;
        case 4:
            ptnNo = 4;
            break;
        }
        for (ptn = BLGA_logptn_idx[ptnNo]; ptn->logic != -1; ptn++) {
            if (BLGA_logic_idx[ptn->logic](e, ptn, d) == 1) {
                break;
            }
        }
        if (d->kind == 3) {
            BLGF_QueryHistoryCharge(e, d->waza, 1);
            BLGF_LogicOrgBoneChargeWeapon(e, d);
        }
    decided:
        if ((e->charaJyotai & 0xC000) || (e->msJyotai & 0x20000000)) {
            BLGV_save[0xB6] |= 1 << e->id;
        } else {
            BLGV_save[0xB6] &= ~(1 << e->id);
        }
        BLGV_save[0xB4] &= ~(1 << e->id);
    }
}

/* from ovl/sento/work/q0010/func_00528E98.c */
/* Lets the revise logic adjust each enemy's charge decision when it has a charge list 8-10; restores the decision if the revise fails. */
void func_00528E98(void)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *e;
    BlgDecision *d;
    BlgDecision saved;
    u8 savedFlag;
    s32 i;
    s32 k;

    for (i = 0; i < man->unk3; i++) {
        e = &BLGV_man->unk158[i];
        d = &BLGV_man->unk8650[i];
        if (e->unk45 == 0 || (e->charaJyotai & 0x4000) || d->kind != 3) {
            continue;
        }
        for (k = 8; k < 11; k++) {
            if (e->charges[k].count != 0) {
                saved = *d;
                savedFlag = e->unk47;
                if (BLGF_LogicRevise(e, d) == 0) {
                    *d = saved;
                    e->unk47 = savedFlag;
                }
                break;
            }
        }
    }
}

/* from ovl/sento/work/q0044/func_00528FD8.c */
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

/* from ovl/sento/work/n020/BLGF_LogicBoss_EnemyToBoss.c */
/* Returns the boss table index of the nth occurrence of chara in BLGA_BossCharaNo (-1 terminated), or -1. */
s32 BLGF_LogicBoss_EnemyToBoss(s32 chara, s32 nth)
{
    s32 index;
    s32 found = 0;
    s32 id;

    for (index = 0; (id = BLGA_BossCharaNo[index]) >= 0; index++) {
        if (id == chara) {
            if (found == nth) {
                return index;
            }
            found++;
        }
    }
    return -1;
}

/* from ovl/sento/work/n021/func_00529B28.c */
/* Scans an enemy's logic script from p up to end for an entry with the given code (following 0x5x jumps); returns it or NULL. */
u8 *func_00529B28(BlgEnemy *e, u8 *p, u8 *end, s32 code)
{
    u8 *start = p;
    s32 steps = 0;
    u8 *next;

    while (end != p) {
        if ((*p & 0xF0) == 0x00) {
            if (p[1] == code) {
                next = p + (*p & 0xF);
                if ((next[0] & 0xF0) != 0x10 || !(e->charaJyotai & 0x4000) || (u8)(next[1] - 2) >= 2) {
                    return p;
                }
            }
        } else if ((*p & 0xF0) == 0x50) {
            p = D_0060A36C[e->id];
            goto moved;
        }
        p += *p & 0xF;
    moved:
        steps++;
        if (end == p) {
            break;
        }
        if (steps != 0 && start == p) {
            break;
        }
    }
    return NULL;
}

/* from ovl/sento/work/q0045/BLGF_LogicCharge.c */
/* Decides an enemy's charge action: uses its charge technique when it has one, otherwise charges or waits by chance; always returns 1. */
s32 BLGF_LogicCharge(BlgEnemy *e, BlgDecision *d)
{
    if (e->nowCharge < e->maxCharge - 2) {
        if (e->techs[13].count != 0) {
            if (e->maxWeaponCharge >= 3) {
                d->kind = 2;
                d->target = e->no + 6;
                d->waza = e->techs[13].entry[0].f.no;
                d->kodo = 3;
                d->unk7 = 3;
                if (e->techs[13].entry[0].f.target >= 2) {
                    d->target = 12;
                }
                return 1;
            }
        } else if (BLGF_PercentTest(100, D_0058FD30[e->unk45][0]) != 1) {
            goto wait;
        }
    }
    d->kind = 5;
    d->unk7 = 2;
    goto done;
wait:
    d->unk7 = 1;
    d->kind = 6;
done:
    d->target = 14;
    d->waza = 0xFFFF;
    d->kodo = 4;
    return 1;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", BLGF_LogicGetUsableCharge);

/* from ovl/sento/work/q0045/func_00529E70.c */
/* Logic pattern: when the enemy's HP rate is low enough, by chance uses a technique of list 11 (own-side ones first). */
s32 func_00529E70(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgCmd *entry;
    BlgCmd *cmd;
    s32 count;
    s32 i;

    if (e->hpRate <= ptn->hpRate) {
        if (BLGF_PercentTest(100, ptn->percent) == 1 && !(e->unk24 & 8)) {
            cmd = entry = e->techs[11].entry;
            count = e->techs[11].count;
            for (i = 0; i < count; i++, cmd++) {
                if (cmd->f.target < 2) {
                    break;
                }
            }
            if (i == count) {
                cmd = entry;
                for (i = 0; i < count; i++, cmd++) {
                    if (cmd->f.target >= 2) {
                        break;
                    }
                }
                if (i == count) {
                    return 0;
                }
            }
            d->kind = 2;
            d->target = e->no + 6;
            d->waza = cmd->f.no;
            d->kodo = 3;
            d->unk7 = 3;
            func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
            func_0052C268(d, 8);
            return 1;
        }
        return 0;
    }
    return 0;
}

/* from ovl/sento/work/q0045/func_00529FC0.c */
/* Logic pattern: when some enemy's HP rate is low enough, by chance uses a technique of list 11 on the weakest of them. */
s32 func_00529FC0(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *other;
    BlgCmd *entry;
    BlgCmd *cmd;
    BlgCmd *found;
    s32 lowest;
    s32 weakest;
    u32 hits;
    s32 count;
    s32 i;

    lowest = 0x7FFFFFFF;
    hits = 0;
    found = NULL;
    other = man->unk158;
    for (i = 0; i < man->unk3; i++, other++) {
        if (other->hpRate <= ptn->hpRate && !(other->unk24 & 8)) {
            hits++;
            if (other->hpRate < lowest) {
                lowest = other->hpRate;
                weakest = i;
            }
        }
    }
    if (hits == 0) {
        return 0;
    }
    if (BLGF_PercentTest(100, ptn->percent) != 1) {
        return 0;
    }
    cmd = entry = e->techs[11].entry;
    count = e->techs[11].count;
    for (i = 0; i < count; i++, cmd++) {
        if (cmd->f.target < 2) {
            found = cmd;
            break;
        }
    }
    if (i == count || hits >= 2) {
        cmd = entry;
        for (i = 0; i < count; i++, cmd++) {
            if (cmd->f.target >= 2) {
                break;
            }
        }
    }
    if (i == count) {
        if (found == NULL) {
            goto none;
        }
        cmd = found;
    }
    d->kind = 2;
    d->target = weakest + 6;
    d->waza = cmd->f.no;
    d->kodo = 3;
    d->unk7 = 3;
    func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
    func_0052C268(d, 8);
    return 1;
none:
    return 0;
}

/* from ovl/sento/work/q0045/func_0052A198.c */
/* Logic pattern: when the enemy has a bad status, by chance uses a technique of lists 9-10 that cures it. */
s32 func_0052A198(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgCmd *cmd;
    s32 count;
    s32 effect;
    s32 i;
    s32 k;

    if ((e->charaJyotai & 0xF000) || (e->msJyotai & 0xA8540000)) {
        if (BLGF_PercentTest(100, ptn->percent) != 1) {
            return 0;
        }
        if (e->unk24 & 0xA854F000) {
            return 0;
        }
        for (k = 9; k < 11; k++) {
            count = e->techs[k].count;
            for (cmd = e->techs[k].entry, i = 0; i < count; i++, cmd++) {
                if (cmd->f.target < 2) {
                    effect = func_0052C478(e, cmd->f.no, e->no + 6, NULL, -1);
                    if (effect != 0) {
                        break;
                    }
                }
            }
            if (i == count) {
                for (cmd = e->techs[k].entry, i = 0; i < count; i++, cmd++) {
                    if (cmd->f.target >= 2) {
                        effect = func_0052C478(e, cmd->f.no, e->no + 6, NULL, -1);
                        if (effect != 0) {
                            break;
                        }
                    }
                }
                if (i == count) {
                    continue;
                }
            }
            d->kind = 2;
            d->target = e->no + 6;
            d->waza = cmd->f.no;
            d->kodo = 3;
            d->unk7 = 3;
            func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
            func_0052C268(d, effect);
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/q0045/func_0052A3A8.c */
/* Logic pattern: when some enemy has a bad status, by chance uses a technique of lists 9-10 that cures it on that enemy. */
s32 func_0052A3A8(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *enemies;
    BlgCmd *cmd;
    BlgCmd *found;
    s32 result;
    u32 hits;
    s32 count;
    s32 effect;
    s32 i;
    s32 k;

    found = NULL;
    hits = 0;
    enemies = man->unk158;
    for (i = 0; i < man->unk3; i++) {
        if ((enemies[i].charaJyotai & 0xF000) || (enemies[i].msJyotai & 0xA8540000)) {
            if (!(enemies[i].unk24 & 0xA854F000)) {
                hits++;
            }
        }
    }
    if (hits == 0) {
        return 0;
    }
    if (BLGF_PercentTest(100, ptn->percent) != 1) {
        return 0;
    }
    for (k = 9; k < 11; k++) {
        count = e->techs[k].count;
        for (cmd = e->techs[k].entry, i = 0; i < count; i++, cmd++) {
            if (cmd->f.target < 2) {
                effect = func_0052C478(e, cmd->f.no, 12, &result, -1);
                if (effect != 0) {
                    found = cmd;
                    break;
                }
            }
        }
        if (i == count || hits >= 2) {
            for (cmd = e->techs[k].entry, i = 0; i < count; i++, cmd++) {
                if (cmd->f.target >= 2) {
                    effect = func_0052C478(e, cmd->f.no, 12, &result, -1);
                    if (effect != 0) {
                        break;
                    }
                }
            }
        }
        if (i == count) {
            if (found == NULL) {
                continue;
            }
            cmd = found;
        }
        d->kind = 2;
        d->target = result + 6;
        d->waza = cmd->f.no;
        d->kodo = 3;
        d->unk7 = 3;
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
        func_0052C268(d, effect);
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/n021/func_0052A620.c */
/* Logic pattern: when the enemy's HP rate is low enough, by chance picks a charge command (func_0052A6A0, any of lists 7-9). */
s32 func_0052A620(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    s32 hit;

    if (e->hpRate <= ptn->hpRate) {
        hit = BLGF_PercentTest(100, ptn->percent);
        if (hit != 1) {
            return 0;
        }
        if (func_0052A6A0(e, d, -1) == hit) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/q0046/func_0052A6A0.c */
/* Picks a charge command from charge list `listNo` (or lists 7-9 when negative), preferring single-target ones, and fills a charge decision with it. */
s32 func_0052A6A0(BlgEnemy *e, BlgDecision *d, s32 listNo)
{
    BlgCmd *cmd;
    s32 last;
    s32 j;
    s32 count;

    if (e->unk24 & 2) {
        return 0;
    }
    last = listNo;
    if (listNo < 0) {
        listNo = 7;
        last = 9;
    }
    for (; listNo <= last; listNo++) {
        count = e->charges[listNo].count;
        cmd = e->charges[listNo].entry;
        for (j = 0; j < count; j++, cmd++) {
            if (cmd->f.target < 2) {
                break;
            }
        }
        if (j == count) {
            cmd = e->charges[listNo].entry;
            for (j = 0; j < count; j++, cmd++) {
                if (cmd->f.target >= 2) {
                    break;
                }
            }
            if (j == count) {
                continue;
            }
        }
        if (BLGV_man->unk8C == 0 && cmd->f.no == 0x1D) {
            continue;
        }
        if (func_0052D560(cmd->f.no, -1) == 0) {
            continue;
        }
        d->kind = 3;
        d->waza = cmd->f.no;
        d->kodo = 2;
        d->unk7 = 6;
        func_0052D4D0(e, cmd, d);
        if (cmd->f.weaponIdx >= 0) {
            d->unk4 = e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].part;
            d->unk4 |= e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
        }
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/q0046/func_0052A888.c */
/* Logic pattern: when enough enemies are at or below the pattern's HP rate, maybe (by percent) picks a charge command from lists 7-9 (single-target ones only while just one enemy is weak). */
s32 func_0052A888(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *other;
    BlgCmd *found = NULL;
    BlgCmd *cmd;
    u32 weak = 0;
    s32 listNo;
    s32 count;
    s32 i;

    other = man->unk158;
    for (i = 0; i < man->unk3; i++, other++) {
        if (ptn->hpRate >= other->hpRate) {
            if (!(other->unk24 & 2)) {
                weak++;
                if (other != e) { /* a weak ally other than itself: only clears scratch variables, no effect */
                    cmd = NULL;
                    count = 0;
                }
            }
        }
    }
    if (weak == 0) {
        return 0;
    }
    if (BLGF_PercentTest(100, ptn->percent) != 1) {
        return 0;
    }
    for (listNo = 7; listNo < 10; listNo++) {
        count = e->charges[listNo].count;
        cmd = e->charges[listNo].entry;
        for (i = 0; i < count; i++, cmd++) {
            if (cmd->f.target < 2) {
                found = cmd;
                break;
            }
        }
        if (i == count || weak >= 2) {
            cmd = e->charges[listNo].entry;
            for (i = 0; i < count; i++, cmd++) {
                if (cmd->f.target >= 2) {
                    break;
                }
            }
        }
        if (i == count) {
            if (found == NULL) {
                continue;
            }
            cmd = found;
        }
        if (func_0052D560(cmd->f.no, -1) == 0) {
            continue;
        }
        d->kind = 3;
        d->waza = cmd->f.no;
        d->kodo = 2;
        d->unk7 = 6;
        func_0052D4D0(e, cmd, d);
        if (cmd->f.weaponIdx >= 0) {
            d->unk4 = e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].part;
            d->unk4 |= e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
        }
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/n022/func_0052AAB8.c */
/* Logic pattern: once the enemy's HP rate is at or below the pattern's threshold, it may spend all its current charge; never decides an action. */
s32 func_0052AAB8(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    if (ptn->hpRate >= e->hpRate) {
        e->usableCharge = e->nowCharge;
    }
    return 0;
}

/* from ovl/sento/work/q0046/func_0052AAE8.c */
/* Logic pattern: at or below the pattern's HP rate, maybe (by percent) uses a technique from technique list 15 on itself (single-target ones first) or on the whole side. */
s32 func_0052AAE8(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    BlgCmd *cmd;
    s32 j;
    s32 count;

    if (e->hpRate <= ptn->hpRate) {
        if (BLGF_PercentTest(100, ptn->percent) != 1) {
            return 0;
        }
        count = e->techs[15].count;
        cmd = e->techs[15].entry;
        for (j = 0; j < count; j++, cmd++) {
            if (cmd->f.target < 2) {
                break;
            }
        }
        if (j == count) {
            cmd = e->techs[15].entry;
            for (j = 0; j < count; j++, cmd++) {
                if (cmd->f.target >= 2) {
                    break;
                }
            }
        }
        if (j != count) {
            d->kind = 2;
            d->target = e->no + 6;
            d->waza = cmd->f.no;
            d->kodo = 3;
            d->unk7 = 8;
            if (cmd->f.target >= 2) {
                d->target = 12;
            }
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n022/func_0052AC08.c */
/* Logic pattern: tries the four sub-logics in order of the enemy kind's chances (relaxing the chance range each round), then a kind-specific fallback, then charging; always decides. */
s32 func_0052AC08(BlgEnemy *e, BlgLogicPtn *ptn, BlgDecision *d)
{
    s8 chance[4];
    s8 logic[4];
    s32 range;
    s32 round;
    s32 i;
    s32 no;
    s32 hit;

    for (no = 0; no < 4; no++) {
        chance[no] = D_0058FD40[e->unk47][no];
        logic[no] = no;
    }
    BLGF_InsSortS8(chance, logic, 4, 0);
    for (round = 0; round < 4; round++) {
        range = 100 - round * 10;
        if (range < logic[0]) { /* (sic) compares with the first logic number, not its chance */
            range = logic[0];
        }
        for (i = 0; i < 4; i++) {
            no = logic[i];
            hit = BLGF_PercentTest(range, chance[i]);
            if (hit == 1 && D_00593538[no](e, d) == hit) {
                break;
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    if (BLGF_PercentTest(100, 50) == 1) {
        switch (e->unk47) {
        case 0:
        case 7:
            if (func_0052AFB0(e, d) == 0) {
                func_0052AE18(e, d);
            }
            break;
        case 1:
        case 4:
            func_0052AE18(e, d);
            break;
        case 2:
        case 5:
            func_0052AFB0(e, d);
            break;
        case 3:
        case 6:
            func_0052B480(e, d);
            break;
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    BLGF_LogicCharge(e, d);
    return 1;
}

/* from ovl/sento/work/n022/func_0052AE18.c */
/* Fallback decision: tries technique lists 2/0 (then 3/0 for kind-7 enemies) first, then weapon list 0; returns 1 once a decision was made. */
s32 func_0052AE18(BlgEnemy *e, BlgDecision *d)
{
    s32 order[2] = { 1, 0 };
    u32 i;
    u32 k;

    func_0052C048(e, e->unk46, d);
    for (i = 0; i < 2; i++) {
        if (order[i] == 0) {
            if (e->unk47 == 7) {
                continue;
            }
            func_0052B770(e, 0, d);
        } else if (order[i] == 1) {
            s32 lists[2] = { 2, 0 };

            for (k = 0; k < 2; k++) {
                if (func_0052B8E0(e, lists[k], d) != NULL) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0) {
                s32 lists2[2] = { 3, 0 };

                for (k = 0; k < 2; k++) {
                    if (func_0052B8E0(e, lists2[k], d) != NULL) {
                        break;
                    }
                }
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n022/func_0052AFB0.c */
/* Fallback decision: tries technique lists 3/0 (then 2/0 for kind-7 enemies) first, then weapon list 1; returns 1 once a decision was made. */
s32 func_0052AFB0(BlgEnemy *e, BlgDecision *d)
{
    s32 order[2] = { 1, 0 };
    u32 i;
    u32 k;

    func_0052C048(e, e->unk46, d);
    for (i = 0; i < 2; i++) {
        if (order[i] == 0) {
            if (e->unk47 == 7) {
                continue;
            }
            func_0052B770(e, 1, d);
        } else if (order[i] == 1) {
            s32 lists[2] = { 3, 0 };

            for (k = 0; k < 2; k++) {
                if (func_0052B8E0(e, lists[k], d) != NULL) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0) {
                s32 lists2[2] = { 2, 0 };

                for (k = 0; k < 2; k++) {
                    if (func_0052B8E0(e, lists2[k], d) != NULL) {
                        break;
                    }
                }
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n023/func_0052B148.c */
/* Tries four decision makers (func_0052BA08 list 6, func_0052BD48 list 6, func_0052BA08 list 13, func_0052A6A0 lists 8/9) in random order, honouring the enemy's unk47 restriction; returns 1 once one fills the decision. */
s32 func_0052B148(BlgEnemy *e, BlgDecision *d)
{
    s32 order[4] = { 0, 1, 2, 3 };
    u32 i;
    u32 j;
    s32 r;
    s32 tmp;

    for (i = 0; i < 4; i++) {
        r = BLGF_Rand(0, 3);
        tmp = order[r];
        order[r] = order[i];
        order[i] = tmp;
    }
    for (i = 0; i < 4; i++) {
        if (order[i] == 0) {
            s32 lists[1] = { 6 };

            if (e->unk47 == 7) {
                continue;
            }
            for (j = 0; j < 1; j++) {
                r = BLGF_Rand(0, 0);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 1; j++) {
                if (func_0052BA08(e, lists[j], d)) {
                    break;
                }
            }
        } else if (order[i] == 1) {
            s32 lists[1] = { 6 };

            if (e->unk47 == 6) {
                continue;
            }
            for (j = 0; j < 1; j++) {
                r = BLGF_Rand(0, 0);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 1; j++) {
                if (func_0052BD48(e, lists[j], d)) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0 && func_0052AFB0(e, d) == 0) {
                func_0052AE18(e, d);
            }
        } else if (order[i] == 2) {
            if (e->unk47 == 7) {
                continue;
            }
            func_0052BA08(e, 13, d);
        } else if (order[i] == 3) {
            s32 lists[2] = { 8, 9 };

            if (e->unk47 == 6) {
                continue;
            }
            for (j = 0; j < 2; j++) {
                r = BLGF_Rand(0, 1);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 2; j++) {
                if (func_0052A6A0(e, d, lists[j]) == 1) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0 && func_0052AFB0(e, d) == 0) {
                func_0052AE18(e, d);
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n023/func_0052B480.c */
/* Prepares the decision for the enemy's logic kind (func_0052C048), then tries technique, weapon and charge lists in random order until one yields a decision; returns 1 if one was found. */
s32 func_0052B480(BlgEnemy *e, BlgDecision *d)
{
    s32 order[3] = { 0, 1, 2 };
    u32 i;
    u32 j;
    s32 r;
    s32 tmp;

    func_0052C048(e, e->unk46, d);
    for (i = 0; i < 3; i++) {
        r = BLGF_Rand(0, 2);
        tmp = order[r];
        order[r] = order[i];
        order[i] = tmp;
    }
    for (i = 0; i < 3; i++) {
        if (order[i] == 0) {
            s32 lists[2] = { 0, 1 };

            for (j = 0; j < 2; j++) {
                r = BLGF_Rand(0, 1);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 2; j++) {
                if (func_0052B830(e, lists[j], d)) {
                    break;
                }
            }
        } else if (order[i] == 1) {
            s32 lists[3] = { 2, 3, 4 };

            for (j = 0; j < 3; j++) {
                r = BLGF_Rand(0, 2);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 3; j++) {
                if (func_0052BA08(e, lists[j], d)) {
                    break;
                }
            }
        } else if (order[i] == 2) {
            s32 lists[1] = { 4 };

            if (e->unk47 == 6) {
                continue;
            }
            for (j = 0; j < 1; j++) {
                r = BLGF_Rand(0, 0);
                tmp = lists[r];
                lists[r] = lists[j];
                lists[j] = tmp;
            }
            for (j = 0; j < 1; j++) {
                if (func_0052B8E0(e, lists[j], d)) {
                    break;
                }
            }
            if (e->unk47 == 7 && d->kind == 0 && func_0052AFB0(e, d) == 0) {
                func_0052AE18(e, d);
            }
        }
        if (d->kind != 0) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/q0046/func_0052B770.c */
/* Picks the first weapon of weapon list `list` the enemy can afford with its usable charge and fills an attack decision with it. */
BlgWeapon *func_0052B770(BlgEnemy *e, s32 list, BlgDecision *d)
{
    s32 count = e->weapons[list].count;
    BlgWeapon *w = e->weapons[list].entry;
    s32 i;

    for (i = 0; i < count; i++, w++) {
        if (e->usableCharge >= w->charge) {
            break;
        }
    }
    if (i != count) {
        d->kind = 1;
        d->waza = w->part;
        if (list == 0) {
            d->kodo = 1;
        } else {
            d->kodo = 0;
        }
        d->unk7 = 0;
        d->waza |= w->flag << 15;
        func_0052C1A8(e, 1, d);
        return w;
    }
    d->kind = 0;
    return NULL;
}

/* from ovl/sento/work/q0046/func_0052B830.c */
/* Takes the first technique of technique list `list` and fills a technique decision with it. */
BlgCmd *func_0052B830(BlgEnemy *e, s32 list, BlgDecision *d)
{
    s32 count = e->techs[list].count;
    BlgTechList *techs = &e->techs[list];
    BlgCmd *cmd = techs->entry;

    if (count != 0) {
        d->kind = 2;
        d->waza = techs->entry[0].f.no;
        d->kodo = 3;
        d->unk7 = 0;
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
        return cmd;
    }
    d->kind = 0;
    return NULL;
}

/* from ovl/sento/work/q0046/func_0052B8E0.c */
/* Picks the first charge attack of charge list `list` the enemy can afford with its usable charge and fills a charge decision with it. */
BlgCmd *func_0052B8E0(BlgEnemy *e, s32 list, BlgDecision *d)
{
    s32 count = e->charges[list].count;
    BlgCmd *cmd = e->charges[list].entry;
    s32 i;

    for (i = 0; i < count; i++, cmd++) {
        if (e->usableCharge >= cmd->f.priority) {
            break;
        }
    }
    if (i != count) {
        d->kind = 3;
        d->waza = cmd->f.no;
        d->kodo = 2;
        d->unk7 = 0;
        if (cmd->f.weaponIdx >= 0) {
            d->unk4 = e->charges[list].weapons[cmd->f.weaponIdx].entry[0].part;
            d->unk4 |= e->charges[list].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
        }
        func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk12024[d->waza].unk1B), d);
        return cmd;
    }
    d->kind = 0;
    return NULL;
}

/* from ovl/sento/work/q0046/func_0052BA08.c */
/* Picks the first usable technique of technique list `list` (non-self ones first; group techniques try the enemies in sort order) and fills a technique decision with it. */
BlgCmd *func_0052BA08(BlgEnemy *e, s32 list, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *ene = man->unk158;
    s32 keys[5];
    s32 ids[5];
    s32 count = e->techs[list].count;
    BlgCmd *cmd;
    s32 *id;
    s32 target;
    s32 hit;
    s32 i;
    s32 j;

    if (count != 0) {
        for (i = 0; i < man->unk3; i++, ene++) {
            keys[i] = ene->unk45;
            ids[i] = ene->no;
        }
        BLGF_InsSortS32(keys, ids, man->unk3, 1);

        cmd = e->techs[list].entry;
        for (i = 0; i < count; i++, cmd++) {
            if (cmd->f.target == 1) {
                continue;
            }
            if (BLGF_GetTechnicCategory(e, cmd->f.no) == 0) {
                target = d->target;
                hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                if (hit != 0) {
                    break;
                }
            } else {
                id = ids;
                for (j = 0; j < man->unk3; id++, j++) {
                    target = *id + 6;
                    hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                    if (hit != 0) {
                        break;
                    }
                }
                if (j != man->unk3) {
                    break;
                }
            }
        }
        if (i == count) {
            cmd = e->techs[list].entry;
            for (i = 0; i < count; i++, cmd++) {
                if (cmd->f.target != 1) {
                    continue;
                }
                if (BLGF_GetTechnicCategory(e, cmd->f.no) == 0) {
                    target = d->target;
                    hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                    if (hit != 0) {
                        break;
                    }
                } else {
                    id = ids;
                    for (j = 0; j < man->unk3; id++, j++) {
                        target = *id + 6;
                        hit = func_0052C478(e, cmd->f.no, target, NULL, -1);
                        if (hit != 0) {
                            break;
                        }
                    }
                    if (j != man->unk3) {
                        break;
                    }
                }
            }
        }
        if (i != count) {
            d->target = target;
            d->kind = 2;
            d->waza = cmd->f.no;
            d->kodo = 3;
            d->unk7 = 4;
            if (list >= 2) {
                if (list >= 5) {
                    if (list == 13) {
                        d->unk7 = 3;
                    }
                } else {
                    d->unk7 = 5;
                }
            }

            func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk116D8[d->waza].unk1B), d);
            func_0052C268(d, hit);
            return cmd;
        }
    }
    d->kind = 0;
    return NULL;
}

/* from ovl/sento/work/q0047/func_0052BD48.c */
/* Picks the first affordable charge attack of charge list `list` (non-self ones first, enemies tried in sort order) and fills a charge decision with it. */
BlgCmd *func_0052BD48(BlgEnemy *e, s32 list, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgEnemy *ene = man->unk158;
    s32 keys[5];
    s32 ids[5];
    s32 count = e->charges[list].count;
    BlgCmd *cmd;
    s32 *id;
    s32 target;
    s32 hit;
    s32 i;
    s32 j;

    if (count != 0) {
        for (i = 0; i < man->unk3; i++, ene++) {
            keys[i] = ene->unk45;
            ids[i] = ene->no;
        }
        BLGF_InsSortS32(keys, ids, man->unk3, 1);

        cmd = e->charges[list].entry;
        for (i = 0; i < count; i++, cmd++) {
            if (e->usableCharge < cmd->f.priority) {
                continue;
            }
            if (cmd->f.target == 1) {
                continue;
            }
            id = ids;
            for (j = 0; j < man->unk3; id++, j++) {
                target = *id + 6;
                hit = func_0052CCF8(e, cmd->f.no, target, NULL);
                if (hit != 0) {
                    break;
                }
            }
            if (j != man->unk3) {
                break;
            }
        }
        if (i == count) {
            cmd = e->charges[list].entry;
            for (i = 0; i < count; i++, cmd++) {
                if (e->usableCharge < cmd->f.priority) {
                    continue;
                }
                if (cmd->f.target != 1) {
                    continue;
                }
                id = ids;
                for (j = 0; j < man->unk3; id++, j++) {
                    target = *id + 6;
                    hit = func_0052CCF8(e, cmd->f.no, target, NULL);
                    if (hit != 0) {
                        break;
                    }
                }
                if (j != man->unk3) {
                    break;
                }
            }
        }
        if (i != count) {
            d->target = target;
            d->kind = 3;
            d->waza = cmd->f.no;
            d->kodo = 2;
            d->unk7 = 4;
            if (cmd->f.weaponIdx >= 0) {
                d->unk4 = e->charges[list].weapons[cmd->f.weaponIdx].entry[0].part;
                d->unk4 |= e->charges[list].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
            }
            func_0052C1A8(e, BLGF_GetTarget(GLB_DATA->unk12024[d->waza].unk1B), d);
            func_0052C268(d, hit);
            return cmd;
        }
    }
    d->kind = 0;
    return NULL;
}

/* from ovl/sento/work/q0047/func_0052C048.c */
/* Sets the decision's target from the logic's target kind: a random member, a member with the lowest/highest stat, a member another enemy targets, or the enemy itself. */
void func_0052C048(BlgEnemy *e, s32 kind, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    s32 target = 14;

    switch (kind) {
    case 0:
        target = BLGF_Rand(0, man->unk2 - 1);
        break;
    case 1:
        target = man->memLowHp;
        break;
    case 2:
        target = man->memLowSoko;
        break;
    case 3:
        target = man->memLowChiryoku;
        break;
    case 4:
        target = man->memLowSeishin;
        break;
    case 5:
        target = man->memLowKakuto;
        break;
    case 6:
        if (man->memTopTechTp >= 0) {
            target = man->memTopTechTp;
        } else {
            target = BLGF_Rand(0, man->unk2 - 1);
        }
        break;
    case 7:
        target = func_0052C110(e);
        break;
    case 8:
        target = e->no + 6;
        break;
    }
    d->target = target;
}

/* from ovl/sento/work/n024/func_0052C110.c */
/* Returns the member another enemy has already chosen as its single target, or a random member if none has. */
s32 func_0052C110(BlgEnemy *e)
{
    BlgDecision *dec = BLGV_man->unk8650;
    s32 target;
    s32 i;

    for (i = 0; i < BLGV_man->unk3; i++) {
        if (i != e->no && (u8)(dec[i].kind - 1) < 3) {
            target = dec[i].target;
            if (target < 6) {
                return target;
            }
        }
    }
    return BLGF_Rand(0, BLGV_man->unk2 - 1);
}

/* from ovl/sento/work/n024/func_0052C1A8.c */
/* Adjusts the decision's target to the technique's target side: the enemy itself, a random single target for an "all" target, or the whole side for a single target. */
void func_0052C1A8(BlgEnemy *e, s32 target, BlgDecision *d)
{
    if (target == 0) {
        if (d->target != e->no + 6) {
            d->target = e->no + 6;
        }
    } else if (target == 1) {
        if (d->target == 11) {
            d->target = BLGF_Rand(0, BLGV_man->unk2 - 1);
        } else if (d->target == 12) {
            d->target = BLGF_Rand(0, BLGV_man->unk3 - 1) + 6;
        }
    } else if (d->target < 6) {
        d->target = 11;
    } else if (d->target < 11) {
        d->target = 12;
    }
}

/* from ovl/sento/work/n024/func_0052C268.c */
/* ORs `flags` into the flag word of the decision's target: one member or enemy, or every member/enemy for an "all" target. */
void func_0052C268(BlgDecision *d, s32 flags)
{
    BlgManager *man = BLGV_man;
    BlgMember *mem = man->unkA4;
    BlgEnemy *ene = man->unk158;
    s32 i;

    if (d->target == 11) {
        for (i = 0; i < man->unk2; i++) {
            mem[i].unk20 |= flags;
        }
    } else if (d->target == 12) {
        for (i = 0; i < man->unk3; i++) {
            ene[i].unk24 |= flags;
        }
    } else if (d->target < 6) {
        mem[d->target].unk20 |= flags;
    } else if (d->target < 11) {
        ene[d->target - 6].unk24 |= flags;
    }
}

/* from ovl/sento/work/n024/BLGF_LogicConfuseTarget.c */
/* Confusion: with a 70% chance turns the decision's target to the wrong side (attacks hit the own side, support goes to the members). */
void BLGF_LogicConfuseTarget(BlgEnemy *e, BlgDecision *d)
{
    BlgManager *man = BLGV_man;

    if (BLGF_PercentTest(100, 70) == 0) {
        return;
    }
    if (d->kind == 1) {
        if (d->target == 11) {
            d->target = 12;
        } else if (d->target < 6) {
            if (d->kodo == 1) {
                d->target = e->no + 6;
            } else {
                d->target = BLGF_Rand(0, man->unk3 - 1) + 6;
            }
        }
    } else if (d->kind == 2) {
        if (d->target == 11) {
            d->target = 12;
        } else if (d->target == 12) {
            d->target = 11;
        } else if (d->target < 6) {
            d->target = BLGF_Rand(0, man->unk3 - 1) + 6;
        } else if (d->target < 11) {
            d->target = BLGF_Rand(0, man->unk2 - 1);
        }
    }
}

/* from ovl/sento/work/q0015/func_0052C478.c */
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

/* from ovl/sento/work/q0015/func_0052CCA8.c */
/* Target filter for kind 13: an enemy of the same type in state 2 or 3 is excluded, otherwise the
 * candidate needs a charge count of at least 3. */
s32 func_0052CCA8(BlgEnemy *other, BlgEnemy *e, s32 kind)
{
    if (kind == 13) {
        if (other->tekiNo == e->tekiNo && (u32)(other->unk45 - 2) < 2) {
            return 0;
        }
        if (e->maxWeaponCharge < 3) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/sento/work/q0015/func_0052CCF8.c */
/* Finds the charge command `waza` in the enemy's charge lists; for one in list 6 whose effect is in the
 * D_005933D0 table, returns its status mask if the target (any enemy for kind 12) does not have that
 * status yet, and stores the target in *outTarget. Returns 0 otherwise. */
s32 func_0052CCF8(BlgEnemy *e, s32 waza, s32 kind, s32 *outTarget)
{
    BlgEnemy *enemies = BLGV_man->unk158;
    s32 count;
    BlgCmd *cmd;
    BlgEffectMask *p;
    BlgEnemy *en;
    u32 result;
    s32 target;
    s32 c;
    s32 j;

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
    for (c = 0; c < 11; c++) {
        count = e->charges[c].count;
        cmd = e->charges[c].entry;
        for (j = 0; j < count; j++, cmd++) {
            if (waza == cmd->f.no) {
                break;
            }
        }
        if (j == count) {
            continue;
        }
        if (c == 6) {
            for (p = D_005933D0; p->effect != -1; p++) {
                if (cmd->f.effect == p->effect) {
                    if (kind == 12) {
                        for (j = 0; j < BLGV_man->unk3; j++) {
                            if (!(enemies[j].unk24 & p->mask) && !(enemies[j].msJyotai & p->mask)) {
                                result = p->mask;
                                target = j;
                                break;
                            }
                        }
                    } else {
                        en = &enemies[target];
                        if (!(en->unk24 & p->mask) && !(en->msJyotai & p->mask)) {
                            result = p->mask;
                        }
                    }
                    break;
                }
            }
        }
        break;
    }
    if (outTarget != NULL && result != 0) {
        *outTarget = target;
    }
    return result;
}

/* from ovl/sento/work/n025/BLGF_LogicOrgBoneChargeWeapon.c */
/* For an original-bone enemy's charge decision: looks up the weapon part its technique uses in
 * BLGA_orgbone_chgwpn and stores it (with the weapon's flag bit 15 if the enemy carries it). */
void BLGF_LogicOrgBoneChargeWeapon(BlgEnemy *e, BlgDecision *d)
{
    BlgOrgBoneChgWpn *tbl;
    BlgWeapon *wpn;
    s32 count;
    s32 i;
    s32 j;
    s32 k;
    u32 n;

    if (d->kind == 3) {
        for (n = 0; n < 41; n++) {
            tbl = &BLGA_orgbone_chgwpn[n];
            if (tbl->tekiNo == e->unkA) {
                for (i = 0; i < 5; i++) {
                    if (tbl->waza[i].waza == d->waza) {
                        if (tbl->waza[i].part < 0) {
                            d->unk4 = 0xFFFF;
                            return;
                        }
                        d->unk4 = tbl->waza[i].part;
                        for (k = 0; k < 2; k++) {
                            count = e->weapons[k].count;
                            wpn = e->weapons[k].entry;
                            for (j = 0; j < count; j++, wpn++) {
                                if (d->unk4 == wpn->part) {
                                    d->unk4 |= wpn->flag << 15;
                                    break;
                                }
                            }
                        }
                        return;
                    }
                }
                return;
            }
        }
    }
}

/* from ovl/sento/work/n026/BLGF_LogicGetOrgBoneChargeWeapon.c */
/* Finds the original-bone charge weapon table entry of the enemy that battle id `id` refers to. */
BlgOrgBoneChgWpn *BLGF_LogicGetOrgBoneChargeWeapon(s32 id)
{
    u32 n;
    BlgEnemy *enemies;
    s32 tekiNo;
    s32 i;

    id -= 6;
    tekiNo = -1;
    enemies = BLGV_man->unk158;
    for (i = 0; i < BLGV_man->unk3; i++) {
        if (enemies[i].id == id) {
            tekiNo = enemies[i].unkA;
            break;
        }
    }
    if (tekiNo < 0) {
        return NULL;
    }
    for (n = 0; n < 41; n++) {
        if (BLGA_orgbone_chgwpn[n].tekiNo == tekiNo) {
            return &BLGA_orgbone_chgwpn[n];
        }
    }
    return NULL;
}

/* from ovl/sento/work/q0016/BLGF_LogicRevise.c */
/* Revise logic: depending on how many members/enemies are in bad states (counts at 0x8D..0x9D, as signed bytes),
 * picks a revise charge set for the enemy, then the general set and set 11; failing all of those, a charge decision
 * the enemy has in lists 8-10 is handed to func_0052B148. Returns 1 when the decision was revised. */
s32 BLGF_LogicRevise(BlgEnemy *e, BlgDecision *d)
{
    BlgManager *man = BLGV_man;
    BlgCmd *cmd;
    s32 kind = -1;
    s32 tryAll = 1;
    s32 listNo;
    s32 count;
    s32 j;

    if ((s8)man->unk8D >= 2) {
        kind = 1;
        if ((s8)man->unk97 < 2) {
            if ((man->unk98 >> e->no) & 1) {
                kind = 0;
            }
        }
    } else if ((s8)man->unk91 >= 2) {
        kind = 3;
        if ((s8)man->unk9B < 2) {
            if ((man->unk9C >> e->no) & 1) {
                kind = 2;
            }
        }
    } else if ((s8)man->unk93 >= 2) {
        kind = 5;
        if ((s8)man->unk9D < 2) {
            if ((man->unk9E >> e->no) & 1) {
                kind = 4;
            }
        }
    } else if ((s8)man->unk8F >= 2) {
        kind = 7;
        if ((s8)man->unk99 < 2) {
            if ((man->unk9A >> e->no) & 1) {
                kind = 6;
            }
        }
    } else {
        tryAll = 0;
        if ((s8)man->unk9B >= 2) {
            kind = 8;
        } else if ((s8)man->unk9D >= 2) {
            kind = 9;
        } else if ((s8)man->unk99 >= 2) {
            kind = 10;
        }
    }
    if (func_0052D308(e, kind, d) == 1) {
        return 1;
    }
    if (tryAll) {
        kind = -1;
        if ((s8)man->unk9B >= 2) {
            kind = 8;
        } else if ((s8)man->unk9D >= 2) {
            kind = 9;
        } else if ((s8)man->unk99 >= 2) {
            kind = 10;
        }
        if (func_0052D308(e, kind, d) == 1) {
            return 1;
        }
    }
    if ((s8)man->unk95 > 0 && man->unk96 != (1 << e->no)) {
        if (func_0052D308(e, 11, d) == 1) {
            return 1;
        }
    }
    if (d->kind == 3) {
        for (listNo = 8; listNo < 11; listNo++) {
            count = e->charges[listNo].count;
            cmd = e->charges[listNo].entry;
            for (j = 0; j < count; j++, cmd++) {
                if (d->waza == cmd->f.no) {
                    e->unk47 = 7;
                    return func_0052B148(e, d) == 1;
                }
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/q0047/func_0052D308.c */
/* Revise logic: picks the first charge of revise set `kind` that the enemy has in its charge lists 8-10 and that
 * may be used this turn, and turns the decision into that charge (returns 1), else returns 0. */
s32 func_0052D308(BlgEnemy *e, s32 kind, BlgDecision *d)
{
    BlgCmd *cmd;
    s32 i;
    s32 listNo;
    s32 j;
    s32 count;
    u16 waza;

    if (kind >= 0) {
        for (i = 0; i < 5; i++) {
            waza = D_0058FD60[kind][i + 1];
            if (waza == 0xFFFF) {
                break;
            }
            for (listNo = 8; listNo < 11; listNo++) {
                count = e->charges[listNo].count;
                cmd = e->charges[listNo].entry;
                for (j = 0; j < count; j++, cmd++) {
                    if (waza != cmd->f.no) {
                        continue;
                    }
                    if (func_0052D4D0(e, cmd, d) != 1 || func_0052D560(waza, d->waza) != 1) {
                        return 0;
                    }
                    BLGF_QueryHistoryCharge(e, d->waza, -1);
                    d->kind = 3;
                    d->waza = cmd->f.no;
                    d->kodo = 2;
                    d->unk7 = 7;
                    if (cmd->f.weaponIdx >= 0) {
                        d->unk4 = e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].part;
                        d->unk4 |= e->charges[listNo].weapons[cmd->f.weaponIdx].entry[0].flag << 15;
                    }
                    BLGF_LogicOrgBoneChargeWeapon(e, d);
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/n026/func_0052D4D0.c */
/* Sets the target of a charge decision for the charges that always hit the enemy itself or all enemies;
 * returns 1 when the charge is one of those. */
s32 func_0052D4D0(BlgEnemy *e, BlgCmd *cmd, BlgDecision *d)
{
    switch (cmd->f.no) {
    case 0xF:
    case 0x1D:
    case 0x1F:
    case 0x21:
    case 0x2A:
    case 0x5B:
        d->target = e->no + 6;
        break;
    case 0x23:
    case 0x24:
    case 0x27:
        d->target = 0xC;
        break;
    default:
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/n026/BLGF_LogicReviseClearFlag.c */
/* Clears the "already used this turn" flag of every revise-logic charge entry. */
void BLGF_LogicReviseClearFlag(void)
{
    BlgReviseFlag *flag = D_0058FDF0;

    do {
        flag->used = 0;
        flag++;
    } while (flag < &D_0058FDF0[7]);
}

/* from ovl/sento/work/n026/func_0052D560.c */
/* Revise logic: checks whether charge wazaNo may be used this turn (none of its group is used yet) and marks it
 * used; the entry of charge `slot` (the previous choice, -1 for none) is released first and re-marked on failure. */
s32 func_0052D560(s32 wazaNo, s32 slot)
{
    BlgReviseFlag *prev = NULL;
    u32 i;
    s32 j;
    u32 k;
    u32 n;
    u16 group;

    if (slot >= 0) {
        for (k = 0; k < 7; k++) {
            if (D_0058FDF0[k].waza == slot) {
                D_0058FDF0[k].used = 0;
                prev = &D_0058FDF0[k];
            }
        }
    }
    for (i = 0; i < 7; i++) {
        if (D_0058FDF0[i].waza == wazaNo) {
            if (D_0058FDF0[i].used == 0) {
                for (j = 0; j < 4; j++) {
                    group = D_0058FDF0[i].group[j];
                    if (group == 0xFFFF) {
                        break;
                    }
                    for (n = 0; n < 7; n++) {
                        if (D_0058FDF0[n].waza == group && D_0058FDF0[n].used != 0) {
                            if (prev != NULL) {
                                prev->used = 1;
                            }
                            return 0;
                        }
                    }
                }
                D_0058FDF0[i].used = 1;
                return 1;
            }
            if (prev != NULL) {
                prev->used = 1;
            }
            return 0;
        }
    }
    return 1;
}

/* from ovl/sento/work/n026/SES_MainTaskStart.c */
/* Starts the battle-scene main task and resets the scene's slots, links and counters. */
void SES_MainTaskStart(void)
{
    Task *task;
    SesMainWork *work;
    SesLink *link;
    s32 i;
    s32 j;

    D_005DD8F8 = 0;
    task = SYS_RgstTask(func_00534C18, 0xE, 0);
    work = (SesMainWork *)task->state;
    D_005950B4 = task;
    work->unk3 = 1;
    work->unk0 = 0;
    work->unk1 = 0;
    work->step = 0;
    work->unk4 = 0;
    for (i = 0; i < 10; i++) {
        D_005DD900[i].unk0 = 0;
        D_005DD900[i].unk2 = 0;
        D_005DD900[i].unk4 = 0;
    }
    link = D_005E1000;
    for (j = 0; j < 70; j++, link++) {
        link->unk2 = 0xFFFF;
    }
    D_005E0CF0.unk1 = 0;
    sesPlaySpeed = 1.0f;
    D_005E1C84 = 0;
    D_005E0CF0.unk0 = 0;
    D_005E0CCA = 0;
    for (i = 10; i >= 0; i--) {
        D_005E0CF8[i] = 0;
    }
    ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 0);
}

/* from ovl/sento/work/n026/SES_TaskStatGet.c */
/* Reports the state of the battle-scene main task: 0 idle, 1 running, 2 finishing, 3 done. */
s32 SES_TaskStatGet(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;

    if (work->step == 0) {
        return 0;
    }
    if (work->step == 1) {
        return 1;
    }
    if (work->unk3 == 1) {
        return 3;
    }
    return 2;
}

/* from ovl/sento/work/n027/SES_MainTaskEnd.c */
/* Removes the blur effect and tells the battle-scene main task to finish. */
void SES_MainTaskEnd(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;

    SWEF_BlurRemove();
    work->unk1 = 3;
}

/* from ovl/sento/work/n027/SES_MainTaskEndCheck.c */
/* Returns whether the battle-scene main task has ended. */
s32 SES_MainTaskEndCheck(void)
{
    return D_005DD8F8 != 0;
}

/* from ovl/sento/work/n027/SES_PlayStart.c */
/* Starts the battle scene playback: takes over the requested animation files (slots 0x24..0x48) and binds them. */
void SES_PlayStart(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesAnimSlot *slot;
    SesAnimSlot *req;
    s32 i;

    work->step = 1;
    work->unk5 = 0;
    work->unk3 = 0;
    work->unk6 = 0;
    slot = D_005E0F64;
    req = D_005E1084;
    for (i = 0x24; i < 0x49; i++, slot++, req++) {
        slot->unk0 = req->unk0;
        slot->fileNo = req->fileNo;
        if (slot->fileNo != 0xFFFF) {
            B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo))), i);
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
        }
    }
}

/* from ovl/sento/work/n027/SES_PlayStartBattle.c */
/* Starts battle playback for the given scene: binds the requested animations and sets up the scene camera. */
void SES_PlayStartBattle(u8 scene)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesAnimSlot *slot;
    SesAnimSlot *req;
    SesBattleInfo *info;
    s32 i;

    work->step = 1;
    work->unk5 = 0;
    work->unk3 = 0;
    work->unk6 = scene;
    slot = D_005E0F64;
    req = D_005E1084;
    for (i = 0x24; i < 0x49; i++, slot++, req++) {
        slot->fileNo = req->fileNo;
        slot->unk0 = req->unk0;
        if (slot->fileNo != 0xFFFF) {
            B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo))), i);
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->fileNo)));
            req->fileNo = 0xFFFF;
        }
    }
    info = &D_005DFD28[D_005DFD10[scene]];
    if (info->unk4 == 0x2A || info->unk4 == 0x4C) {
        D_005E0E9C = D_005997C8[info->unk6];
        D_005E0EA4 = D_005E0EA0 = 0.0f;
        for (i = 0; i < 11; i++) {
            D_005E0EA8[i] = 0;
        }
    } else if (info->unk4 == 0x5E) {
        if (info->unk6 == 0x42) {
            D_005E0E9C = D_00599BE8;
        } else {
            D_005E0E9C = D_00599BC8[info->unk6 - 0x28].unk0;
        }
        D_005E0EA4 = D_005E0EA0 = 0.0f;
        for (i = 0; i < 11; i++) {
            D_005E0EA8[i] = 0;
        }
    }
}

/* from ovl/sento/work/q0016/SES_PlayStop.c */
/* Clears the step of the battle sequence main task. */
void SES_PlayStop(void)
{
    ((SesMainWork *)D_005950B4->state)->step = 0;
}

/* from ovl/sento/work/n027/SES_ActionStatGet.c */
/* Returns the current action state of the battle-scene main task. */
u8 SES_ActionStatGet(void)
{
    return ((SesMainWork *)D_005950B4->state)->unkA;
}

/* from ovl/sento/work/n027/SES_CursorDisp.c */
/* Shows a battle cursor over every unit in the 0xFF-terminated list and erases the cursors left over. */
void SES_CursorDisp(u8 *list)
{
    u8 count = 0;
    u8 i = 0;
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesCursor *cursor = D_005DD9F0;
    SesCursorFrame *frame;
    SesCursorPart *part;
    B3dRGBA *from;
    B3dRGBA *to;
    B3d2DDrawPrim *prim;
    WincmnTekiEntry *unit;
    B3dAlignedMatrix ltm;
    B3dV3d screen;
    B3dV3d view;
    s32 j;
    u8 freeMark;

    for (i = 0; i < 11 && *list != 0xFF; list++, cursor++, count++, i++) {
        if (*list == cursor->unk1) {
            continue;
        }
        B3D_ModelGetLTM(SES_GetModelID(*list), 3, &ltm);
        B3D_WorldToScreenPos(&screen, &view, &ltm.m.pos, 1, 3);
        frame = D_00599DF0;
        if (*list < 6) {
            from = &D_00599E20[0];
            to = &D_00599E28[0];
        } else {
            from = &D_00599E20[1];
            to = &D_00599E28[1];
        }
        for (j = 0; j < 4; j++, frame++) {
            if (j == 3 && *list < 6) {
                break;
            }
            prim = B3D_Get2DDrawPrim(cursor->prim + j);
            prim->unk8 = (frame->unk1 << 4) | 0x501;
            prim->unkC = 3;
            prim->unk28 = frame->unk0 + 0xA7;
            prim->unkD = 1;
            prim->unkE = 0xFE;
            prim->unkF = 3;
            prim->unk2A = frame->unk2;
            prim->unk2C = frame->unk4;
            prim->unk2E = frame->unk6;
            prim->unk30 = frame->unk8;
            prim->unk32 = frame->unk6 >> 1;
            prim->unk34 = frame->unk8 >> 1;
            prim->x = cursor->pos[j].x = screen.x + frame->unkA;
            prim->y = cursor->pos[j].y = screen.y + frame->unkB;
            prim->unk48 = cursor->pos[j].z = screen.z;
            prim->unk38 = 1.0f;
            prim->unk3C = 0;
            if (j < 3) {
                prim->color.r = from->r;
                prim->color.g = from->g;
                prim->color.b = from->b;
                prim->color.a = from->a;
            } else {
                prim->color.r = 0xFF;
                prim->color.g = 0xFF;
                prim->color.b = 0xFF;
                prim->color.a = 0xFF;
            }
            if (cursor->unk1 == 0xFF) {
                B3D_Link2DDrawPrim(cursor->prim + j);
            }
        }
        cursor->unk1 = *list;
        cursor->unk4 = 0;
        cursor->color[0] = from->r;
        cursor->color[1] = from->g;
        cursor->color[2] = from->b;
        cursor->color[3] = from->a;
        cursor->unk3C[1][3] = -1.5680001f;
        cursor->unk3C[1][6] = 1.5680001f;
        cursor->unk3C[0][3] = -1.5680001f;
        cursor->unk3C[0][6] = 1.5680001f;
        cursor->unk3C[2][3] = 0.098000005f;
        cursor->unk3C[2][6] = -0.098000005f;
        cursor->colorStep[0] = (f32)(to->r - from->r) * 0.0625f;
        cursor->colorStep[1] = (f32)(to->g - from->g) * 0.0625f;
        cursor->colorStep[2] = (f32)(to->b - from->b) * 0.0625f;
        cursor->colorStep[3] = (f32)(to->a - from->a) * 0.0625f;
        if (cursor->partMask != 0) {
            part = D_00595310;
            for (j = 0; j < 5; j++, part++) {
                if ((cursor->partMask >> j) & 1) {
                    B3D_UnLink2DDrawPrim(cursor->prim + 4 + part->primOfs);
                }
            }
        }
        cursor->partMask = 0;
        if (*list >= 6) {
            cursor->unk2 = Sento_GetTekiKodo(*list - 6);
            cursor->unk3 = SentoNaibu_GetNowCharge(*list);
            unit = &((WincmnTekiEntry *)0x01FEFF00)[*list];
            if (unit->status & 4) {
                cursor->partMask |= 1;
            } else {
                if (unit->status & 2) {
                    cursor->partMask |= 2;
                }
                if (unit->status & 1) {
                    cursor->partMask |= 4;
                }
            }
            if (unit->status & 0x10) {
                cursor->partMask |= 8;
            } else if (unit->status & 0x20) {
                cursor->partMask |= 0x10;
            }
            part = D_00595310;
            for (j = 0; j < 5; j++, part++) {
                if ((cursor->partMask >> j) & 1) {
                    prim = B3D_Get2DDrawPrim(cursor->prim + 4 + part->primOfs);
                    prim->unkC = 3;
                    prim->unk8 = 0x501;
                    prim->unk28 = win_texHList[win_texHIdxList[part->unk0]];
                    prim->unkD = 1;
                    prim->unkE = 0xFE;
                    prim->unkF = 3;
                    prim->unk2A = 0;
                    prim->unk2C = 0;
                    prim->unk2E = 0x18;
                    prim->unk30 = 0x18;
                    prim->unk32 = 0xC;
                    prim->unk34 = 0xC;
                    prim->x = screen.x + part->unk4;
                    prim->y = screen.y + part->unk6;
                    prim->unk48 = screen.z;
                    prim->unk38 = 1.0f;
                    prim->unk3C = 0;
                    prim->color.r = 0xFF;
                    prim->color.g = 0xFF;
                    prim->color.b = 0xFF;
                    prim->color.a = 0xFF;
                    B3D_Link2DDrawPrim(cursor->prim + 4 + part->primOfs);
                }
            }
        } else {
            cursor->unk3 = cursor->unk2 = -1;
        }
    }
    if (count != 0) {
        freeMark = 0xFF;
        for (; count < 11; count++, cursor++) {
            if (cursor->unk1 != freeMark) {
                for (j = 0; j < 4; j++) {
                    if (j == 3 && cursor->unk1 < 6) {
                        break;
                    }
                    B3D_UnLink2DDrawPrim(cursor->prim + j);
                }
                if (cursor->unk1 >= 6) {
                    part = D_00595310;
                    for (j = 0; j < 5; j++, part++) {
                        if ((cursor->partMask >> j) & 1) {
                            B3D_UnLink2DDrawPrim(cursor->prim + 4 + part->primOfs);
                        }
                    }
                }
                cursor->partMask = 0;
                cursor->unk1 = 0xFF;
            }
        }
        work->unk4 = 1;
    }
}

/* from ovl/sento/work/n028/SES_CursorErase.c */
/* Unlinks the 2D prims of every shown battle cursor (frame and parts) and marks the cursors free. */
void SES_CursorErase(void)
{
    SesMainWork *work = (SesMainWork *)D_005950B4->state;
    SesCursor *cursor = D_005DD9F0;
    SesCursorPart *part;
    u8 i;
    s32 j;
    u8 freeMark = 0xFF;

    for (i = 0; i < 11; i++, cursor++) {
        if (cursor->unk1 != freeMark) {
            for (j = 0; j < 4; j++) {
                if (j == 3 && cursor->unk1 < 6) {
                    break;
                }
                B3D_UnLink2DDrawPrim(cursor->prim + j);
            }
            if (cursor->unk1 >= 6) {
                part = D_00595310;
                for (j = 0; j < 5; j++, part++) {
                    if ((cursor->partMask >> j) & 1) {
                        B3D_UnLink2DDrawPrim(cursor->prim + 4 + part->primOfs);
                    }
                }
            }
            cursor->partMask = 0;
            cursor->unk1 = 0xFF;
        }
    }
    work->unk4 = 0;
}

/* from ovl/sento/work/n028/SES_BattleStartDataLoadTaskStart.c */
/* Starts the battle-start data load task and resets the battle cursors and load slots. */
void SES_BattleStartDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;
    s32 i;

    task = SYS_RgstTask(func_00536BC0, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
    work->unk6 = 0;
    for (i = 0; i < 11; i++) {
        D_005DD9F0[i].prim = 0x5E5 + i * 7;
        D_005DD9F0[i].unk1 = 0xFF;
        D_005DD9F0[i].partMask = 0;
    }
    for (i = 0; i < 2; i++) {
        D_005DEFB0[i].unk0 = 0xFFFF;
        D_005DEFB0[i].unk2 = 0;
        D_005DEFB0[i].unk3 = 0xFF;
    }
    D_005E0FF8.unk2 = 0xFFFF;
    D_005E0FF8.unk0 = 0xFFFF;
}

/* from ovl/sento/work/n028/SES_BattleStartDataLoadEndCheck.c */
/* Returns nonzero once the battle data load task has finished. */
s32 SES_BattleStartDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}

/* from ovl/sento/work/n028/SES_BattleStartDataLoadTaskEnd.c */
/* Deletes the battle data load task. */
void SES_BattleStartDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}

/* from ovl/sento/work/n028/SES_KotaiDataLoadTaskStart.c */
/* Starts the unit (kotai) data load task for the given file. */
void SES_KotaiDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;

    task = SYS_RgstTask(func_005392D8, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
}

/* from ovl/sento/work/q0016/SES_KotaiDataLoadEndCheck.c */
/* Returns 1 once the unit (kotai) data load task has finished. */
s32 SES_KotaiDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}

/* from ovl/sento/work/q0016/SES_KotaiDataLoadTaskEnd.c */
/* Deletes the unit (kotai) data load task. */
void SES_KotaiDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}

/* from ovl/sento/work/q0016/SES_EnshutsuSaiseDataLoadTaskStart.c */
/* Starts the battle effect playback (enshutsu saise) data load task for the given file. */
void SES_EnshutsuSaiseDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;

    task = SYS_RgstTask(func_00539FB0, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
}

/* from ovl/sento/work/q0016/SES_EnshutsuSaiseDataLoadEndCheck.c */
/* Returns 1 once the battle effect playback (enshutsu saise) data load task has finished. */
s32 SES_EnshutsuSaiseDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}

/* from ovl/sento/work/q0016/SES_EnshutsuSaiseDataLoadTaskEnd.c */
/* Deletes the battle effect playback (enshutsu saise) data load task. */
void SES_EnshutsuSaiseDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}

/* from ovl/sento/work/q0017/SES_WinningDataLoadTaskStart.c */
/* Starts the winning (battle result) data load task for the given mode. */
void SES_WinningDataLoadTaskStart(u8 fileNo)
{
    Task *task;
    SesLoadWork *work;

    task = SYS_RgstTask(func_0053A468, 0x20, 0xFF);
    work = (SesLoadWork *)task->state;
    D_005950B8 = task;
    work->fileNo = fileNo;
    work->unk0 = 0;
    work->unk1 = 0;
    work->unk3 = 0;
    work->unk4 = 0;
    work->done = 0;
}

/* from ovl/sento/work/q0017/SES_WinningDataLoadEndCheck.c */
/* Returns nonzero once the winning data load task has finished. */
s32 SES_WinningDataLoadEndCheck(void)
{
    return ((SesLoadWork *)D_005950B8->state)->done != 0;
}

/* from ovl/sento/work/q0017/SES_WinningDataLoadTaskEnd.c */
/* Deletes the winning data load task. */
void SES_WinningDataLoadTaskEnd(void)
{
    SYS_DelTask(D_005950B8);
}

/* from ovl/sento/work/q0018/SES_EnshutsuDataAnalysis.c */
/* Builds the effect/sound/camera request list (D_005DEC90) for the battle performance entries of scene `no`. */
s32 SES_EnshutsuDataAnalysis(u8 no)
{
    s32 count;
    s32 flag;
    s32 kEnd;
    s32 prevCount;
    s32 i;
    s32 k;
    u16 idx;
    u8 end;
    u16 *p;
    u8 mask;
    u16 cam;
    s8 camFlags;
    s16 code;
    s16 wazaSe;
    s16 itemSe;
    s16 sceneSe;
    u16 sceneNo;
    s16 camIdx;
    u8 save;
    GlbRec1BAE8 *ms;
    u16 rowNo;
    GlbRec116D8 *waza;
    SesEnshutsuData *e;
    SesEnshutsuData *data;

    idx = D_005DFD10[no];
    end = D_005DFD10[no + 1];
    D_005E0ED8 = 0;
    flag = 0;
    p = D_005DEC90;
    data = D_005DFD28;
    count = 0;
    for (i = 199; i >= 0; i--) {
        p[i] = 0xFFFF;
    }
    for (; idx < end; idx++) {
        e = &data[idx];
        prevCount = count;
        k = D_00599E30[e->kind];
        kEnd = D_00599E30[e->kind + 1];
        if (e->kind != 0x5F) {
            if (e->attacker < 6 || func_0053D8D8(e->attacker) != 2) {
                count = func_0053BA10(e, count, no);
            } else {
                count = func_0053C2E8(e, count, no);
            }
        } else if (e->attacker < 6) {
            count = func_0053BA10(e, count, no);
        } else {
            mask = 0;
            for (i = 0; i < 2; i++) {
                if (((u16 *)&D_005E0FF8)[i] != 0xFFFF) {
                    ms = &GLB_DATA->unk1BAE8[((u16 *)&D_005E0FF8)[i]];
                    if ((ms->unk3A[4] == 0xFFFF || ms->unk3A[3] == 0xFFFF || ms->unk3A[5] == 0xFFFF)
                        && D_005960F0[ms->unk3A[0] - 0x10C] != 0xFF) {
                        mask |= 1 << (i + 1);
                        continue;
                    }
                }
                mask |= 1;
            }
            if (mask & 1) {
                for (i = 6; i < 11; i++) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF && func_0053D8D8(i) != 2) {
                        save = data[idx].attacker;
                        data[idx].attacker = i;
                        count = func_0053BA10(&data[idx], count, no);
                        data[idx].attacker = save;
                        break;
                    }
                }
            }
            if (mask & 2) {
                for (i = 6; i < 11; i++) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF
                        && GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2 == D_005E0FF8.unk0) {
                        save = data[idx].attacker;
                        data[idx].attacker = i;
                        count = func_0053C2E8(&data[idx], count, no);
                        data[idx].attacker = save;
                        break;
                    }
                }
            }
            if (mask & 4) {
                for (i = 6; i < 11; i++) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 != 0xFFFF
                        && GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2 == D_005E0FF8.unk2) {
                        save = data[idx].attacker;
                        data[idx].attacker = i;
                        count = func_0053C2E8(&data[idx], count, no);
                        data[idx].attacker = save;
                        break;
                    }
                }
            }
        }
        if (prevCount < count) {
            flag = 1;
        }
        p = &D_005DEC90[count];
        if (data[idx].kind == 6 || data[idx].kind == 7 || data[idx].kind == 8 || data[idx].kind == 0x53 || data[idx].kind == 0x54 || data[idx].kind == 0x55
            || data[idx].kind == 0x56 || data[idx].kind == 0x57 || data[idx].kind == 0x58 || data[idx].kind == 0x6B || data[idx].kind == 0x6C
            || data[idx].kind == 0x6D || data[idx].kind == 0x71 || data[idx].kind == 0x72 || data[idx].kind == 0x73) {
            if (func_0053D988(data[idx].tech) == 1) {
                flag = 1;
                count += 2;
                *p++ = D_00593D40[GLB_DATA->unk22FC[data[idx].tech & 0x7FFF].unk20].unk0;
                *p++ = D_00593D40[GLB_DATA->unk22FC[data[idx].tech & 0x7FFF].unk20].unk2;
            }
        }
        if (data[idx].kind != 0x5F) {
            for (; k < kEnd; k++) {
                code = D_0059A030[k];
                if (code == -2) {
                    for (i = 0; D_0059A130[data[idx].tech][i] != -1; i++) {
                        *p++ = D_0059A130[data[idx].tech][i];
                        count++;
                        flag = 1;
                    }
                    waza = &GLB_DATA->unk116D8[data[idx].tech];
                    if (waza->unk1A == 1 && data[idx].kind == 0x21) {
                        continue;
                    }
                    wazaSe = D_00595E00[data[idx].tech];
                    if (wazaSe >= 1000) {
                        if (D_005E0EB8[0].id != wazaSe - 1000 && D_005E0EB8[1].id != wazaSe - 1000) {
                            if (D_005E0EB8[0].id == -1) {
                                D_005E0EB8[0].id = wazaSe - 1000;
                                count++;
                                D_005E0EB8[0].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[0].id);
                            } else if (D_005E0EB8[1].id == -1) {
                                D_005E0EB8[1].id = wazaSe - 1000;
                                count++;
                                D_005E0EB8[1].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[1].id);
                            } else {
                                PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                            }
                            flag = 1;
                        } else if (D_005E0EB8[0].id == D_00595E00[data[idx].tech] - 1000) {
                            D_005E0EB8[1].id = D_005E0EB8[0].id;
                            D_005E0EB8[1].owner = data[idx].attacker;
                        } else {
                            D_005E0EB8[0].id = D_005E0EB8[1].id;
                            D_005E0EB8[0].owner = data[idx].attacker;
                        }
                    }
                } else if (code == -4) {
                    for (i = 0; D_0059A3F0[data[idx].tech][i] != -1; i++) {
                        *p++ = D_0059A3F0[data[idx].tech][i];
                        count++;
                        flag = 1;
                    }
                } else if (code == -3) {
                    rowNo = data[idx].tech - 0x354;
                    for (i = 0; D_0059AE58[rowNo][i] != -1; i++) {
                        flag = 1;
                        *p++ = D_0059AE58[rowNo][i];
                        count++;
                    }
                    itemSe = D_00596050[data[idx].tech - 0x354];
                    if (itemSe >= 1000) {
                        if (D_005E0EB8[0].id != itemSe - 1000 && D_005E0EB8[1].id != itemSe - 1000) {
                            if (D_005E0EB8[0].id == -1) {
                                D_005E0EB8[0].id = itemSe - 1000;
                                count++;
                                D_005E0EB8[0].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[0].id);
                            } else if (D_005E0EB8[1].id == -1) {
                                D_005E0EB8[1].id = itemSe - 1000;
                                count++;
                                D_005E0EB8[1].owner = data[idx].attacker;
                                *p++ = SNDDRV_GetFileId(D_005E0EB8[1].id);
                            } else {
                                PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                            }
                            flag = 1;
                        } else if (D_005E0EB8[0].id == D_00596050[data[idx].tech - 0x354] - 1000) {
                            D_005E0EB8[1].id = D_005E0EB8[0].id;
                            D_005E0EB8[1].owner = data[idx].attacker;
                        } else {
                            D_005E0EB8[0].id = D_005E0EB8[1].id;
                            D_005E0EB8[0].owner = data[idx].attacker;
                        }
                    }
                } else if (code == -5) {
                    *p++ = 0x412E;
                    count++;
                    if (D_005E0EB8[0].id == -1) {
                        D_005E0EB8[0].id = 0xEB;
                        count++;
                        D_005E0EB8[0].owner = data[idx].attacker;
                        *p++ = SNDDRV_GetFileId(D_005E0EB8[0].id);
                    } else if (D_005E0EB8[1].id == -1) {
                        D_005E0EB8[1].id = 0xEB;
                        count++;
                        D_005E0EB8[1].owner = data[idx].attacker;
                        *p++ = SNDDRV_GetFileId(D_005E0EB8[1].id);
                    } else {
                        PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                    }
                    flag = 1;
                } else if (code != -1) {
                    *p = code;
                    flag = 1;
                    count++;
                    p++;
                }
            }
        }
        camFlags = 0;
        switch (data[idx].kind) {
        case 0x04:
            if ((data[idx].tech & 0x7FFF) == 0x34F || (data[idx].tech & 0x7FFF) == 0x350) {
                cam = 0x25;
            } else {
                cam = 1;
            }
            break;
        case 0x59:
            if (data[idx].unk8 == 0x2B) {
                cam = 0x16;
            } else {
                cam = 0xFFFF;
            }
            break;
        case 0x06:
        case 0x07:
        case 0x08:
        case 0x71:
        case 0x72:
        case 0x73:
            if ((data[idx].attacker < 6 && data[idx].target < 6)
                || (data[idx].attacker >= 6 && data[idx].target >= 6)) {
                cam = 0x2A;
            } else {
                cam = 0;
            }
            break;
        case 0x6F:
            cam = 0x2A;
            break;
        case 0x53:
        case 0x54:
        case 0x55:
            cam = 0x15;
            break;
        case 0x09:
            cam = 4;
            break;
        case 0x5B:
            cam = 4;
            break;
        case 0x0A:
            cam = 5;
            break;
        case 0x00:
        case 0x0B:
        case 0x1E:
        case 0x1F:
        case 0x46:
            cam = 2;
            break;
        case 0x0C:
            cam = 3;
            break;
        case 0x0D:
        case 0x0E:
        case 0x48:
        case 0x62:
        case 0x64:
            cam = 0xA;
            break;
        case 0x18:
        case 0x19:
        case 0x1A:
        case 0x1B:
        case 0x21:
        case 0x2D:
        case 0x34:
        case 0x44:
        case 0x79:
        case 0x7A:
        case 0x7B:
            cam = 0x13;
            break;
        case 0x1C:
            cam = 8;
            break;
        case 0x12:
        case 0x13:
        case 0x14:
        case 0x15:
        case 0x16:
        case 0x1D:
        case 0x20:
        case 0x30:
        case 0x32:
        case 0x3A:
        case 0x3C:
        case 0x4D:
        case 0x4E:
        case 0x4F:
        case 0x50:
        case 0x51:
        case 0x52:
        case 0x6E:
        case 0x74:
        case 0x75:
        case 0x76:
        case 0x77:
            cam = 7;
            break;
        case 0x6B:
        case 0x6C:
        case 0x6D:
            cam = 0x1C;
            break;
        case 0x2A:
            if (data[idx].attacker >= 6 && data[idx].tech >= 0x31) {
                sceneNo = D_00595DC0[data[idx].tech - 0x31];
                if (sceneNo < 0x1C) {
                    sceneNo = data[idx].tech;
                }
            } else {
                sceneNo = data[idx].tech;
            }
            if (sceneNo >= 0x1C && sceneNo <= 0x30) {
                camIdx = sceneNo - 0x1C;
                for (i = D_0059AF20[camIdx]; i < D_0059AF20[camIdx + 1]; i++) {
                    SEC_RgstCameraData(D_0059AF50[i], data[idx].attacker, data[idx].target, sceneNo, 0);
                }
                cam = 0xFFFF;
            } else {
                cam = 0xD;
            }
            break;
        case 0x01:
        case 0x02:
        case 0x03:
        case 0x0F:
        case 0x10:
        case 0x11:
        case 0x27:
        case 0x28:
        case 0x29:
        case 0x2B:
        case 0x2C:
        case 0x42:
        case 0x49:
        case 0x5C:
        case 0x60:
        case 0x65:
        case 0x67:
        case 0x69:
        case 0x70:
            cam = 6;
            break;
        case 0x2E:
            cam = 0xE;
            break;
        case 0x2F:
        case 0x5D:
            cam = 0xB;
            break;
        case 0x22:
        case 0x23:
        case 0x24:
        case 0x25:
        case 0x26:
        case 0x36:
        case 0x38:
        case 0x3E:
        case 0x40:
        case 0x4A:
        case 0x4B:
        case 0x56:
        case 0x57:
        case 0x58:
            cam = 0xC;
            break;
        case 0x05:
        case 0x17:
        case 0x31:
        case 0x33:
        case 0x35:
        case 0x37:
        case 0x39:
        case 0x3B:
        case 0x3D:
        case 0x3F:
        case 0x41:
        case 0x43:
        case 0x45:
        case 0x47:
        case 0x4C:
        case 0x5A:
        case 0x61:
        case 0x63:
        case 0x66:
        case 0x68:
        case 0x6A:
        case 0x78:
        case 0x7C:
        case 0x7D:
        case 0x7E:
            cam = 0xFFFF;
            break;
        case 0x5E:
            cam = 0x1D;
            break;
        case 0x5F:
            cam = 0x18;
            break;
        }
        if (cam != 0xFFFF) {
            if (data[idx].flags & 1) {
                camFlags |= 1;
            }
            if (data[idx].flags & 2) {
                camFlags += 2;
            }
            if (data[idx].kind != 0x59) {
                SEC_RgstCameraData(cam, data[idx].attacker, data[idx].target, data[idx].tech & 0x7FFF, camFlags);
            } else if (data[idx].attacker < 6) {
                SEC_RgstCameraData(0x24, 1, 8, data[idx].tech, camFlags);
            } else {
                SEC_RgstCameraData(0x24, 8, 1, data[idx].tech, camFlags);
            }
        }
        if (data[idx].kind == 0x2A) {
            if (data[idx].attacker >= 6 && data[idx].tech >= 0x31) {
                sceneNo = D_00595DC0[data[idx].tech - 0x31];
            } else {
                sceneNo = data[idx].tech;
            }
            if (data[idx].attacker < 6) {
                sceneSe = D_00595E90[sceneNo];
            } else {
                sceneSe = D_00595F70[sceneNo];
            }
            if (sceneSe != -1) {
                if (D_005E0EB8[0].id == -1) {
                    D_005E0EB8[0].id = sceneSe;
                    D_005E0EB8[0].owner = data[idx].attacker;
                    D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[0].id);
                } else if (D_005E0EB8[1].id == -1) {
                    D_005E0EB8[1].id = sceneSe;
                    D_005E0EB8[1].owner = data[idx].attacker;
                    D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[1].id);
                } else {
                    PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                }
            }
            if (sceneNo >= 0x15 && sceneNo <= 0x22) {
                if (func_0053D988(data[idx].unk8) == 1) {
                    u16 itemNo = data[idx].unk8 & 0x7FFF;
                    D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk0;
                    D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk2;
                    if (sceneNo == 0x1C || sceneNo == 0x1E || sceneNo == 0x20 || sceneNo == 0x22) {
                        u16 itemNo = data[idx].unk8 & 0x7FFF;
                        D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk0;
                        D_005DEC90[count++] = D_00593D40[GLB_DATA->unk22FC[itemNo].unk20].unk2;
                    }
                    flag = 1;
                }
            }
        }
        if ((data[idx].kind >= 0x17 && data[idx].kind <= 0x1B) || data[idx].kind == 0x21 || data[idx].kind == 0x2D || data[idx].kind == 0x34 || data[idx].kind == 0x44
            || data[idx].kind == 0x45 || data[idx].kind == 0x78 || data[idx].kind == 0x79 || data[idx].kind == 0x7A || data[idx].kind == 0x7B) {
            if (data[idx].attacker >= 6 && func_0053D8D8(data[idx].attacker) == 2) {
                ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data[idx].attacker - 6].unk0].unk2];
                if (D_00596148[D_005960F0[ms->unk3A[0] - 0x10C]] != 0xFF) {
                    if (D_005E0EB8[2].id == -1) {
                        D_005E0EB8[2].id = 0xF6;
                        D_005E0EB8[2].owner = data[idx].attacker;
                        D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[2].id);
                    } else if (D_005E0EB8[3].id == -1) {
                        D_005E0EB8[3].id = 0xF6;
                        D_005E0EB8[3].owner = data[idx].attacker;
                        D_005DEC90[count++] = SNDDRV_GetFileId(D_005E0EB8[3].id);
                    } else {
                        PS2_SysError3("ADX SE REGIST ERROR", 0, 0, 0, 0);
                    }
                }
            }
        }
    }
    if (flag == 1) {
        D_005DEC90[count] = 0xFFFF;
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/q0019/SES_OpeningEnshutsuDataMake.c */
/* Builds the opening-scene play list: an entrance entry for every unit that can act (with its starting
 * status effect), a waiting entry for party members that cannot, and the per-unit "no entrance" flags.
 * The flag value 1 is written as !off (off is a local zero set before the loop): the original computes
 * it from a loop-invariant value, not from a literal. */
void SES_OpeningEnshutsuDataMake(void)
{
    u16 *header;
    SesEnshutsuEntry *entry;
    SesUnitEffect *effect;
    u8 count;
    u8 i;
    u8 off = 0;

    header = D_005DFD10;
    entry = (SesEnshutsuEntry *)D_005DFD28;
    effect = D_005DE7D8;
    count = 0;
    *header++ = 0;
    for (i = 0; i < 11; i++, effect++) {
        if (i < 3) {
            if (SentoNaibu_KodoKanoChk(i) == 0) {
                entry->unit = i;
                entry->target = i;
                entry->kind = 1;
                entry->unk0 = 0;
                entry->unk3 = 0;
                entry->unk6 = 0;
                entry->unk8 = 0;
                entry->unkC = 0;
                entry->unk10 = 0;
                entry->unk12 = 0;
                entry->unk14 = 0;
                entry->unk18 = 0;
                entry->charge = 0;
                entry->unk1C = 0;
                entry->unk20 = 0;
                entry->unk24 = 0;
                if (Naibu_MsJyotaiChk(i, 0) == 1) {
                    effect->effect[0] = SEF_FuncRgst(0x1E, i, i, 0, 0, 0, -1);
                    effect->flags |= 1;
                }
                count++;
                D_005E1C78[i] = 0;
                entry++;
            } else {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    entry->kind = 0x1B;
                    count++;
                    entry->unit = i;
                    entry->target = i;
                    entry->unk0 = 0;
                    entry->unk3 = 0;
                    entry->unk6 = 0;
                    entry->unk8 = 0;
                    entry->unkC = 0;
                    entry->unk10 = 0;
                    entry->unk12 = 0;
                    entry->unk14 = 0;
                    entry->unk18 = 0;
                    entry->charge = 0;
                    entry->unk1C = 0;
                    entry->unk20 = 0;
                    entry->unk24 = 0;
                    entry++;
                }
                D_005E1C78[i] = !off;
            }
        } else if (i >= 6 && SentoNaibu_KodoKanoChk(i) == 0) {
            entry->unit = i;
            entry->target = i;
            entry->kind = 1;
            entry->unk0 = 0;
            entry->unk3 = 0;
            entry->unk6 = 0;
            entry->unk8 = 0;
            entry->unkC = 0;
            entry->unk10 = 0;
            entry->unk12 = 0;
            entry->unk14 = 0;
            entry->unk18 = 0;
            entry->charge = 0;
            entry->unk1C = 0;
            entry->unk20 = 0;
            entry->unk24 = 0;
            if (Naibu_MsJyotaiChk(i, 0) == 1) {
                effect->effect[0] = SEF_FuncRgst(0x1E, i, i, 0, 0, 0, -1);
                effect->flags |= 1;
            }
            count++;
            D_005E1C78[i] = 0;
            entry++;
        } else {
            D_005E1C78[i] = !off;
        }
    }
    *header++ = count;
    *header = 0xFFFF;
}

/* from ovl/sento/work/n030/SES_CommandEnshutsuDataMake.c */
/* Builds the command-phase play list: an entry per unit able to act, and drops status effects that have worn off. */
void SES_CommandEnshutsuDataMake(void)
{
    u16 *header;
    SesEnshutsuEntry *entry;
    SesUnitEffect *effect;
    u8 count;
    u8 i;

    header = D_005DFD10;
    *header++ = 0;
    D_005E1C84 = 1;
    entry = D_005DFD28;
    effect = D_005DE7D8;
    count = 0;
    for (i = 0; i < 11; i++, effect++) {
        if (SentoNaibu_KodoKanoChk(i) == 0) {
            entry->unit = i;
            entry->target = i;
            entry->unk0 = 0;
            entry->unk3 = 0;
            entry->unk6 = 0;
            entry->unk8 = 0;
            entry->unkC = 0;
            entry->unk10 = 0;
            entry->unk12 = 0;
            entry->unk14 = 0;
            entry->unk18 = 0;
            entry->charge = 0;
            entry->unk1C = 0;
            entry->unk20 = 0;
            entry->unk24 = 0;
            if (D_005E0CF8[i] > 0) {
                entry->unkC = (s16)D_005E0CF8[i];
                entry->charge = SentoNaibu_GetNowCharge(i);
                entry->unk24 = 0xFFFFFFFF;
                if (D_005E0CE0[i] == 1) {
                    entry->kind = 0x7D;
                } else if (D_005E0CE0[i] == 2) {
                    entry->kind = 0x7E;
                } else {
                    entry->kind = 0x7C;
                }
            } else {
                if (D_005E0CE0[i] == 1) {
                    entry->kind = 0x49;
                } else if (D_005E0CE0[i] == 2) {
                    entry->kind = 0x5C;
                } else {
                    entry->kind = 1;
                }
            }
            if ((effect->flags & 1) && Naibu_MsJyotaiChk(i, 0) == 0) {
                effect->flags &= ~1;
                if (effect->effect[0] != 0xFF) {
                    SEF_FuncDelete(effect->effect[0]);
                    effect->effect[0] = 0xFF;
                }
            }
            if ((effect->flags & 2) && Naibu_MsJyotaiChk(i, 4) == 0) {
                effect->flags &= ~2;
                if (effect->effect[1] != 0xFF) {
                    SEF_FuncDelete(effect->effect[1]);
                    effect->effect[1] = 0xFF;
                }
                if (effect->flags & 4) {
                    effect->effect[2] = SEF_FuncRgst(0x20, i, i, 0, 0, 0, -1);
                }
            }
            if ((effect->flags & 4) && Naibu_MsJyotaiChk(i, 2) == 0) {
                effect->flags &= ~4;
                if (effect->effect[2] != 0xFF) {
                    SEF_FuncDelete(effect->effect[2]);
                    effect->effect[2] = 0xFF;
                }
            }
            if ((effect->flags & 8) && Naibu_CharJyotaiChk(i, 2) == 0) {
                effect->flags &= ~8;
            }
            count++;
            entry++;
        }
        D_005E0CE0[i] = 0;
        D_005E0CD0[i] = 0;
        D_005E0CF8[i] = 0;
    }
    D_005E0CF0.unk1 = 0;
    D_005E0CF0.unk0 = 0;
    *header++ = count;
    *header = 0xFFFF;
}

/* from ovl/sento/work/n030/SES_WinningEnshutsuDataMake.c */
/* Builds the victory-scene play list: a win-pose entry for every party unit still alive. */
void SES_WinningEnshutsuDataMake(void)
{
    u16 *header;
    SesEnshutsuEntry *entry;
    u8 count;
    u8 i;

    header = D_005DFD10;
    entry = D_005DFD28;
    count = 0;
    *header++ = 0;
    for (i = 0; i < 3; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && Naibu_GetNowHp(i) > 0) {
            entry->unit = i;
            entry->target = i;
            count++;
            entry->unk0 = 0;
            entry->unk3 = 0;
            entry->unk6 = 0;
            entry->unk8 = 0;
            entry->unkC = 0;
            entry->unk10 = 0;
            entry->unk12 = 0;
            entry->unk14 = 0;
            entry->unk18 = 0;
            entry->charge = 0;
            entry->unk1C = 0;
            entry->unk20 = 0;
            entry->unk24 = 0;
            entry->kind = 0x1C;
            entry++;
        }
    }
    *header++ = count;
    *header = 0xFFFF;
}

/* from ovl/sento/work/q0047/SES_KotaiEnshutsuDataCnv.c */
/* Builds the action result of a unit swap (kotai) between two units and converts it into play data.
 * The per-unit tables are reached through their own pointers (set up before the fill loop). */
void SES_KotaiEnshutsuDataCnv(u8 unitA, u8 unitB)
{
    SentoActResultInit *result = (SentoActResultInit *)actionResult;
    SentoActResultInit *next = result + 1;
    SentoActU8Table *hit = (SentoActU8Table *)result->hit;
    SentoActU8Table *unkED = (SentoActU8Table *)result->unkED;
    SentoActS32Table *unk174 = (SentoActS32Table *)result->unk174;
    SentoActS16Table *unk384 = (SentoActS16Table *)result->unk384;
    SentoActU8Table *charge = (SentoActU8Table *)result->unk48C;
    SentoActS32Table *hp = (SentoActS32Table *)result->hp;
    SentoActS16Table *tp = (SentoActS16Table *)result->tp;
    s32 i;
    s32 j;
    s32 none;

    D_005E0CC8 = unitB;
    D_005E0CC9 = unitA;
    for (i = 0; i < 11; i++) {
        for (j = 0; j < 12; j++) {
            hit->v[i][j] = 0xFF;
        }
    }
    result->chara[0] = unitA;
    result->kind = 7;
    result->chara[1] = unitB;
    none = -1;
    result->chara[2] = none;
    result->unk28 = none;
    result->unk68 = 0;
    result->unk32 = SentoNaibu_GetNowCharge(unitB);
    unk174->v[unitA][0] = 0;
    unk384->v[unitA][0] = 0;
    unkED->v[unitA][0] = result->unk28;
    hp->v[unitA][0] = Naibu_GetNowHp(unitB);
    tp->v[unitA][0] = Naibu_GetNowTp(unitB);
    charge->v[unitA][0] = result->unk32;
    hit->v[unitB][0] = 7;
    result->unk12[0] = 1;
    unk174->v[unitB][0] = 0;
    unk384->v[unitB][0] = 0;
    unkED->v[unitB][0] = 0;
    hp->v[unitB][0] = Naibu_GetNowHp(unitA);
    tp->v[unitB][0] = Naibu_GetNowTp(unitA);
    charge->v[unitB][0] = SentoNaibu_GetNowCharge(unitA);
    next->chara[0] = 0xFF;
    SES_EnshutsuSaiseDataCnv();
    D_005E0CCA = 1;
}

/* from ovl/sento/work/q0020/SES_EnshutsuSaiseDataCnv.c */
/* Converts this turn's action results (and counters) into the list of battle-scene play entries. */
u32 SES_EnshutsuSaiseDataCnv(void)
{
    /* The order of these declarations matters for matching (spill slots, hoisted values). */
    u8 list[12];
    u16 weapons[9];
    u8 i;
    u8 t;
    u8 ci;
    u8 hits;
    s32 isCounter;
    s32 kakuto;
    s32 side;
    u8 sk;
    u16 wsave;
    u16 wno;
    u16 count;
    u8 *cntUser;
    u16 *countp;
    SesEnshutsuEntry *e;
    SesActResult *cr;
    SesActResult *act;
    GlbRecBFA8 *rec;
    SesSkillAnim *tbl;
    u8 j;
    u8 k;
    u8 m;
    u8 n;
    u8 end;
    u8 animIdx;
    u8 attacker;
    u8 tgt;
    u8 r;
    u8 skillType;
    u16 hitKind[1];     /* 16-bit temporary: the original picks 0x13/0x74 into one and stores it once */
    u16 shot1;
    u16 shot2;
    u16 shot3;
    u16 shot4;
    u16 shot5;
    u16 waza;
    u16 animKind;
    s32 mode;
    s32 skip;
    s32 p;
    SesAnimSlot *animSlot;
    s32 slot;

    i = 0;
    count = 0;
    countp = D_005DFD10;
    *countp++ = 0;
    e = D_005DFD28;
    act = (SesActResult *)actionResult;
    cntUser = counterUser;
    for (p = 0; p < 100; p++, e++) {
        e->unk0 = 0;
        e->unit = 0;
        e->target = 0;
        e->unk3 = 0;
        e->kind = 0;
        e->unk6 = 0;
        e->unk8 = 0;
        e->unkC = 0;
        e->unk10 = 0;
        e->unk12 = 0;
        e->unk14 = 0;
        e->unk18 = 0;
        e->charge = 0;
        e->unk1C = 0;
        e->unk20 = 0;
        e->unk24 = 0xFFFFFFFF;
    }
    e = D_005DFD28;
    for (; i < 8 && act->unit != 0xFF; i++, act++, countp++, cntUser++) {
        ci = 0;
        t = 0;
        j = 0;
        attacker = act->unit;
        tgt = act->target[0];
        switch (act->kind) {
        case 1:
            waza = act->waza;
            e->unk6 = waza;
            e->unk8 = 0;
            if (act->result[tgt][0] != 0x1F) {
                r = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[waza & 0x7FFF].unk20].unkF;
                if (r < 5 || r == 0x1B || r == 0x1C || r == 0x23) {
                    for (; (tgt = act->target[t]) != 0xFF; t++) {
                        hits = act->hitNum[t];
                        if (act->result[attacker][0] != 0xFF && act->counter[0] != 0xFF
                            && act->result[act->counter[0]][0] == 0x1C) {
                            e->target = tgt;
                            e->unit = attacker;
                            e->kind = 0x65;
                            e->unkC = act->unk2C;
                            count++;
                            e->unk10 = act->unk30;
                            e->unk12 = act->unk28;
                            e->unk14 = act->unk34;
                            e->unk18 = act->unk38;
                            e->charge = act->unk32;
                            e++;
                            e->unit = act->counter[j];
                            e->target = attacker;
                            shot1 = skCounterShotWeapon[act->counter[j]];
                            e->unk8 = 0x1F;
                            wno = shot1 & 0x7FFF;
                            e->unk6 = shot1;
                            rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[wno].unk20];
                            switch (rec->unk14 & 0x1F) {
                            case 0:
                                e->kind = 0x6C;
                                break;
                            case 1: case 2:
                                e->kind = 0x6C;
                                break;
                            case 3: case 4:
                                e->kind = 0x6D;
                                break;
                            case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                e->kind = 0x6B;
                                break;
                            }
                            e->unkC = act->unk174[e->unit][j];
                            e->unk10 = act->unk384[e->unit][j];
                            e->unk12 = act->unkED[e->unit][j];
                            count++;
                            e->unk14 = act->unk510[e->unit][j];
                            e->unk18 = act->unk720[e->unit][j];
                            e->charge = act->unk48C[e->unit][j];
                            e++;
                            e->unit = attacker;
                            e->target = attacker;
                            if (act->result[attacker][j] == 0x14) {
                                e->kind = 0x1D;
                            } else if (act->result[attacker][j] != 0x12 && act->result[attacker][j] != 0x13) {
                                switch (rec->unk14 & 0x1F) {
                                case 0:
                                    e->kind = 0x15;
                                    break;
                                case 1: case 2:
                                    e->kind = 0x15;
                                    break;
                                case 3: case 4:
                                    e->kind = 0x16;
                                    break;
                                case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                    e->kind = 0x14;
                                    break;
                                }
                                if (act->result[attacker][j] == 0xE) {
                                    e->unk0 |= 1;
                                }
                            } else {
                                switch (rec->unk14 & 0x1F) {
                                case 0:
                                    e->kind = 0x19;
                                    break;
                                case 1: case 2:
                                    e->kind = 0x19;
                                    break;
                                case 3: case 4:
                                    e->kind = 0x1A;
                                    break;
                                case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                    e->kind = 0x18;
                                    break;
                                }
                                e->unk0 |= 2;
                                if (act->result[attacker][j] == 0x13) {
                                    e->unk0 |= 1;
                                }
                            }
                            e->unk6 = wno;
                            e->unkC = act->unk174[attacker][j];
                            count++;
                            e->unk10 = act->unk384[attacker][j];
                            e->unk12 = act->unkED[attacker][j];
                            e->unk14 = act->unk510[attacker][j];
                            e->unk18 = act->unk720[attacker][j];
                            e->charge = act->unk48C[attacker][j];
                            e->unk1C = act->unk828[attacker][j];
                            e->unk20 = act->unkA38[attacker][j];
                            e->unk24 = act->unk3C[attacker];
                            e++;
                            continue;
                        }
                        for (j = 0; j < hits; j++) {
                            e->unit = attacker;
                            side = 0;
                            e->target = tgt;
                            e->unk3 = act->unk68;
                            if (attacker < 6) {
                                if (tgt < 6) {
                                    side = (attacker != tgt) ? 1 : 2;
                                }
                            } else if (tgt >= 6) {
                                side = (attacker != tgt) ? 1 : 2;
                            }
                            if (side == 0) {
                                e->kind = 4;
                            } else if (side == 1) {
                                e->kind = 0x6F;
                            } else {
                                e->kind = 0x70;
                            }
                            wno = e->unk6;
                            if (act->result[tgt][j] == 0xE || act->result[tgt][j] == 0x13) {
                                e->unk0 |= 1;
                            }
                            if (act->result[tgt][j] == 0x12 || act->result[tgt][j] == 0x13) {
                                e->unk0 |= 2;
                            }
                            count++;
                            e->unkC = act->unk2C;
                            e->unk10 = act->unk30;
                            e->unk12 = act->unk28;
                            e->unk14 = act->unk34;
                            e->unk18 = act->unk38;
                            e->charge = act->unk32;
                            e++;
                            e->unit = tgt;
                            e->target = tgt;
                            if (act->result[tgt][j] == 0x14) {
                                e->kind = 0x1D;
                            } else if (act->result[tgt][j] == 0xF || act->result[tgt][j] == 0xC) {
                                e->kind = 0x28;
                            } else {
                                if (act->result[tgt][j] != 0x12 && act->result[tgt][j] != 0x13) {
                                    if (side == 0) {
                                        e->kind = 0x12;
                                    } else {
                                        hitKind[0] = (side == 1) ? 0x13 : 0x74;
                                        e->kind = hitKind[0];
                                    }
                                    if (act->result[tgt][j] == 0xE) {
                                        e->unk0 |= 1;
                                    }
                                } else {
                                    if (side == 0) {
                                        e->kind = 0x17;
                                    } else if (side == 1) {
                                        e->kind = 0x45;
                                    } else {
                                        e->kind = 0x78;
                                    }
                                    e->unk0 |= 2;
                                    if (act->result[tgt][j] == 0x13) {
                                        e->unk0 |= 1;
                                    }
                                }
                            }
                            e->unk6 = wno;
                            e->unkC = act->unk174[tgt][j];
                            e->unk10 = act->unk384[tgt][j];
                            count++;
                            e->unk12 = act->unkED[tgt][j];
                            e->unk14 = act->unk510[tgt][j];
                            e->unk18 = act->unk720[tgt][j];
                            e->charge = act->unk48C[tgt][j];
                            e->unk1C = act->unk828[tgt][j];
                            e->unk20 = act->unkA38[tgt][j];
                            e->unk24 = act->unk3C[tgt];
                            e++;
                        }
                        isCounter = 0;
                        cr = &counterResult[i][ci];
                        if (ci < *cntUser && cr->unit == tgt) {
                            if (cr->result[tgt][ci] != 0xFF && cr->counter[0] != 0xFF
                                && cr->result[cr->counter[0]][0] == 0x1B) {
                                hits = cr->hitNum[ci];
                                for (j = 0; j < hits; j++) {
                                    e->unit = cr->counter[j];
                                    e->target = tgt;
                                    shot2 = skCounterShotWeapon[cr->counter[j]];
                                    e->unk8 = 0x1D;
                                    wno = shot2 & 0x7FFF;
                                    e->unk6 = shot2;
                                    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[wno].unk20];
                                    switch (rec->unk14 & 0x1F) {
                                    case 0:
                                        e->kind = 0x6C;
                                        break;
                                    case 1: case 2:
                                        e->kind = 0x6C;
                                        break;
                                    case 3: case 4:
                                        e->kind = 0x6D;
                                        break;
                                    case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                        e->kind = 0x6B;
                                        break;
                                    }
                                    e->unkC = cr->unk174[e->unit][j];
                                    e->unk10 = cr->unk384[e->unit][j];
                                    e->unk12 = cr->unkED[e->unit][j];
                                    count++;
                                    e->unk14 = cr->unk510[e->unit][j];
                                    e->unk18 = cr->unk720[e->unit][j];
                                    e->charge = cr->unk48C[e->unit][j];
                                    e++;
                                    e->unit = tgt;
                                    e->target = tgt;
                                    if (cr->result[tgt][j] == 0x14) {
                                        e->kind = 0x1D;
                                    } else if (cr->result[tgt][j] != 0x12 && cr->result[tgt][j] != 0x13) {
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            e->kind = 0x15;
                                            break;
                                        case 1: case 2:
                                            e->kind = 0x15;
                                            break;
                                        case 3: case 4:
                                            e->kind = 0x16;
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            e->kind = 0x14;
                                            break;
                                        }
                                        if (cr->result[tgt][j] == 0xE) {
                                            e->unk0 |= 1;
                                        }
                                    } else {
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            e->kind = 0x19;
                                            break;
                                        case 1: case 2:
                                            e->kind = 0x19;
                                            break;
                                        case 3: case 4:
                                            e->kind = 0x1A;
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            e->kind = 0x18;
                                            break;
                                        }
                                        e->unk0 |= 2;
                                        if (cr->result[tgt][j] == 0x13) {
                                            e->unk0 |= 1;
                                        }
                                    }
                                    e->unk6 = wno;
                                    e->unkC = cr->unk174[tgt][j];
                                    count++;
                                    e->unk10 = cr->unk384[tgt][j];
                                    e->unk12 = cr->unkED[tgt][j];
                                    e->unk14 = cr->unk510[tgt][j];
                                    e->unk18 = cr->unk720[tgt][j];
                                    e->charge = cr->unk48C[tgt][j];
                                    e->unk1C = cr->unk828[tgt][j];
                                    e->unk20 = cr->unkA38[tgt][j];
                                    e->unk24 = cr->unk3C[tgt];
                                    e++;
                                }
                                ci++;
                            } else {
                                e->unit = tgt;
                                e->target = attacker;
                                count++;
                                e->unk3 = cr->unk68;
                                e->kind = 5;
                                e->unk6 = cr->waza;
                                wno = e->unk6;
                                e->unkC = cr->unk2C;
                                e->unk10 = cr->unk30;
                                e->unk12 = cr->unk28;
                                e->unk14 = cr->unk34;
                                e->unk18 = cr->unk38;
                                e->charge = cr->unk32;
                                e++;
                                e->unit = attacker;
                                e->target = attacker;
                                if (cr->result[attacker][0] == 0x14) {
                                    e->kind = 0x1D;
                                } else if (cr->result[attacker][0] == 0xF || cr->result[attacker][0] == 0xC) {
                                    e->kind = 0x29;
                                } else {
                                    if (cr->result[attacker][0] == 0x12 || cr->result[attacker][0] == 0x13) {
                                        e->kind = 0x45;
                                        isCounter = 1;
                                        e->unk0 |= 2;
                                        if (cr->result[attacker][0] == 0x13) {
                                            e->unk0 |= 1;
                                        }
                                    } else {
                                        e->kind = 0x13;
                                        if (cr->result[attacker][0] == 0xE) {
                                            e->unk0 |= 1;
                                        }
                                    }
                                }
                                e->unk6 = wno;
                                e->unkC = cr->unk174[attacker][0];
                                count++;
                                ci++;
                                e->unk10 = cr->unk384[attacker][0];
                                e->unk12 = cr->unkED[attacker][0];
                                e->unk14 = cr->unk510[attacker][0];
                                e->unk18 = cr->unk720[attacker][0];
                                e->charge = cr->unk48C[attacker][0];
                                e->unk1C = cr->unk828[attacker][0];
                                e->unk20 = cr->unkA38[attacker][0];
                                e->unk24 = cr->unk3C[attacker];
                                e++;
                            }
                        }
                        if (isCounter == 0 && (act->waza < 0x34F || act->waza > 0x352) && ci != 0) {
                            if ((cr->result[attacker][0] == 0x12 || cr->result[attacker][0] == 0x13) && attacker < 6) {
                                e->kind = 0x1B;
                                e->unit = attacker;
                                e->target = attacker;
                                e->unk0 |= 2;
                                if (cr->result[attacker][0] == 0x13) {
                                    e->unk0 |= 1;
                                }
                                e++;
                                count++;
                            }
                        }
                    }
                } else {
                    for (; (tgt = act->target[t]) != 0xFF; t++) {
                        hits = act->hitNum[t];
                        if (act->result[attacker][0] != 0xFF && act->counter[0] != 0xFF
                            && act->result[act->counter[0]][0] == 0x1D) {
                            e->unit = attacker;
                            e->target = tgt;
                            e->kind = 0x65;
                            e->unkC = act->unk2C;
                            count++;
                            e->unk10 = act->unk30;
                            e->unk12 = act->unk28;
                            e->unk14 = act->unk34;
                            e->unk18 = act->unk38;
                            e->charge = act->unk32;
                            e++;
                            e->unit = act->counter[j];
                            e->target = attacker;
                            shot3 = skCounterShotWeapon[act->counter[j]];
                            e->unk8 = 0x21;
                            wno = shot3 & 0x7FFF;
                            e->unk6 = shot3;
                            rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[wno].unk20];
                            switch (rec->unk14 & 0x1F) {
                            case 0:
                                e->kind = 0x6C;
                                break;
                            case 1: case 2:
                                e->kind = 0x6C;
                                break;
                            case 3: case 4:
                                e->kind = 0x6D;
                                break;
                            case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                e->kind = 0x6B;
                                break;
                            }
                            e->unkC = act->unk174[e->unit][j];
                            e->unk10 = act->unk384[e->unit][j];
                            e->unk12 = act->unkED[e->unit][j];
                            count++;
                            e->unk14 = act->unk510[e->unit][j];
                            e->unk18 = act->unk720[e->unit][j];
                            e->charge = act->unk48C[e->unit][j];
                            e++;
                            e->unit = attacker;
                            e->target = attacker;
                            if (act->result[attacker][j] == 0x14) {
                                e->kind = 0x1D;
                            } else if (act->result[attacker][j] != 0x12 && act->result[attacker][j] != 0x13) {
                                switch (rec->unk14 & 0x1F) {
                                case 0:
                                    e->kind = 0x15;
                                    break;
                                case 1: case 2:
                                    e->kind = 0x15;
                                    break;
                                case 3: case 4:
                                    e->kind = 0x16;
                                    break;
                                case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                    e->kind = 0x14;
                                    break;
                                }
                                if (act->result[attacker][j] == 0xE) {
                                    e->unk0 |= 1;
                                }
                            } else {
                                isCounter = 1;
                                switch (rec->unk14 & 0x1F) {
                                case 0:
                                    e->kind = 0x19;
                                    break;
                                case 1: case 2:
                                    e->kind = 0x19;
                                    break;
                                case 3: case 4:
                                    e->kind = 0x1A;
                                    break;
                                case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                    e->kind = 0x18;
                                    break;
                                }
                                e->unk0 |= 2;
                                if (act->result[attacker][j] == 0x13) {
                                    e->unk0 |= 1;
                                }
                            }
                            e->unk6 = wno;
                            e->unkC = act->unk174[attacker][j];
                            count++;
                            e->unk10 = act->unk384[attacker][j];
                            e->unk12 = act->unkED[attacker][j];
                            e->unk14 = act->unk510[attacker][j];
                            e->unk18 = act->unk720[attacker][j];
                            e->charge = act->unk48C[attacker][j];
                            e->unk1C = act->unk828[attacker][j];
                            e->unk20 = act->unkA38[attacker][j];
                            e->unk24 = act->unk3C[attacker];
                            attacker = tgt;
                            e++;
                        } else {
                            rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[act->waza & 0x7FFF].unk20];
                            for (j = 0; j < hits; j++) {
                                e->unit = attacker;
                                e->target = tgt;
                                side = (attacker == tgt) ? 2 : 0;
                                wno = e->unk6;
                                e->unk3 = act->unk68;
                                switch (rec->unk14 & 0x1F) {
                                case 0:
                                    e->kind = side == 0 ? 7 : 0x72;
                                    break;
                                case 1: case 2:
                                    e->kind = side == 0 ? 7 : 0x72;
                                    break;
                                case 3: case 4:
                                    e->kind = side == 0 ? 8 : 0x73;
                                    break;
                                case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                    e->kind = side == 0 ? 6 : 0x71;
                                    break;
                                }
                                if (act->result[tgt][j] == 0xE || act->result[tgt][j] == 0x13) {
                                    e->unk0 |= 1;
                                }
                                if (act->result[tgt][j] == 0x12 || act->result[tgt][j] == 0x13) {
                                    e->unk0 |= 2;
                                }
                                count++;
                                e->unkC = act->unk2C;
                                e->unk10 = act->unk30;
                                e->unk12 = act->unk28;
                                e->unk14 = act->unk34;
                                e->unk18 = act->unk38;
                                e->charge = act->unk32;
                                e++;
                                e->unit = tgt;
                                e->target = tgt;
                                if (act->result[tgt][j] == 0x14) {
                                    e->kind = 0x1D;
                                } else if (act->result[tgt][j] == 0xF || act->result[tgt][j] == 0xC) {
                                    e->kind = 0x27;
                                } else {
                                    if (act->result[tgt][j] != 0x12 && act->result[tgt][j] != 0x13) {
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            e->kind = side == 0 ? 0x15 : 0x76;
                                            break;
                                        case 1: case 2:
                                            e->kind = side == 0 ? 0x15 : 0x76;
                                            break;
                                        case 3: case 4:
                                            e->kind = side == 0 ? 0x16 : 0x77;
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            e->kind = side == 0 ? 0x14 : 0x75;
                                            break;
                                        }
                                        if (act->result[tgt][j] == 0xE) {
                                            e->unk0 |= 1;
                                        }
                                    } else {
                                        isCounter = 1;
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            e->kind = side == 0 ? 0x19 : 0x7A;
                                            break;
                                        case 1: case 2:
                                            e->kind = side == 0 ? 0x19 : 0x7A;
                                            break;
                                        case 3: case 4:
                                            e->kind = side == 0 ? 0x1A : 0x7B;
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            e->kind = side == 0 ? 0x18 : 0x79;
                                            break;
                                        }
                                        e->unk0 |= 2;
                                        if (act->result[tgt][j] == 0x13) {
                                            e->unk0 |= 1;
                                        }
                                    }
                                }
                                if (act->result[tgt][j] == 0xE || act->result[tgt][j] == 0x13) {
                                    e->unk0 |= 1;
                                }
                                e->unk6 = wno;
                                e->unkC = act->unk174[tgt][j];
                                e->unk10 = act->unk384[tgt][j];
                                count++;
                                e->unk12 = act->unkED[tgt][j];
                                e->unk14 = act->unk510[tgt][j];
                                e->unk18 = act->unk720[tgt][j];
                                e->charge = act->unk48C[tgt][j];
                                e->unk1C = act->unk828[tgt][j];
                                e->unk20 = act->unkA38[tgt][j];
                                e->unk24 = act->unk3C[tgt];
                                e++;
                            }
                        }
                        if (isCounter == 0 || side != 2) {
                            e->kind = 1;
                            count++;
                            e->unit = attacker;
                            e->target = attacker;
                            e++;
                        }
                    }
                }
            } else {
                e->kind = 0x65;
                e->unit = attacker;
                e->target = tgt;
                count++;
                e->unkC = act->unk2C;
                count++;
                e->unk10 = act->unk30;
                e->unk12 = act->unk28;
                e->unk14 = act->unk34;
                e->unk18 = act->unk38;
                e->charge = act->unk32;
                e++;
                e->target = tgt;
                e->unit = attacker;
                e->unk3 = act->unk68;
                e->kind = 0x66;
                e->unkC = act->unk174[attacker][0];
                e->unk10 = act->unk30;
                e->unk12 = act->unk28;
                e->unk14 = act->unk34;
                e->unk18 = act->unk38;
                e->charge = act->unk32;
                e++;
            }
            break;
        case 2:
            if (act->result[attacker][0] != 0x1F) {
                if (GLB_DATA->unk116D8[act->waza].unk1A == 1) {
                    e->unit = attacker;
                    e->kind = 0x5E;
                    e->target = attacker;
                    tgt = 1;
                    if (attacker <= 5) {
                        tgt = 8;
                    }
                    e->unk6 = act->waza;
                    count++;
                    e->unk8 = act->unk10;
                    count++;
                    e->unkC = act->unk2C;
                    e->unk10 = act->unk30;
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk34;
                    e->unk18 = act->unk38;
                    e->charge = act->unk32;
                    e++;
                    e->unit = tgt;
                    e->target = tgt;
                    e->kind = 0x5F;
                    e->unk6 = act->waza;
                    e->unk8 = act->unk10;
                    e->unkC = act->unk2C;
                    e->unk10 = act->unk30;
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk34;
                    e->unk18 = act->unk38;
                    e->charge = act->unk32;
                    e++;
                    m = 0;
                    for (t = 0; t < 11 && (tgt = act->target[t]) != 0xFF; t++) {
                        if (act->result[tgt][0] == 0x16) {
                            list[m++] = tgt;
                        }
                    }
                    for (k = 0; k < m; k++) {
                        tgt = list[k];
                        e->unit = tgt;
                        e->target = tgt;
                        if (m < 2) {
                            e->kind = 0x2D;
                        } else if (k + 1 == m) {
                            e->kind = 0x44;
                        } else {
                            e->kind = 0x43;
                        }
                        if (act->result[tgt][0] == 0x13) {
                            e->unk0 |= 1;
                        }
                        e->unk6 = act->waza;
                        e->unk8 = 0;
                        e->unkC = act->unk174[tgt][j];
                        count++;
                        e->unk10 = act->unk384[tgt][j];
                        e->unk12 = act->unkED[tgt][0];
                        e->unk14 = act->unk510[tgt][j];
                        e->unk18 = act->unk720[tgt][j];
                        e->charge = act->unk48C[tgt][0];
                        e->unk1C = act->unk828[tgt][j];
                        e->unk20 = act->unkA38[tgt][j];
                        e->unk24 = act->unk3C[tgt];
                        e++;
                    }
                    e->unit = attacker;
                    count++;
                    e->target = act->target[0];
                    e->kind = 0x60;
                    e->unk6 = act->waza;
                    e->unk8 = 0;
                    e++;
                } else {
                    e->target = tgt;
                    e->unit = attacker;
                    e->unk3 = act->unk68;
                    if (GLB_DATA->unk116D8[act->waza].unk1A >= 7 && GLB_DATA->unk116D8[act->waza].unk1A <= 10) {
                        e->kind = 0x1E;
                    } else if (GLB_DATA->unk116D8[act->waza].unk1A == 0) {
                        e->kind = 0x46;
                    } else {
                        e->kind = 0xB;
                    }
                    if (e->kind != 0x46 && e->kind != 0x1E) {
                        if (attacker < 6) {
                            GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[attacker]].unk0];

                            for (p = 0; p < 6; p++) {
                                if (ms->unk22[p].type == 0 && SES_KakutoFileLoadCheck(ms->unk22[p].part) == 0) {
                                    e->kind = 0x1F;
                                    break;
                                }
                            }
                        } else {
                            GlbRec1BAE8 *teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[attacker - 6].unk0].unk2];

                            for (p = 0; p < 6; p++) {
                                if (teki->unk22[p].type == 0 && SES_KakutoFileLoadCheck(teki->unk22[p].part) == 0) {
                                    e->kind = 0x1F;
                                    break;
                                }
                            }
                        }
                    }
                    count++;
                    e->unk6 = act->waza;
                    e->unk8 = 0;
                    e->unkC = act->unk2C;
                    e->unk10 = act->unk30;
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk34;
                    e->unk18 = act->unk38;
                    e->charge = act->unk32;
                    e++;
                    for (t = 0; t < 11; t++) {
                        if (act->target[t] == 0xFF) {
                            break;
                        }
                    }
                    n = t;
                    for (t = 0; t < n; t++) {
                        hits = act->hitNum[t];
                        tgt = act->target[t];
                        for (j = 0; j < hits; j++) {
                            e->unit = tgt;
                            e->target = tgt;
                            switch (GLB_DATA->unk116D8[act->waza].unk1A) {
                            case 0:
                            case 2:
                                if (act->result[tgt][j] == 0x16) {
                                    e->kind = (n < 2) ? 0x21 : (t + 1 == n) ? 0x34 : 0x33;
                                } else {
                                    e->kind = (n < 2) ? 0x20 : (t + 1 != n) ? 0x31 : 0x32;
                                }
                                if (act->result[tgt][j] == 0xE || act->result[tgt][j] == 0x13) {
                                    e->unk0 |= 1;
                                }
                                break;
                            case 1:
                            case 3:
                                e->kind = (n < 2) ? 0x30 : (t + 1 == n) ? 0x3C : 0x3B;
                                break;
                            case 5:
                                e->kind = (n < 2) ? 0x2E : (t + 1 == n) ? 0x3A : 0x39;
                                break;
                            case 4:
                            case 6:
                            case 11:
                            case 12:
                                e->kind = (n < 2) ? 0x23 : (t + 1 == n) ? 0x38 : 0x37;
                                break;
                            case 13:
                                e->kind = (n < 2) ? 0x42 : (t + 1 == n) ? 0x42 : 0x41;
                                break;
                            case 7:
                            case 8:
                            case 9:
                            case 10:
                                if (n < 2) {
                                    e->kind = (act->waza == 0x16 || act->waza == 0x17 || act->waza == 0x41) ? 0x4A : 0x22;
                                } else {
                                    e->kind = (t + 1 != n) ? 0x35 : 0x36;
                                }
                                break;
                            case 14:
                                if (act->waza == 0x39) {
                                    e->kind = 0x2F;
                                } else if (act->waza == 0x3A) {
                                    e->kind = (t + 1 == n) ? 0x62 : 0x61;
                                }
                                break;
                            case 15:
                            case 16:
                            case 17:
                                break;
                            }
                            e->unk6 = act->waza;
                            e->unk8 = 0;
                            e->unkC = act->unk174[tgt][j];
                            e->unk10 = act->unk384[tgt][j];
                            count++;
                            e->unk12 = act->unkED[tgt][j];
                            e->unk14 = act->unk510[tgt][j];
                            e->unk18 = act->unk720[tgt][j];
                            e->charge = act->unk48C[tgt][j];
                            e->unk1C = act->unk828[tgt][j];
                            e->unk20 = act->unkA38[tgt][j];
                            e->unk24 = act->unk3C[tgt];
                            e++;
                        }
                    }
                }
            } else {
                e->kind = 0x67;
                e->unit = attacker;
                e->target = tgt;
                count++;
                e->unk6 = act->waza;
                count++;
                e->unk8 = act->unk10;
                e->unkC = act->unk2C;
                e->unk10 = act->unk30;
                e->unk12 = act->unk28;
                e->unk14 = act->unk34;
                e->unk18 = act->unk38;
                e->charge = act->unk32;
                e++;
                e->target = tgt;
                e->unit = attacker;
                e->unk3 = act->unk68;
                e->kind = 0x68;
                e->unkC = act->unk174[attacker][0];
                e->unk10 = act->unk30;
                e->unk12 = act->unk28;
                e->unk14 = act->unk34;
                e->unk18 = act->unk38;
                e->charge = act->unk32;
                e++;
            }
            break;
        case 3:
            sk = act->waza;
            if (act->result[attacker][0] != 0x1F) {
                if (!(attacker < 6) && sk >= 0x31) {
                    sk = D_00595DC0[sk - 0x31];
                }
                if (act->result[attacker][0] != 0xFF && act->counter[0] != 0xFF
                    && (act->result[act->counter[0]][0] == 0x1C || act->result[act->counter[0]][0] == 0x1D)) {
                    e->target = tgt;
                    e->kind = 0x69;
                    e->unit = attacker;
                    count++;
                    e->unk6 = act->waza;
                    e->unk8 = act->unk10;
                    e->unkC = act->unk2C;
                    e->unk10 = act->unk30;
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk34;
                    e->unk18 = act->unk38;
                    e->charge = act->unk32;
                    e++;
                    wsave = act->unk10;
                    if (wsave != 0xFFFF) {
                        wsave &= 0x7FFF;
                    }
                    if (SK_ChargeTypeCheck(sk, wsave, 1) == 1) {
                        e->unk8 = 0x1F;
                    } else if (SK_ChargeTypeCheck(sk, wsave, 2) == 1) {
                        e->unk8 = 0x21;
                    }
                    e->unit = act->counter[0];
                    e->target = attacker;
                    e->unk6 = skCounterShotWeapon[act->counter[0]];
                    e->unit = act->counter[0];
                    shot4 = skCounterShotWeapon[act->counter[0]];
                    wno = shot4 & 0x7FFF;
                    e->unk6 = shot4;
                    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[wno].unk20];
                    switch (rec->unk14 & 0x1F) {
                    case 0:
                        e->kind = 0x6C;
                        break;
                    case 1: case 2:
                        e->kind = 0x6C;
                        break;
                    case 3: case 4:
                        e->kind = 0x6D;
                        break;
                    case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                        e->kind = 0x6B;
                        break;
                    }
                    e->unkC = act->unk174[e->unit][j];
                    count++;
                    e->unk10 = act->unk384[e->unit][j];
                    e->unk12 = act->unkED[e->unit][j];
                    e->unk14 = act->unk510[e->unit][j];
                    e->unk18 = act->unk720[e->unit][j];
                    e->charge = act->unk48C[e->unit][j];
                    e++;
                    e->unit = attacker;
                    e->target = attacker;
                    if (act->result[attacker][j] == 0x14) {
                        e->kind = 0x1D;
                    } else if (act->result[attacker][j] != 0x12 && act->result[attacker][j] != 0x13) {
                        switch (rec->unk14 & 0x1F) {
                        case 0:
                            e->kind = 0x15;
                            break;
                        case 1: case 2:
                            e->kind = 0x15;
                            break;
                        case 3: case 4:
                            e->kind = 0x16;
                            break;
                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                            e->kind = 0x14;
                            break;
                        }
                        if (act->result[attacker][j] == 0xE) {
                            e->unk0 |= 1;
                        }
                    } else {
                        switch (rec->unk14 & 0x1F) {
                        case 0:
                            e->kind = 0x19;
                            break;
                        case 1: case 2:
                            e->kind = 0x19;
                            break;
                        case 3: case 4:
                            e->kind = 0x1A;
                            break;
                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                            e->kind = 0x18;
                            break;
                        }
                        e->unk0 |= 2;
                        if (act->result[attacker][j] == 0x13) {
                            e->unk0 |= 1;
                        }
                    }
                    e->unk6 = wno;
                    count++;
                    e->unkC = act->unk174[attacker][j];
                    e->unk10 = act->unk384[attacker][j];
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk510[attacker][j];
                    e->unk18 = act->unk720[attacker][j];
                    e->charge = act->unk32;
                    e->unk1C = act->unk828[attacker][j];
                    e->unk20 = act->unkA38[attacker][j];
                    e->unk24 = act->unk3C[attacker];
                    e++;
                    break;
                }
                if (sk < 0x2A || sk > 0x30) {
                    e->unit = attacker;
                    e->target = tgt;
                    count++;
                    e->unk3 = act->unk68;
                    e->kind = 0x2A;
                    e->unk6 = act->waza;
                    e->unk8 = act->unk10;
                    e->unkC = act->unk2C;
                    e->unk10 = act->unk30;
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk34;
                    e->unk18 = act->unk38;
                    e->charge = act->unk32;
                    e++;
                } else {
                    SK_WeaponTypeSet(attacker, weapons);
                    e->unit = attacker;
                    e->target = tgt;
                    e->kind = 0x4C;
                    e->unk6 = act->waza;
                    e->unk8 = 0;
                    count++;
                    e->unkC = act->unk2C;
                    e->unk10 = act->unk30;
                    e->unk12 = act->unk28;
                    e->unk14 = act->unk34;
                    e->unk18 = act->unk38;
                    e->charge = act->unk32;
                    e++;
                    end = D_0059AFA0[sk - 0x29];
                    animIdx = D_0059AFA0[sk - 0x2A];
                    tbl = &D_0059AFA8[animIdx];
                    for (; animIdx < end; animIdx++, e++, tbl++, count++) {
                        animKind = tbl->kind;
                        if (!(animKind == 0xFFFC || animKind == 0xFFFD || animKind == 0x4D || animKind == 0x52)) {
                            e->unit = attacker;
                            e->target = tgt;
                            for (;;) {
                                if (tbl->kind == 0xFFFC || tbl->kind == 0xFFFD || tbl->kind == 0x4D || tbl->kind == 0x52) {
                                    goto target;
                                }
                                if (animKind == 0x5B) {
                                    e->kind = animKind;
                                    break;
                                }
                                if (weapons[tbl->slot] != 0xFFFF) {
                                    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapons[tbl->slot]].unk20];
                                    skip = 0;
                                    if (animKind == 0xFFFE || animKind == 0xFFFF) {
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            if (animKind == 0xFFFF) {
                                                e->kind = 0x54;
                                            } else {
                                                e->kind = 0x57;
                                            }
                                            break;
                                        case 1: case 2:
                                            if (animKind == 0xFFFF) {
                                                e->kind = 0x54;
                                            } else {
                                                e->kind = 0x57;
                                            }
                                            break;
                                        case 3: case 4:
                                            if (animKind == 0xFFFF) {
                                                e->kind = 0x55;
                                            } else {
                                                e->kind = 0x58;
                                            }
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            if (animKind == 0xFFFF) {
                                                e->kind = 0x53;
                                            } else {
                                                e->kind = 0x56;
                                            }
                                            break;
                                        default:
                                            skip = 1;
                                            break;
                                        }
                                    } else if ((rec->unk14 & 0x1F) >= 9) {
                                        if (animKind == 0x5A) {
                                            if (weapons[0] == 0xFFFF) {
                                                animKind = 0x59;
                                            }
                                        }
                                        e->kind = animKind;
                                    } else {
                                        skip = 1;
                                    }
                                    if (skip == 0) {
                                        break;
                                    }
                                }
                                tbl++;
                                animIdx++;
                            }
                            if (animKind == 0x5B) {
                                e->unkC = act->unk2C;
                                e->unk10 = act->unk30;
                                e->unk12 = act->unk28;
                                e->unk14 = act->unk34;
                                e->unk18 = act->unk38;
                                e->charge = act->unk32;
                                D_005E0CD0[attacker] = 2;
                            } else {
                                e->unk8 = 0;
                                e->unk6 = weapons[tbl->slot];
                                wsave = weapons[tbl->slot];
                                if (tbl->slot == 4) {
                                    if (weapons[4] == weapons[5]) {
                                        e->unk8 = weapons[5];
                                        animIdx++;
                                        tbl++;
                                    }
                                } else if (tbl->slot == 0) {
                                    if (weapons[1] == 0xFFFF) {
                                        tbl += 2;
                                        animIdx += 2;
                                    }
                                    e->unk8 = sk;
                                } else if (tbl->slot == 5 || tbl->slot == 1) {
                                    e->unk6 |= 0x8000;
                                }
                            }
                            continue;
                        }
                    target:
                        e->unit = tgt;
                        e->target = tgt;
                        e->unk6 = wsave;
                        mode = 0;
                        if (tbl->kind == 0xFFFD) {
                            mode = 1;
                        } else if (tbl->kind == 0xFFFC) {
                            mode = 2;
                            if (weapons[0] == 0xFFFF && weapons[1] == 0xFFFF) {
                                mode = 1;
                            }
                        }
                        if (tbl->kind == 0xFFFC || tbl->kind == 0xFFFD) {
                            rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[wsave].unk20];
                            switch (rec->unk14 & 0x1F) {
                            case 0:
                                e->kind = (mode == 1) ? 0x15 : 0x50;
                                break;
                            case 1: case 2:
                                e->kind = (mode == 1) ? 0x15 : 0x50;
                                break;
                            case 3: case 4:
                                e->kind = (mode == 1) ? 0x16 : 0x51;
                                break;
                            case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                e->kind = (mode == 1) ? 0x14 : 0x4F;
                                break;
                            }
                        } else if (tbl->kind == 0x52 && (weapons[1] == 0xFFFF || weapons[0] == 0xFFFF)) {
                            e->kind = 0x4E;
                        } else {
                            e->kind = tbl->kind;
                        }
                        if (mode == 1 || tbl->kind == 0x4E || tbl->kind == 0x52) {
                            e->unkC = act->unk174[tgt][0];
                            e->unk10 = act->unk384[tgt][0];
                            e->unk12 = act->unkED[tgt][0];
                            e->unk14 = act->unk510[tgt][0];
                            e->unk18 = act->unk720[tgt][0];
                            e->charge = act->unk48C[tgt][0];
                            e->unk1C = act->unk828[tgt][0];
                            e->unk20 = act->unkA38[tgt][0];
                            e->unk24 = act->unk3C[tgt];
                            if (tbl->kind == 0xFFFC && weapons[0] == 0xFFFF && weapons[1] == weapons[0]) {
                                e++;
                                count++;
                                break;
                            }
                        } else if (mode == 2) {
                            e->unk12 = act->unkED[tgt][0];
                            e->charge = act->unk48C[tgt][0];
                        }
                    }
                }
                if (act->result[tgt][0] == 0xE || act->result[tgt][0] == 0x13) {
                    e->unk0 |= 1;
                }
                for (t = 0; t < 11; t++) {
                    if (act->target[t] == 0xFF) {
                        break;
                    }
                }
                n = t;
                kakuto = 0;
                for (t = 0; t < n; t++) {
                    hits = act->hitNum[t];
                    tgt = act->target[t];
                    for (j = 0; j < hits; j++) {
                        if (act->result[tgt][j] == 0x12 || act->result[tgt][j] == 0x13) {
                            e->unit = tgt;
                            e->target = tgt;
                            if (n == 1) {
                                e->kind = 0x2D;
                                if (func_00553460(tgt, 0) == 1) {
                                    kakuto = n;
                                }
                            } else if (t + 1 == n) {
                                e->kind = 0x44;
                            } else {
                                e->kind = 0x43;
                            }
                            e->unk0 |= 2;
                            if (act->result[attacker][j] == 0x13) {
                                e->unk0 |= 1;
                            }
                            e->unk6 = act->waza;
                            e->unk8 = 0;
                            e->unkC = act->unk174[tgt][j];
                            e->unk10 = act->unk384[tgt][j];
                            count++;
                            e->unk12 = act->unkED[tgt][j];
                            e->unk14 = act->unk510[tgt][j];
                            e->unk18 = act->unk720[tgt][j];
                            e->charge = act->unk48C[tgt][j];
                            e->unk1C = act->unk828[tgt][j];
                            e->unk20 = act->unkA38[tgt][j];
                            e->unk24 = act->unk3C[tgt];
                            e++;
                        }
                    }
                    skillType = GLB_DATA->unk12024[act->waza].unk1A;
                    if ((skillType == 0 || skillType == 2 || skillType == 4 || skillType == 7 || skillType == 6)
                        && sk != 9 && sk != 0x2A && sk != 0x2C && sk != 0x2D && sk != 0x2E && sk != 0x2F
                        && sk != 0x56 && sk != 0x57 && sk != 0x6D && sk != 0x61 && sk != 0x63) {
                        isCounter = 0;
                        cr = &counterResult[i][ci];
                        if (ci < *cntUser && cr->unit == tgt) {
                            if (cr->result[tgt][ci] != 0xFF) {
                                hits = cr->hitNum[ci];
                                for (j = 0; j < hits; j++) {
                                    e->unit = cr->counter[j];
                                    e->target = tgt;
                                    shot5 = skCounterShotWeapon[cr->counter[j]];
                                    e->unk8 = 0x1D;
                                    wno = shot5 & 0x7FFF;
                                    e->unk6 = shot5;
                                    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[wno].unk20];
                                    switch (rec->unk14 & 0x1F) {
                                    case 0:
                                        e->kind = 0x6C;
                                        break;
                                    case 1: case 2:
                                        e->kind = 0x6C;
                                        break;
                                    case 3: case 4:
                                        e->kind = 0x6D;
                                        break;
                                    case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                        e->kind = 0x6B;
                                        break;
                                    }
                                    e->unkC = cr->unk174[e->unit][j];
                                    e->unk10 = cr->unk384[e->unit][j];
                                    e->unk12 = cr->unkED[e->unit][j];
                                    count++;
                                    e->unk14 = cr->unk510[e->unit][j];
                                    e->unk18 = cr->unk720[e->unit][j];
                                    e->charge = cr->unk48C[e->unit][j];
                                    e++;
                                    e->unit = tgt;
                                    e->target = tgt;
                                    if (cr->result[tgt][j] != 0x12 && cr->result[tgt][j] != 0x13) {
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            e->kind = 0x15;
                                            break;
                                        case 1: case 2:
                                            e->kind = 0x15;
                                            break;
                                        case 3: case 4:
                                            e->kind = 0x16;
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            e->kind = 0x14;
                                            break;
                                        }
                                        if (cr->result[tgt][j] == 0xE) {
                                            e->unk0 |= 1;
                                        }
                                    } else {
                                        switch (rec->unk14 & 0x1F) {
                                        case 0:
                                            e->kind = 0x19;
                                            break;
                                        case 1: case 2:
                                            e->kind = 0x19;
                                            break;
                                        case 3: case 4:
                                            e->kind = 0x1A;
                                            break;
                                        case 5: case 6: case 7: case 8: case 15: case 16: case 17:
                                            e->kind = 0x18;
                                            break;
                                        }
                                        e->unk0 |= 2;
                                        if (cr->result[tgt][j] == 0x13) {
                                            e->unk0 |= 1;
                                        }
                                    }
                                    e->unk6 = wno;
                                    e->unkC = cr->unk174[tgt][j];
                                    count++;
                                    e->unk10 = cr->unk384[tgt][j];
                                    e->unk12 = cr->unkED[tgt][j];
                                    e->unk14 = cr->unk510[tgt][j];
                                    e->unk18 = cr->unk720[tgt][j];
                                    e->charge = cr->unk48C[tgt][j];
                                    e->unk1C = cr->unk828[tgt][j];
                                    e->unk20 = cr->unkA38[tgt][j];
                                    e->unk24 = cr->unk3C[tgt];
                                    e++;
                                }
                            } else {
                                e->unit = tgt;
                                e->target = attacker;
                                count++;
                                e->unk3 = cr->unk68;
                                e->kind = 5;
                                e->unk6 = cr->waza;
                                wno = e->unk6;
                                e->unkC = cr->unk2C;
                                e->unk10 = cr->unk30;
                                e->unk12 = cr->unk28;
                                e->unk14 = cr->unk34;
                                e->unk18 = cr->unk38;
                                e->charge = cr->unk32;
                                e++;
                                e->unit = attacker;
                                e->target = attacker;
                                if (cr->result[attacker][0] == 0x14) {
                                    e->kind = 0x1D;
                                } else if (cr->result[attacker][0] == 0xF || cr->result[attacker][0] == 0xC) {
                                    e->kind = 0x29;
                                } else if (cr->result[attacker][0] == 0x12 || cr->result[attacker][0] == 0x13) {
                                    e->kind = 0x45;
                                    isCounter = 1;
                                } else {
                                    e->kind = 0x13;
                                }
                                if (cr->result[attacker][0] == 0xE || cr->result[attacker][0] == 0x13) {
                                    e->unk0 |= 1;
                                }
                                e->unk6 = wno;
                                e->unkC = cr->unk174[attacker][0];
                                count++;
                                e->unk10 = cr->unk384[attacker][0];
                                e->unk12 = cr->unkED[attacker][0];
                                e->unk14 = cr->unk510[attacker][0];
                                e->unk18 = cr->unk720[attacker][0];
                                e->charge = cr->unk48C[attacker][0];
                                e->unk1C = cr->unk828[attacker][0];
                                e->unk20 = cr->unkA38[attacker][0];
                                e->unk24 = cr->unk3C[attacker];
                                e++;
                            }
                            ci++;
                        }
                        if (isCounter == 0 && kakuto == 0) {
                            e->unit = attacker;
                            e->target = attacker;
                            if (ci == 0 || !(cr->result[attacker][0] == 0x12 || cr->result[attacker][0] == 0x13) || attacker < 6) {
                                e->kind = 0x2B;
                            }
                            e++;
                            count++;
                        }
                    }
                }
                e->unit = attacker;
                count++;
                e->target = act->target[0];
                e->kind = 0x2C;
                e->unk6 = act->waza;
                e->unk8 = 0;
                e++;
                if (sk == 0xF || sk == 0x5B) {
                    D_005E0CD0[attacker] = 1;
                }
            } else {
                e->kind = 0x69;
                e->unit = attacker;
                e->target = tgt;
                count++;
                e->unk6 = act->waza;
                count++;
                e->unk8 = act->unk10;
                e->unkC = act->unk2C;
                e->unk10 = act->unk30;
                e->unk12 = act->unk28;
                e->unk14 = act->unk34;
                e->unk18 = act->unk38;
                e->charge = act->unk32;
                e++;
                e->target = tgt;
                e->unit = attacker;
                e->unk3 = act->unk68;
                e->kind = 0x6A;
                e->unkC = act->unk174[attacker][0];
                e->unk10 = act->unk30;
                e->unk12 = act->unk28;
                e->unk14 = act->unk34;
                e->unk18 = act->unk38;
                e->charge = act->unk32;
                e++;
            }
            break;
        case 4:
            e->target = tgt;
            e->kind = 0xC;
            e->unit = attacker;
            count++;
            e->unk6 = act->waza;
            e->unk8 = 0;
            e->unkC = act->unk2C;
            e->unk10 = act->unk30;
            e->unk12 = act->unk28;
            e->unk14 = act->unk34;
            e->unk18 = act->unk38;
            e->charge = act->unk32;
            e++;
            for (t = 0; t < 11; t++) {
                if (act->target[t] == 0xFF) {
                    break;
                }
            }
            n = t;
            for (t = 0; t < n; t++) {
                hits = act->hitNum[t];
                tgt = act->target[t];
                for (j = 0; j < hits; j++) {
                    e->unit = tgt;
                    e->target = tgt;
                    switch (GLB_DATA->unkBC94[GLB_DATA->unk22FC[act->waza].unk20].unk1) {
                    case 0:
                    case 3:
                        if (n == 1) {
                            if (act->waza >= 0x35A && act->waza <= 0x35C) {
                                e->kind = 0x4B;
                            } else {
                                e->kind = 0x25;
                            }
                        } else if (t + 1 == n) {
                            e->kind = 0x3E;
                        } else {
                            e->kind = 0x3D;
                        }
                        break;
                    case 1:
                        if (n == 1) {
                            e->kind = 0x26;
                        } else if (t + 1 == n) {
                            e->kind = 0x40;
                        } else {
                            e->kind = 0x3F;
                        }
                        break;
                    case 4:
                        if (act->waza == 0x373) {
                            e->kind = 0x5D;
                        } else if (act->waza == 0x374) {
                            if (t + 1 == n) {
                                e->kind = 0x64;
                            } else {
                                e->kind = 0x63;
                            }
                        }
                        break;
                    }
                    e->unk6 = act->waza;
                    e->unk8 = 0;
                    e->unkC = act->unk174[tgt][j];
                    e->unk10 = act->unk384[tgt][j];
                    count++;
                    e->unk12 = act->unkED[tgt][j];
                    e->unk14 = act->unk510[tgt][j];
                    e->unk18 = act->unk720[tgt][j];
                    e->charge = act->unk48C[tgt][j];
                    e->unk1C = act->unk828[tgt][j];
                    e->unk20 = act->unkA38[tgt][j];
                    e->unk24 = act->unk3C[tgt];
                    e++;
                }
            }
            break;
        case 5:
            e->kind = 9;
            e->unit = attacker;
            e->target = attacker;
            e->unkC = act->unk174[attacker][0];
            e->unk10 = act->unk384[attacker][0];
            count++;
            e->unk12 = act->unkED[attacker][0];
            e->unk14 = act->unk510[attacker][0];
            e->unk18 = act->unk720[attacker][0];
            e->charge = act->unk48C[attacker][0];
            e->unk24 = act->unk3C[attacker];
            D_005E0CD0[attacker] = 1;
            e++;
            break;
        case 6:
            e->kind = 0xA;
            e->unit = attacker;
            e->target = attacker;
            e->unkC = act->unk174[attacker][0];
            count++;
            e->unk10 = act->unk384[attacker][0];
            e->unk12 = act->unkED[attacker][0];
            e->unk14 = act->unk510[attacker][0];
            e->unk18 = act->unk720[attacker][0];
            e->charge = act->unk48C[attacker][0];
            e->unk24 = act->unk3C[attacker];
            e++;
            break;
        case 7:
            e->kind = 0xF;
            e->unit = attacker;
            e->target = attacker;
            e->unkC = act->unk174[attacker][0];
            e->unk10 = act->unk384[attacker][0];
            e->unk12 = act->unkED[attacker][0];
            e->unk14 = act->unk510[attacker][0];
            count++;
            e->unk18 = act->unk720[attacker][0];
            count++;
            e->charge = act->unk48C[attacker][0];
            e->unk24 = act->unk3C[attacker];
            e++;
            e->kind = 0x10;
            e->unit = attacker;
            e->target = attacker;
            e->unkC = act->unk174[tgt][0];
            e->unk10 = act->unk384[tgt][0];
            e->unk12 = act->unkED[tgt][0];
            e->unk14 = act->unk510[tgt][0];
            e->unk18 = act->unk720[tgt][0];
            e->charge = act->unk48C[tgt][0];
            e->unk24 = act->unk3C[tgt];
            e++;
            break;
        case 8:
            for (t = 0; t < 11; t++) {
                if (act->target[t] == 0xFF) {
                    break;
                }
            }
            n = t;
            for (t = 0; t < n; t++) {
                attacker = act->target[t];
                e->unit = attacker;
                e->target = attacker;
                if (act->result[attacker][0] == 8) {
                    if (t + 1 == n) {
                        e->kind = 0x48;
                    } else if (t == 0) {
                        e->kind = 0xD;
                    } else {
                        e->kind = 0x47;
                    }
                } else {
                    e->kind = 0xE;
                }
                count++;
                e->unkC = act->unk174[attacker][0];
                e->unk10 = act->unk384[attacker][0];
                e->unk12 = act->unkED[attacker][0];
                e->unk14 = act->unk510[attacker][0];
                e->unk18 = act->unk720[attacker][0];
                e->charge = act->unk48C[attacker][0];
                e->unk24 = act->unk3C[attacker];
                e++;
            }
            break;
        case 0:
            e->unit = attacker;
            e->target = attacker;
            e->unk3 = act->unk68;
            e->kind = 0;
            e->unkC = act->unk174[attacker][0];
            count++;
            e->unk10 = act->unk384[attacker][0];
            e->unk12 = act->unkED[attacker][0];
            e->unk14 = act->unk510[attacker][0];
            e->unk18 = act->unk720[attacker][0];
            e->charge = act->unk48C[attacker][0];
            e->unk24 = act->unk3C[attacker];
            e++;
            break;
        }
        if (act->result[attacker][1] == 0x20) {
            e->kind = 0x6E;
            e->unit = attacker;
            e->target = attacker;
            e->unkC = act->unk174[attacker][1];
            count++;
            e->unk10 = act->unk384[attacker][1];
            e->unk12 = act->unkED[attacker][1];
            e->unk14 = act->unk510[attacker][1];
            e->unk18 = act->unk720[attacker][1];
            e->charge = act->unk48C[attacker][1];
            e->unk1C |= 1;
            e->unk24 = act->unk3C[attacker] | 1;
            e++;
        }
        *countp = count;
    }
    animSlot = D_005E1084;
    for (slot = 0; slot < 37; slot++, animSlot++) {
        animSlot->fileNo = 0xFFFF;
    }
    return i;
}

/* from ovl/sento/work/n032/SES_GetModelID.c */
/* Returns the B3D model handle of battle model slot `slot`. */
s32 SES_GetModelID(u8 slot)
{
    return D_005DF058[slot].modelID;
}

/* from ovl/sento/work/n032/SES_GetModelUser.c */
/* Returns the battle model slot that uses model handle `modelID`, or 0xFF if none does. */
u8 SES_GetModelUser(s32 modelID)
{
    s32 i;

    for (i = 0; i < 11; i++) {
        if (D_005DF058[i].modelID == modelID) {
            return i;
        }
    }
    return 0xFF;
}

/* from ovl/sento/work/n032/SES_GetModelPosition.c */
/* Copies the world position of battle model slot `slot` into `out`. */
void SES_GetModelPosition(u8 slot, B3dV3d *out)
{
    B3dModel *model;
    B3dV3d *pos;

    model = B3D_GetModel(D_005DF058[slot].modelID);
    pos = &model->matrix->pos;
    out->x = pos->x;
    out->y = pos->y;
    out->z = pos->z;
}

/* from ovl/sento/work/n032/SES_GetModelTagPosition.c */
/* Copies the world position of node `nodeID` of battle model slot `slot` into `out`. */
void SES_GetModelTagPosition(u8 slot, s32 nodeID, B3dV3d *out)
{
    B3dAlignedMatrix ltm;

    B3D_ModelGetLTM(SES_GetModelID(slot), nodeID, &ltm);
    out->x = ltm.m.pos.x;
    out->y = ltm.m.pos.y;
    out->z = ltm.m.pos.z;
}

/* from ovl/sento/work/n032/SES_GetModelStandPosition.c */
/* Copies the stand (home) position of battle model slot `slot` into `out`. */
void SES_GetModelStandPosition(u8 slot, B3dV3d *out)
{
    out->x = D_005950C0[slot].x;
    out->y = D_005950C0[slot].y;
    out->z = D_005950C0[slot].z;
}

/* from ovl/sento/work/n032/SES_SetModelStatusPosition.c */
/* Places every battle model (and its shadow model) for status display: modes 6-10 put the chosen slot
 * at the status position and move the others out of view, any other mode puts all at their stand positions. */
void SES_SetModelStatusPosition(u8 mode)
{
    s32 i;
    B3dModel *model;
    B3dModel *shadow;
    B3dV3d *modelPos;
    B3dV3d *shadowPos;
    B3dV3d target;

    if ((u32)(mode - 6) < 5) {
        for (i = 0; i < 11; i++) {
            if (D_005DF058[i].modelID != 0xFFFFFFFF) {
                model = B3D_GetModel(D_005DF058[i].modelID);
                shadow = B3D_GetModel(D_005DEFB8[i]);
                modelPos = &model->matrix->pos;
                shadowPos = &shadow->matrix->pos;
                if (i != mode) {
                    modelPos->y -= 500.0f;
                    shadowPos->y -= 500.0f;
                } else {
                    modelPos->x = shadowPos->x = D_005950C0[8].x;
                    modelPos->y = shadowPos->y = D_005950C0[8].y;
                    modelPos->z = shadowPos->z = D_005950C0[8].z;
                }
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
            }
        }
    } else {
        for (i = 0; i < 11; i++) {
            if (D_005DF058[i].modelID != 0xFFFFFFFF) {
                model = B3D_GetModel(D_005DF058[i].modelID);
                shadow = B3D_GetModel(D_005DEFB8[i]);
                modelPos = &model->matrix->pos;
                shadowPos = &shadow->matrix->pos;
                modelPos->x = shadowPos->x = D_005950C0[i].x;
                modelPos->y = shadowPos->y = D_005950C0[i].y;
                modelPos->z = shadowPos->z = D_005950C0[i].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
                target.x = D_005950C0[i].x;
                target.y = D_005950C0[i].y;
                target.z = 0.0f;
                B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &target, &D_00595098);
            }
        }
    }
}

/* from ovl/sento/work/n032/SES_SetModelCallback.c */
/* Registers `callback` in the first free callback slot of battle model `slot`; returns its index or 0xFF. */
u8 SES_SetModelCallback(u8 slot, SesModelCallback callback)
{
    u8 i;

    for (i = 0; i < 20; i++) {
        if (D_005DE418[slot][i] == 0) {
            D_005DE418[slot][i] = callback;
            return i;
        }
    }
    return 0xFF;
}

/* from ovl/sento/work/n032/SES_ClearModelCallback.c */
/* Removes callback `index` from battle model `slot`. */
void SES_ClearModelCallback(u8 slot, u8 index)
{
    D_005DE418[slot][index] = 0;
}

/* from ovl/sento/work/n033/SES_SetFunnelCallback.c */
/* Registers a funnel callback in the first free of the 20 slots; returns the slot or 0xFF when all are used. */
u8 SES_SetFunnelCallback(SesModelCallback callback)
{
    u8 i;

    for (i = 0; i < 20; i++) {
        if (D_005DE788[i] == NULL) {
            D_005DE788[i] = callback;
            return i;
        }
    }
    return 0xFF;
}

/* from ovl/sento/work/n033/SES_ClearFunnelCallback.c */
/* Frees a funnel callback slot. */
void SES_ClearFunnelCallback(u8 slot)
{
    D_005DE788[slot] = NULL;
}

/* from ovl/sento/work/n033/SES_GetLastTurnActionPlayer.c */
/* Returns the player character (0-5) who acted last this turn, or -1 (an action with one player target counts for that target). */
s8 SES_GetLastTurnActionPlayer(void)
{
    SentoActResult *act;
    s32 i;
    s32 n;
    u8 *target;

    act = actionResult;
    for (i = 0; i < 8; i++, act++) {
        if (act->chara[0] == 0xFF) {
            break;
        }
    }
    act--;
    if (act->chara[0] < 3) {
        return act->chara[0];
    }
    for (n = 0; n < 12; n++) {
        target = &act->chara[1];
        if (target[n] == 0xFF) {
            break;
        }
    }
    if (n == 1) {
        if (act->chara[1] < 6) {
            return act->chara[1];
        }
        return -1;
    }
    return -1;
}

/* from ovl/sento/work/n033/SES_KakutoFileLoadCheck.c */
/* Returns 1 if the melee-weapon file of this item has to be loaded (not a built-in melee item, and its equip kind is not 0x1B-0x1E). */
s32 SES_KakutoFileLoadCheck(u16 itemNo)
{
    switch (itemNo) {
    case 0x261 ... 0x26A:
    case 0x2AF ... 0x2B0:
    case 0x2B7 ... 0x2B9:
    case 0x343 ... 0x353:
        return 0;
    }
    return (u32)(GLB_EQUIP[GLB_DATA->unk22FC[itemNo & 0x7FFF].unk20].unkF - 0x1B) >= 4;
}

/* from ovl/sento/work/n033/SES_GetEnemyDeadInfo.c */
/* Fills out[0..4] with 1 for each enemy (slots 6-10) whose alive flag is clear, else 0. */
void SES_GetEnemyDeadInfo(u8 *out)
{
    s32 i;

    for (i = 6; i < 11; i++) {
        if (D_005E1C78[i] & 1) {
            *out = 0;
        } else {
            *out = 1;
        }
        out++;
    }
}

/* from ovl/sento/work/n033/SES_SetTurnRecoverHP.c */
/* Stores the HP a character recovered this turn. */
void SES_SetTurnRecoverHP(s32 id, s32 hp)
{
    D_005E0CF8[id] = hp;
}

/* from ovl/sento/work/q0021/func_00534C18.c */
/* Battle-scene main task: sets the scene up, steps it, and on exit frees every model, texture and animation of it. */
/* Matching notes: the declaration order, the three zero initialisers and the separate loop counters are needed
 * (they fix gcse's hash-table order, and with it the stack slots of the hoisted values, and the register order). */
void func_00534C18(Task *task)
{
    SesMainWork *work = (SesMainWork *)task->state;
    s32 i;
    s32 j;
    SesModelState *state;
    SesUnitEffect *effect;
    SesModelEntry *entryIt;
    SesModelEntry *entry;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *enemy;
    u8 flag = 0;
    s32 animNo;
    s32 n;
    s32 model = 0;
    s32 tex = 0;
    u8 id;
    SesAnimSlot *anim;

    switch (work->unk1) {
    case 0:
        SEF_Init();
        func_005354C8();
        work->unk1 = 1;
        break;
    case 1:
        if (work->step == 1) {
            func_0053EF68(work);
            work->unk3 = 0;
            work->unk1 = 2;
        }
        break;
    case 2:
        if (work->step != 0) {
            func_0053EF68(work);
            work->step = 2;
            if (work->unkA == 4) {
                work->unk3 = 1;
            }
        } else {
            work->unk1 = 1;
            work->step = 0;
        }
        break;
    case 3:
        entryIt = D_005DF058;
        effect = D_005DE7D8;
        state = D_005DF028;
        for (i = 0; i < 11; i++, entryIt++, effect++, state++) {
            entry = entryIt;
            if (entry->modelFile[0] != -1 && entry->modelID != 0xFFFFFFFF) {
                if (i < 6) {
                    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0];
                    for (j = 0; j < 6; j++) {
                        if (ms->unk22[j].type == 0) {
                            if (SES_KakutoFileLoadCheck(ms->unk22[j].part) == 1) {
                                SEF_WeaponEraseCustomMS(i, ms->unk22[j].type);
                                B3D_DelModel(entry->modelHandle[6 + j]);
                            }
                            break;
                        }
                    }
                    tex = i * 22 + 16;
                    if (i < 3) {
                        model = i * 6 + 4;
                    } else {
                        model = (i - 3) * 6 + 45;
                    }
                    for (j = 0; j < 3; j++) {
                        if (D_00593AD0[ms->unk52[0]][j] != 0) {
                            if (state->active == 1) {
                                B3D_RemoveChildModel(model);
                            } else if (state->active == 0) {
                                B3D_RemoveChildModel(model + state->partCount);
                            }
                            B3D_DelModel(model);
                            B3D_DelModel(model + state->partCount);
                            model++;
                            B3D_DelTextureDictionary(tex);
                            B3D_DelTextureDictionary(tex + state->partCount);
                            tex++;
                        }
                    }
                    if (entry->modelFile[2] != -1 && entry->modelFile[3] != -1 && entry->modelFile[1] != -1) {
                        B3D_RemoveGeometry(entry->modelID, -1);
                        B3D_DelModel(entry->modelID);
                    } else {
                        B3D_DelModel(entry->modelID);
                    }
                    for (j = 0; j < 16; j++) {
                        if (entry->txdFile[j] != -1) {
                            B3D_DelTextureDictionary(entry->txdHandle[j]);
                        }
                    }
                    if (i < 3) {
                        LDMS_ClearPartsInfo(i + 1);
                    }
                } else {
                    enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                    model = (i - 6) * 6 + 63;
                    for (j = 0; j < 3; j++) {
                        if (enemy->unk3A[0] < 0x10C) {
                            flag = D_00593AD0[enemy->unk3A[0]][j];
                        } else {
                            flag = D_00593B48[enemy->unk3A[0] - 0x10C][j];
                        }
                        if (flag != 0) {
                            if (state->active == 1) {
                                B3D_RemoveChildModel(model);
                            } else if (state->active == 0) {
                                B3D_RemoveChildModel(model + state->partCount);
                            }
                            B3D_DelModel(model);
                            if (enemy->unk3A[0] < 0x10C) {
                                B3D_DelModel(model + state->partCount);
                            }
                            model++;
                        }
                    }
                    if (func_0053D8D8(i) != 2) {
                        for (j = 0; j < 6; j++) {
                            if (enemy->unk22[j].type == 0) {
                                if (SES_KakutoFileLoadCheck(enemy->unk22[j].part) == 1) {
                                    SEF_WeaponEraseCustomMS(i, enemy->unk22[j].type);
                                    B3D_DelModel(entry->modelHandle[6 + j]);
                                    B3D_DelTextureDictionary(entry->txdHandle[6 + j]);
                                    entry->txdFile[6 + j] = -1;
                                }
                                break;
                            }
                        }
                        B3D_RemoveGeometry(entry->modelID, -1);
                        B3D_DelModel(entry->modelID);
                    } else {
                        B3D_DelModel(entry->modelID);
                    }
                }
                B3D_DelModel(D_005DEFB8[i]);
                B3D_DelTextureDictionary(D_005DEFE8[i]);
            }
            for (j = 0; j < 3; j++) {
                if (effect->effect[j] != 0xFF) {
                    SEF_FuncDelete(effect->effect[j]);
                    effect->effect[j] = 0xFF;
                }
            }
        }
        for (j = 0; j < 2; j++) {
            if (D_005DEFB0[j].unk2 == 1) {
                entry = &D_005DF058[D_005DEFB0[j].unk3];
                for (n = 0; n < 16; n++) {
                    if (entry->txdFile[n] != -1) {
                        B3D_DelTextureDictionary(entry->txdHandle[n]);
                    }
                }
                id = D_005DEFB0[j].unk3;
                enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2];
                tex = id * 22 + 16;
                state = &D_005DF028[id];
                for (n = 0; n < 3; n++) {
                    if (enemy->unk3A[0] < 0x10C) {
                        flag = D_00593AD0[enemy->unk3A[0]][n];
                    } else {
                        flag = D_00593B48[enemy->unk3A[0] - 0x10C][n];
                    }
                    if (flag != 0) {
                        B3D_DelTextureDictionary(tex);
                        if (enemy->unk3A[0] < 0x10C) {
                            B3D_DelTextureDictionary(tex + state->partCount);
                        }
                        tex++;
                    }
                }
            }
        }
        B3D_DelTexture(D_005DF018[0]);
        B3D_DelTexture(D_005DF018[1]);
        B3D_DelTexture(D_005DF020[0]);
        B3D_DelTexture(D_005DF020[1]);
        LDBA_RemoveBtlAnm();
        LDBE_OpenBtlEff();
        anim = D_005E0F38;
        for (j = 0, animNo = 0; j < 48; anim++, animNo++, j++) {
            if (anim->fileNo != 0xFFFF) {
                B3D_DelAnimation(animNo + 25);
            }
        }
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E57)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E57)));
        if (D_005DF04C != -1) {
            B3D_UnLink2DDrawPrim(D_005DF04C);
        }
        SYS_DelTask(task);
        D_005DD8F8 = 1;
        break;
    }
    if (D_005DD8F8 == 0) {
        if (work->unk4 == 1) {
            func_005363D8();
        }
        SEF_Main();
        func_00535D00();
        func_005360B0();
        func_00536200();
        func_005368A0();
        func_005369A8();
    }
}

/* from ovl/sento/work/q0022/func_005354C8.c */
/* Sets up the battle models of all 11 slots (stand position, shadow, weapons, attached parts), clears the
 * sound slots and creates the full-screen light-filter quad when a battle light filter is set.
 * The two empty do { } while (0) statements stand for macros that compile to nothing in this build (they
 * follow the two matrix blocks); their loop notes end the first CSE pass's path there, which the original
 * code shows: the stand-position y/z addresses and the constant 12 are loop-hoisted and rematerialised,
 * and the spill slots of the loop counters are numbered as in the original only with both of them. */
void func_005354C8(void)
{
    s32 i;
    s32 j;
    s32 partModel;
    SesModelState *state;
    SesModelEntry *entry;
    SesUnitEffect *eff;
    B3dModel *model;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *enemy;
    u8 flag;
    u8 node;
    B3dV3d pos;
    B3dV3d scale;
    f32 size;
    s32 blendMode;
    SwefLFilter *filter;
    u8 *color;
    f32 left, top, right, bottom;
    WinQuadPrim *prim;

    entry = D_005DF058;
    state = D_005DF028;
    for (i = 0; i < 11; i++) {
        eff = &D_005DE7D8[i];
        if (entry->modelID != 0xFFFFFFFF) {
            eff->unkC = 0xFFFF;
            eff->unk0 = 0;
            eff->unk2 = i;
            eff->flags = 0;
            eff->effect[0] = 0xFF;
            eff->effect[1] = 0xFF;
            eff->effect[2] = 0xFF;
            eff->unkA = 0xFF;
            /* the unit's model: put it on its stand position, players face the other way */
            model = B3D_GetModel(entry->modelID);
            model->unk8 = 0;
            model->unkE = 3;
            B3D_TranslateObject(model->matrix, &D_005950C0[i], 1);
            if (i < 6) {
                B3D_RotateObject(model->matrix, &D_005950A8, &D_00595098, 0.5f, 0);
            }
            do { } while (0);
            func_0053C930(i, 0, 1, 0xFF);
            eff->unk28 = D_005950C0[i].x;
            eff->unk2C = D_005950C0[i].y;
            eff->unk30 = D_005950C0[i].z;
            model->unk54 = (s32)func_00536A88;
            for (j = 0; j < 20; j++) {
                D_005DE418[i][j] = NULL;
            }
            SEF_SetWeaponLocasDispCB(i);
            /* the shadow model: under the unit, enemies scale it by their size */
            model = B3D_GetModel(D_005DEFB8[i]);
            SES_GetModelPosition(i, &pos);
            B3D_TranslateObject(model->matrix, &pos, 1);
            if (i >= 6) {
                size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2].unk20 / 10.0f;
                scale.x = scale.y = scale.z = size;
                B3D_ScaleObject((B3dMatrix *)model->matrix, &scale, 0);
            }
            do { } while (0);
            model->unk8 = 0;
            model->unkE |= 1;
            SES_SetModelCallback(i, (SesModelCallback)func_00535C78);
            if (i < 6) {
                /* player MS: show its first weapon and joint the custom part models */
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0];
                for (j = 0; j < 6; j++) {
                    if (ms->unk22[j].type == 0) {
                        SEF_WeaponDispCustomMS(i, ms->unk22[j].part - 0x19C, 1, ms->unk22[j].type, 1);
                        break;
                    }
                }
                if (i < 3) {
                    partModel = i * 6 + 4;
                } else {
                    partModel = (i - 3) * 6 + 0x2D;
                }
                state->partCount = 0;
                for (j = 0; j < 3; j++) {
                    if (D_00593AD0[ms->unk52[0]][j] != 0) {
                        node = D_00593AC8[j];
                        B3D_JointModel(entry->modelID, partModel, node, node);
                        model = B3D_GetModel(partModel++);
                        model->unk8 = 0;
                        model->unkE |= 1;
                        state->partCount++;
                    }
                }
            } else {
                /* enemy: the same from the enemy record, its part models are already jointed */
                enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                if (func_0053D8D8(i) != 2) {
                    for (j = 0; j < 6; j++) {
                        if (enemy->unk22[j].type == 0) {
                            SEF_WeaponDispCustomMS(i, enemy->unk22[j].part - 0x19C, 1, enemy->unk22[j].type, 1);
                            break;
                        }
                    }
                }
                state->partCount = 0;
                partModel = (i - 6) * 6 + 0x3F;
                for (j = 0; j < 3; j++) {
                    if (enemy->unk3A[0] < 0x10C) {
                        flag = D_00593AD0[enemy->unk3A[0]][j];
                    } else {
                        flag = D_00593B48[enemy->unk3A[0]][j];
                    }
                    if (flag != 0) {
                        model = B3D_GetModel(partModel++);
                        model->unk8 = 0;
                        model->unkE |= 1;
                        state->partCount++;
                    }
                }
            }
            state->unk1 = 0;
            state->active = 1;
        } else {
            /* empty slot: no effect owner, hide its shadow */
            eff->unk2 = 0xFF;
            B3D_GetModel(D_005DEFB8[i])->unkE = 0;
        }
        entry++;
        state++;
        D_005E0CE0[i] = 0;
        D_005E0CD0[i] = 0;
    }
    D_005E0EB8[0].id = -1;
    D_005E0EB8[3].id = -1;
    D_005E0EB8[2].id = -1;
    D_005E0EB8[1].id = -1;
    D_005E0EB8[3].owner = -1;
    D_005E0EB8[2].owner = -1;
    D_005E0EB8[1].owner = -1;
    D_005E0EB8[0].owner = -1;
    D_005DF04C = -1;
    filter = SWEF_GetLFilterForBattle(&blendMode);
    if (filter != NULL) {
        /* full-screen quad in the filter's four corner colours */
        prim = (WinQuadPrim *)B3D_Get2DDrawPrim(0x5E4);
        prim->unk98 = -1;
        prim->unk8 = 0x4D05;
        prim->unkC = 3;
        prim->unkD = blendMode;
        prim->unkE = 0x40;
        prim->unkF = 3;
        color = (u8 *)filter;
        for (j = 0; j < 4; j++) {
            prim->u[j] = 0;
            prim->v[j] = 0;
            prim->color[j].r = color[j * 4 + 0];
            prim->color[j].g = color[j * 4 + 1];
            prim->color[j].b = color[j * 4 + 2];
            prim->color[j].a = color[j * 4 + 3];
            prim->z[j] = 0.0f;
        }
        left = top = 0.0f;
        right = 512.0f;
        bottom = 448.0f;
        prim->x[3] = left;
        prim->x[0] = left;
        prim->x[2] = right;
        prim->y[1] = top;
        prim->x[1] = right;
        prim->y[3] = bottom;
        prim->y[0] = top;
        prim->y[2] = bottom;
        B3D_Link2DDrawPrim(0x5E4);
        D_005DF04C = 0x5E4;
    }
}

/* from ovl/sento/work/n034/func_00535BD0.c */
/* Moves every visible shadow model under its battle model's root node (x/z of the node's world position). */
void func_00535BD0(void)
{
    s32 i;
    B3dModel *shadow;
    B3dAlignedMatrix ltm;
    B3dAlignedMatrix spare; /* unused; the original frame reserves a second matrix */

    for (i = 0; i < 11; i++) {
        shadow = B3D_GetModel(D_005DEFB8[i]);
        if (shadow->unkE & 1) {
            B3D_ModelGetLTM(SES_GetModelID(i), 3, &ltm);
            shadow->matrix->pos.x = ltm.m.pos.x;
            shadow->matrix->pos.z = ltm.m.pos.z;
            B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
        }
    }
}

/* from ovl/sento/work/n034/func_00535C78.c */
/* Moves the shadow model of the battle slot that uses model `modelID` under that model's node 3 (x/z only). */
void func_00535C78(s32 modelID)
{
    B3dModel *shadow;
    B3dAlignedMatrix ltm;

    shadow = B3D_GetModel(D_005DEFB8[SES_GetModelUser(modelID)]);
    if (shadow->unkE & 1) {
        B3D_ModelGetLTM(modelID, 3, &ltm);
        shadow->matrix->pos.x = ltm.m.pos.x;
        shadow->matrix->pos.z = ltm.m.pos.z;
        B3D_MatrixUpdate((B3dMatrix *)shadow->matrix);
    }
}

/* from ovl/sento/work/n035/func_00535D00.c */
/* Advances the per-unit model animation timers (and their shadow models) of the battle effect slots. */
void func_00535D00(void)
{
    SesModelEntry *entry = D_005DF058;
    SesUnitEffect *effect = D_005DE7D8;
    SesModelTime *model;
    SesModelTime *shadow;
    s32 i;

    for (i = 0; i < 11; i++, entry++, effect++) {
        if (effect->unk2 == 0xFF || !(effect->unk0 & 1)) {
            continue;
        }
        model = (SesModelTime *)B3D_GetModel(entry->modelID);
        shadow = (SesModelTime *)B3D_GetModel(i + 0x22);
        if (effect->unk1C > 0.0f) {
            effect->unk1C -= sesPlaySpeed;
            continue;
        }
        effect->unk14 += sesPlaySpeed;
        if (effect->unk14 < effect->unk18) {
            model->time = effect->unk10 * effect->unk14;
            if (effect->unk0 & 0x40) {
                shadow->time = model->time;
            }
        } else if (i < 6 || func_0053D8D8(i) != 2) {
            if ((D_00595750[effect->unkC][entry->unk108].unk0 & 1) || effect->unk24 == 0xFF) {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
                goto copy_shadow;
            }
            if (effect->unk24 == 0 || --effect->unk24 == 0) {
                if (effect->unkC == 6) {
                    func_0053C930(i, 7, 1, 0xFF);
                } else {
                    model->time = model->length;
                    if (effect->unk0 & 0x40) {
                        shadow->time = model->time;
                    }
                }
            } else {
                model->time = 0.0f;
                if (effect->unk0 & 0x40) {
                    shadow->time = 0.0f;
                }
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
            }
        } else {
            if ((D_00595BB0[effect->unkC][entry->unk108].unk0 & 1) || effect->unk24 == 0xFF) {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                goto copy_shadow;
            }
            if (effect->unk24 == 0 || --effect->unk24 == 0) {
                model->time = model->length;
                if (effect->unk0 & 0x40) {
                    shadow->time = model->time;
                }
            } else {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
            copy_shadow:
                if (effect->unk0 & 0x40) {
                    shadow->time = model->time;
                }
            }
        }
    }

    effect = &D_005DEC28;
    if (effect->unk0 & 1) {
        model = (SesModelTime *)B3D_GetModel(0x16);
        if (((B3dModel *)model)->unkE & 1) {
            if (effect->unk1C > 0.0f) {
                effect->unk1C -= sesPlaySpeed;
                return;
            }
            effect->unk14 += sesPlaySpeed;
            if (effect->unk14 < effect->unk18) {
                model->time = effect->unk10 * effect->unk14;
            } else if (effect->unk24 != 0xFF) {
                if (effect->unk24 == 0 || --effect->unk24 == 0) {
                    model->time = model->length;
                } else {
                    model->time = 0.0f;
                    effect->unk14 = 0.0f;
                    if (effect->unk0 & 2) {
                        effect->unk1C = effect->unk20;
                    }
                }
            } else {
                model->time = 0.0f;
                effect->unk14 = 0.0f;
                if (effect->unk0 & 2) {
                    effect->unk1C = effect->unk20;
                }
            }
        }
    }
}

/* from ovl/sento/work/n035/func_005360B0.c */
/* Spins the unit models whose effect slot has a pending rotation, until its timer runs out. */
void func_005360B0(void)
{
    B3dV3d up = { 0.0f, 1.0f, 0.0f };
    B3dV3d down = { 0.0f, -1.0f, 0.0f };
    SesUnitEffect *effect = D_005DE7D8;
    SesModelEntry *entry = D_005DF058;
    B3dModel *model;
    f32 turn;

    do {
        if (effect->unk2 != 0xFF && (effect->unk0 & 4)) {
            model = B3D_GetModel(entry->modelID);
            turn = effect->unk4C;
            if (turn > 0.0f) {
                B3D_RotateObject(model->matrix, &D_005950A8, &up, turn, 0);
            } else {
                B3D_RotateObject(model->matrix, &D_005950A8, &down, 0.0f - turn, 0);
            }
            effect->unk50 -= sesPlaySpeed;
            if (effect->unk50 <= 0.0f) {
                effect->unk0 &= ~4;
            }
        }
        entry++;
        effect++;
    } while ((s32)entry < (s32)&D_005DF058[11]);
}

/* from ovl/sento/work/n035/func_00536200.c */
/* Steps the alpha fade-out / fade-in of the unit models; when a fade ends, hides the model or shows the replacement one. */
void func_00536200(void)
{
    SesUnitEffect *effect = D_005DE7D8;
    B3dModel *model;
    s32 handle;
    f32 alpha;
    s32 i;

    for (i = 0; i < 11; effect++, i++) {
        if (effect->unk2 == 0xFF || !(effect->unk0 & 0x18)) {
            continue;
        }
        effect->unk7--;
        handle = D_005DF058[i].modelID;
        if (effect->unk0 & 8) {
            alpha = 256.0f / effect->unk8 * effect->unk7;
        } else if (effect->unk0 & 0x10) {
            alpha = 256.0f / effect->unk8 * (effect->unk8 - effect->unk7);
        }
        B3D_ModelSetMaterialAlpha(alpha, handle, -1);
        if (effect->unk7 != 0) {
            continue;
        }
        B3D_ModelSetNodeAlpha(handle, -1, 1);
        model = B3D_GetModel(handle);
        if (effect->unk0 & 8) {
            model->unkE &= ~1;
        } else {
            B3D_ModelSetMaterialAlpha(0xFF, SES_GetModelID(i), -1);
            model = B3D_GetModel(D_005DEFB8[i]);
            model->unkE |= 1;
            func_0053EB28(i, 1);
        }
        effect->unk0 &= ~0x18;
    }
}

/* from ovl/sento/work/n035/func_005363D8.c */
/* Animates the battle cursors (colour pulse, sliding parts) and prints the label/number next to the enemy cursors. */
void func_005363D8(void)
{
    SesCursor *cursor = D_005DD9F0;
    B3d2DDrawPrim *prim;
    s32 fontSet = 0;
    u8 color;
    u8 i;

    for (i = 0; i < 11; i++, cursor++) {
        if (cursor->unk1 == 0xFF) {
            continue;
        }
        if (cursor->unk4 == 0x10) {
            cursor->colorStep[0] = -cursor->colorStep[0];
            cursor->colorStep[1] = -cursor->colorStep[1];
            cursor->colorStep[2] = -cursor->colorStep[2];
            cursor->colorStep[3] = -cursor->colorStep[3];
        } else if (cursor->unk4 >= 0x20) {
            cursor->unk3C[1][3] = cursor->unk3C[0][3];
            cursor->unk3C[1][6] = cursor->unk3C[0][6];
            cursor->colorStep[0] = -cursor->colorStep[0];
            cursor->colorStep[1] = -cursor->colorStep[1];
            cursor->colorStep[2] = -cursor->colorStep[2];
            cursor->colorStep[3] = -cursor->colorStep[3];
            cursor->unk4 = 0;
        }
        cursor->color[0] += cursor->colorStep[0];
        cursor->color[1] += cursor->colorStep[1];
        cursor->color[2] += cursor->colorStep[2];
        cursor->color[3] += cursor->colorStep[3];
        if (cursor->unk4 != 0x10) {
            cursor->unk3C[1][3] += cursor->unk3C[2][3];
            cursor->unk3C[1][6] += cursor->unk3C[2][6];
        }
        prim = B3D_Get2DDrawPrim(cursor->prim);
        prim->color.r = cursor->color[0];
        prim->color.g = cursor->color[1];
        prim->color.b = cursor->color[2];
        prim->color.a = cursor->color[3];
        prim = B3D_Get2DDrawPrim(cursor->prim + 1);
        prim->x += cursor->unk3C[1][3];
        prim = B3D_Get2DDrawPrim(cursor->prim + 2);
        prim->x += cursor->unk3C[1][6];
        if (cursor->unk1 >= 6) {
            prim = B3D_Get2DDrawPrim(cursor->prim + 3);
            if (!fontSet) {
                FSF_SetDispArea(0, 0, 0x200, 0x1C0, 0);
                FSF_SetFont(1);
                FSF_SetPriority(0xFF);
                fontSet = 1;
            }
            if (cursor->unk2 < 0) {
                /* "×" */
                FSF_PrintPos(cursor->pos[3].x + 8.0f - (prim->unk2E >> 1),
                             cursor->pos[3].y + 2.0f - (prim->unk30 >> 1) + 1.0f, "\x81\x7E");
            } else {
                color = cursor->unk3;
                if (cursor->unk3 >= 11) {
                    color = 10;
                }
                FSF_SetFontColor(sntwin_numberR[color], sntwin_numberG[color], sntwin_numberB[color], 0xFF);
                FSF_PrintPos(cursor->pos[3].x + 8.0f - (prim->unk2E >> 1),
                             cursor->pos[3].y + 2.0f - (prim->unk30 >> 1) + 1.0f, D_0059B040[cursor->unk2]);
                FSF_PrintPos(cursor->pos[3].x + 40.0f - (prim->unk2E >> 1),
                             cursor->pos[3].y + 2.0f - (prim->unk30 >> 1) + 1.0f, "%2d", cursor->unk3);
            }
        }
        cursor->unk4++;
    }
}

/* from ovl/sento/work/n035/func_00536820.c */
/* Takes the first free slot of the 10-entry table and stores an id and a value (as float) in it. */
void func_00536820(u16 id, u16 value)
{
    SesSlot *slot = D_005DD900;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (!(slot->unk0 & 1)) {
            slot->unk0 |= 1;
            slot->unk2 = id;
            slot->unk4 = value;
            break;
        }
    }
}

/* from ovl/sento/work/n036/func_005368A0.c */
/* Counts down the delayed sound slots and starts each sound when its delay runs out. */
void func_005368A0(void)
{
    SesSlot *slot = D_005DD900;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (slot->unk0 & 1) {
            slot->unk4 -= sesPlaySpeed;
            if (slot->unk4 <= 0.0f) {
                SNDDRV_StartSound(slot->unk2);
                slot->unk0 &= ~1;
            }
        }
    }
}

/* from ovl/sento/work/n036/func_00536938.c */
/* Queues a timed blur effect (start type, stop type, duration, delay) in the first free blur slot. */
void func_00536938(u32 startType, u32 stopType, u16 time, u16 delay)
{
    SesBlurSlot *slot = D_005DD950;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (!(slot->flags & 1)) {
            slot->flags |= 1;
            slot->startType = startType;
            slot->stopType = stopType;
            slot->time = time;
            slot->delay = delay;
            break;
        }
    }
}

/* from ovl/sento/work/n036/func_005369A8.c */
/* Runs the queued blur slots: waits out the delay, starts the blur, then stops it when its time is up. */
void func_005369A8(void)
{
    SesBlurSlot *slot = D_005DD950;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (slot->flags & 1) {
            if (slot->delay == 0) {
                if (!(slot->flags & 2)) {
                    SWEF_BlurStart(slot->startType);
                    slot->flags |= 2;
                }
                if (slot->time == 0) {
                    SWEF_BlurStop(slot->stopType);
                    slot->flags = 0;
                } else {
                    slot->time = (f32)slot->time - sesPlaySpeed;
                }
            } else {
                slot->delay = (f32)slot->delay - sesPlaySpeed;
            }
        }
    }
}

/* from ovl/sento/work/n036/func_00536A88.c */
/* Calls every registered callback of the battle model slot whose model ID is `modelID`. */
void func_00536A88(s32 modelID)
{
    s32 slot;
    s32 i;

    for (slot = 0; slot < 11; slot++) {
        if (D_005DF058[slot].modelID == modelID) {
            for (i = 0; i < 20; i++) {
                if (D_005DE418[slot][i] != 0) {
                    ((void (*)(s32, u8))D_005DE418[slot][i])(modelID, i);
                }
            }
        }
    }
}

/* from ovl/sento/work/n036/func_00536B58.c */
/* Calls every registered funnel callback with `arg` and the callback's index. */
void func_00536B58(s32 arg)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_005DE788[i] != NULL) {
            ((void (*)(s32, u8))D_005DE788[i])(arg, i);
        }
    }
}

/* from ovl/sento/work/q0023/func_00536BC0.c */
/* The order of the local declarations is load-bearing: GCSE numbers its temporaries (i - 6, i < 3, k + 1,
 * entry + 8, ...) by a hash of the expression that includes the variable's register number, and that order
 * decides their stack slots. Keep it when editing. */
/* Battle-start data load task: requests the model/texture files of every battle unit, waits for them, builds the models, the shadow/cursor models and the enemy animations. */
void func_00536BC0(Task *task)
{
    s32 k;
    s32 j;
    s32 n;
    s32 count;
    s32 loaded;
    SesLoadWork *work;
    u8 type;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *enemy;
    u16 *list;
    s8 *status;
    s8 *ids;
    u8 used;
    u8 i;
    s32 mode;
    u8 slotNo;
    s32 animNo;
    SesModelState *state;
    s32 col;
    s32 flag;
    s32 handle;
    s32 tmp;                /* general scratch value: file offset, clone source model, model slot, FIFO handle */
    s32 txdNo;
    SesModelEntry *entry;
    s32 modelNo;
    s32 fileId;
    u8 done;
    s8 readId;
    s16 file;
    B3dChunkHeader *data;
    B3dChunkHeader *texData;
    u8 kind;
    SesModelEntry *cur;
    GlbRecF6A8 *info;
    s8 newId;

    work = (SesLoadWork *)task->state;
    switch (work->unk1) {
    case 0:
        status = D_005DEEE8;
        for (n = 0; n < 200; n++) {
            *status++ = 0;
        }
        loaded = 0;
        if (work->fileNo != 2) {
            ids = D_005DEE20;
            for (n = 0; n < 200; n++) {
                *ids++ = -1;
            }
            type = 2;
            if (work->fileNo == 0) {
                type = 4;
            }
            count = 0;
            list = D_005DEC90;
            if (work->unk6 == 0) {
                *list++ = 0x3D6;
                *list++ = 0x3E56;
                *list++ = 0x3E55;
                count = 3;
            }
            slotNo = 0;
            for (i = 0; i < 11; i++) {
                entry = &D_005DF058[i];
                for (k = 0; k < 16; k++) {
                    entry->modelHandle[k] = entry->txdHandle[k] = entry->modelFile[k] = entry->txdFile[k] = -1;
                }
                entry->unk4 = 1;
                if (i < 3) {
                    if (GLB_DATA->unkB89[i] == 0xFF) {
                        continue;
                    }
                    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0];
                    entry->modelFile[0] = D_00593548[ms->unk52[0]].fileId;
                    entry->txdFile[0] = D_00593548[ms->unk52[0]].txdFileId + ms->unk66[0];
                    entry->modelFile[1] = D_00593548[ms->unk52[5]].fileId;
                    entry->txdFile[1] = D_00593548[ms->unk52[5]].txdFileId + ms->unk66[5];
                    entry->modelFile[2] = D_00593548[ms->unk52[4]].fileId;
                    entry->txdFile[2] = D_00593548[ms->unk52[4]].txdFileId + ms->unk66[4];
                    entry->modelFile[3] = D_00593548[ms->unk52[3]].fileId;
                    entry->txdFile[3] = D_00593548[ms->unk52[3]].txdFileId + ms->unk66[3];
                    if (ms->unk52[2] != 0xFFFF) {
                        entry->modelFile[4] = D_00593548[ms->unk52[2]].fileId;
                        entry->txdFile[4] = D_00593548[ms->unk52[2]].txdFileId + ms->unk66[2];
                    }
                    if (ms->unk52[1] != 0xFFFF) {
                        entry->modelFile[5] = D_00593548[ms->unk52[1]].fileId;
                        entry->txdFile[5] = D_00593548[ms->unk52[1]].txdFileId + ms->unk66[1];
                    }
                                        for (k = 0; k < 6; k++) {
                        tmp = 0;
                        col = 0;
                        switch (ms->unk22[k].type) {
                        case 1:
                        case 5:
                            continue;
                        case 0:
                            if (SES_KakutoFileLoadCheck(ms->unk22[k].part) == 0) {
                                continue;
                            }
                            break;
                        case 2:
                            col = ms->unk66[8];
                            break;
                        case 3:
                            if ((u32)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[k].part].unk20].unkF - 0x1F) < 4) {
                                continue;
                            }
                            col = ms->unk66[9];
                            break;
                        case 4:
                            if ((u32)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[k].part].unk20].unkF - 0x1F) < 4) {
                                continue;
                            }
                            tmp = (ms->unk22[k].part < 0x1B3) ? 0 : 0x1A1;
                            col = ms->unk66[10];
                            break;
                        default:
                            continue;
                        }
                        entry->modelFile[6 + k] = (s16)D_00593D40[ms->unk22[k].part - 0x19C + tmp].unk0;
                        entry->txdFile[6 + k] = (s16)D_00593D40[ms->unk22[k].part - 0x19C + tmp].unk2 + col;
                        if (ms->unk22[k].type == 0) {
                            count += 2;
                            *list++ = entry->txdFile[6 + k];
                            *list++ = entry->modelFile[6 + k];
                        }
                    }
                    for (k = 0; k < 4; k++) {
                        if (ms->unk5E[k] == 0xFFFF || D_00593C48[ms->unk5E[k] - 0x15F].fileId == -1) {
                            continue;
                        }
                        info = &SES_WEAPON_INFO[GLB_DATA->unk22FC[ms->unk5E[k]].unk20];
                        kind = info->unk0;
                        if (kind != 8 && kind != 10) {
                            col = ms->unk66[6];
                        } else {
                            col = ms->unk66[7];
                        }
                        entry->modelFile[12 + k] = D_00593C48[ms->unk5E[k] - 0x15F].fileId;
                        entry->txdFile[12 + k] = D_00593C48[ms->unk5E[k] - 0x15F].txdFileId + col;
                    }
                } else if (i >= 6) {
                    if (GLB_DATA->unk12F60[i - 6].unk0 == 0xFFFF) {
                        continue;
                    }
                    enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                    if (func_0053D8D8(i) == 0) {
                        entry->modelFile[0] = D_00593548[enemy->unk3A[0]].fileId;
                        entry->txdFile[0] = D_00593548[enemy->unk3A[0]].txdFileId + enemy->unk4E[0];
                        entry->modelFile[1] = D_00593548[enemy->unk3A[5]].fileId;
                        entry->txdFile[1] = D_00593548[enemy->unk3A[5]].txdFileId + enemy->unk4E[5];
                        entry->modelFile[2] = D_00593548[enemy->unk3A[4]].fileId;
                        entry->txdFile[2] = D_00593548[enemy->unk3A[4]].txdFileId + enemy->unk4E[4];
                        entry->modelFile[3] = D_00593548[enemy->unk3A[3]].fileId;
                        entry->txdFile[3] = D_00593548[enemy->unk3A[3]].txdFileId + enemy->unk4E[3];
                        if (enemy->unk3A[2] != 0xFFFF) {
                            entry->modelFile[4] = D_00593548[enemy->unk3A[2]].fileId;
                            entry->txdFile[4] = D_00593548[enemy->unk3A[2]].txdFileId + enemy->unk4E[2];
                        }
                        if (enemy->unk3A[1] != 0xFFFF) {
                            entry->modelFile[5] = D_00593548[enemy->unk3A[1]].fileId;
                            entry->txdFile[5] = D_00593548[enemy->unk3A[1]].txdFileId + enemy->unk4E[1];
                        }
                                                for (k = 0; k < 6; k++) {
                            tmp = 0;
                            col = 0;
                            switch (enemy->unk22[k].type) {
                            case 1:
                            case 5:
                                continue;
                            case 0:
                                if (SES_KakutoFileLoadCheck(enemy->unk22[k].part) == 0) {
                                    continue;
                                }
                                break;
                            case 2:
                                col = enemy->unk4E[8];
                                break;
                            case 3:
                                if ((u32)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[enemy->unk22[k].part].unk20].unkF - 0x1F) < 4) {
                                    continue;
                                }
                                col = enemy->unk4E[9];
                                break;
                            case 4:
                                if ((u32)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[enemy->unk22[k].part].unk20].unkF - 0x1F) < 4) {
                                    continue;
                                }
                                tmp = (enemy->unk22[k].part < 0x1B3) ? 0 : 0x1A1;
                                col = enemy->unk4E[10];
                                break;
                            default:
                                continue;
                            }
                            entry->modelFile[6 + k] = (s16)D_00593D40[enemy->unk22[k].part - 0x19C + tmp].unk0;
                            entry->txdFile[6 + k] = (s16)D_00593D40[enemy->unk22[k].part - 0x19C + tmp].unk2 + col;
                        }
                        for (k = 0; k < 4; k++) {
                            if (enemy->unk46[k] == 0xFFFF || D_00593C48[enemy->unk46[k] - 0x15F].fileId == -1) {
                                continue;
                            }
                            info = &SES_WEAPON_INFO[GLB_DATA->unk22FC[enemy->unk46[k]].unk20];
                            kind = info->unk0;
                            if (kind != 8 && kind != 10) {
                                col = enemy->unk4E[6];
                            } else {
                                col = enemy->unk4E[7];
                            }
                            entry->modelFile[12 + k] = D_00593C48[enemy->unk46[k] - 0x15F].fileId;
                            entry->txdFile[12 + k] = D_00593C48[enemy->unk46[k] - 0x15F].txdFileId + col;
                        }
                    } else {
                        entry->modelFile[0] = D_00593548[enemy->unk3A[0]].fileId;
                        entry->txdFile[0] = D_00593548[enemy->unk3A[0]].txdFileId;
                        if (func_0053D8D8(i) == 1) {
                            for (k = 0; k < 6; k++) {
                                if (enemy->unk22[k].type == 0) {
                                    if (SES_KakutoFileLoadCheck(enemy->unk22[k].part) == 1) {
                                        entry->modelFile[6 + k] = (s16)D_00593D40[enemy->unk22[k].part - 0x19C].unk0;
                                        entry->txdFile[6 + k] = (s16)D_00593D40[enemy->unk22[k].part - 0x19C].unk2;
                                    }
                                    break;
                                }
                            }
                        }
                    }
                    fileId = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2;
                    if (D_005DEFB0[0].unk0 == (u16)fileId || D_005DEFB0[1].unk0 == (u16)fileId) {
                        continue;
                    }
                    D_005DEFB0[slotNo].unk0 = fileId;
                    D_005DEFB0[slotNo].unk3 = i;
                    slotNo++;
                    for (k = 0; k < 16; k++) {
                        if (entry->modelFile[k] != -1) {
                            count += 2;
                            *list++ = entry->txdFile[k];
                            *list++ = entry->modelFile[k];
                        }
                    }
                }
            }
            list = D_005DEC90;
            ids = D_005DEE20;
            status = D_005DEEE8;
            for (n = 0; n < count; n++) {
                newId = _DISC_RegistReadFile(*list, type, 0xFFFFFFFF);
                if (newId >= 0) {
                    *ids = newId;
                    loaded++;
                    *status = 2;
                }
                ids++;
                list++;
                status++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 2;
            } else if (loaded == 0) {
                if (entry->modelFile[0] != -1) {
                    work->unk1 = 2;
                } else if (++work->unk6 == 11) {
                    work->unk1 = 5;
                } else {
                    work->unk1 = 0;
                }
            } else {
                work->unk1 = 1;
            }
        } else {
            status = D_005DEEE8;
            count = 0;
            list = D_005DEC90;
            for (n = 0; n < 200 && *list != 0xFFFF; n++) {
                if (DISC_RegistTenkai(*list, 0, 0xFFFFFFFF) == 1) {
                    *status = 2;
                    loaded++;
                }
                count++;
                list++;
                status++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 4;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 1:
        type = 2;
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        list = D_005DEC90;
        ids = D_005DEE20;
        if (work->fileNo == 0) {
            type = 4;
        }
        for (n = 0; n < count; n++) {
            if (*status == 0) {
                newId = _DISC_RegistReadFile(*list, type, 0xFFFFFFFF);
                if (newId >= 0) {
                    *ids = newId;
                    loaded++;
                    *status = 2;
                }
            }
            status++;
            list++;
            ids++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 2:
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        ids = D_005DEE20;
        for (n = 0; n < count; n++) {
            if (*status == 2) {
                if (DISC_ReadEndChk(*ids) == 1) {
                    *status = 1;
                    loaded++;
                }
            } else if (*status == 1) {
                loaded++;
            }
            status++;
            ids++;
        }
        if (loaded != work->unk4) {
            break;
        }
        if (loaded == count) {
            if (work->fileNo == 0) {
                for (i = 0; i < 11; i++) {
                    state = &D_005DF028[i];
                    entry = &D_005DF058[i];
                    if (entry->modelFile[0] != -1) {
                        mode = 0;
                        if (i < 6) {
                            if (i < 3) {
                                entry->modelID = i + 1;
                            } else {
                                entry->modelID = i + 0x17;
                            }
                            ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0];
                            for (k = 0; k < 16; k++) {
                                if (k >= 6 && k < 12) {
                                    if (entry->modelFile[k] == -1) {
                                        continue;
                                    }
                                    if (ms->unk22[k - 6].type == 0) {
                                        texData = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k])));
                                        if (i < 3) {
                                            entry->txdHandle[k] = i * 0x16 + k;
                                        } else {
                                            entry->txdHandle[k] = (i - 3) * 0x16 + 0x43 + k;
                                        }
                                        tmp = i + 0x22;
                                        entry->txdHandle[k] = B3D_SetTextureDictionary(texData, entry->txdHandle[k]);
                                        entry->modelHandle[k] = B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k]))), entry->txdHandle[k], tmp);
                                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k])));
                                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k])));
                                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k])));
                                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k])));
                                    } else if (i < 3) {
                                        entry->txdHandle[k] = i * 0x16 + k;
                                    } else {
                                        entry->txdHandle[k] = (i - 3) * 0x16 + 0x43 + k;
                                    }
                                } else if (i < 3) {
                                    entry->txdHandle[k] = i * 0x16 + k;
                                } else {
                                    entry->txdHandle[k] = (i - 3) * 0x16 + 0x43 + k;
                                }
                            }
                        } else {
                            entry->modelID = i + 0x17;
                            for (k = 0; k < 16; k++) {
                                if (entry->modelFile[k] == -1) {
                                    continue;
                                }
                                if (k < 6 || k >= 12) {
                                    entry->modelHandle[k] = 0x16;
                                } else {
                                    s32 part = k - 6;

                                    enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                                    if (enemy->unk22[part].type == 0) {
                                        entry->modelHandle[k] = i + 0x22;
                                    } else {
                                        entry->modelHandle[k] = 0x16;
                                    }
                                }
                                entry->txdHandle[k] = (i - 6) * 0x16 + 0x85 + k;
                            }
                            if (D_005DEFB0[0].unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2) {
                                slotNo = 0;
                            } else {
                                slotNo = 1;
                            }
                            if (D_005DEFB0[slotNo].unk2 == 0) {
                                switch (func_0053D8D8(i)) {
                                case 0:
                                    mode = 1;
                                    entry->modelID = B3D_CloneModel(boneModelHandle, entry->modelID);
                                    break;
                                case 1:
                                    mode = 2;
                                    entry->modelID = B3D_CloneModel(boneModelHandle, entry->modelID);
                                    break;
                                case 2:
                                    mode = 0;
                                    entry->modelHandle[0] = entry->modelID;
                                    break;
                                }
                                for (k = 0; k < 16; k++) {
                                    if (entry->modelFile[k] == -1) {
                                        continue;
                                    }
                                    entry->txdHandle[k] = B3D_SetTextureDictionary(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k]))), entry->txdHandle[k]);
                                    if (k == 0) {
                                        handle = FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[0]));
                                        entry->modelHandle[0] = B3D_SetModel(func_00553510(FIFO_GetAddress(handle), 0), entry->txdHandle[0], entry->modelHandle[0]);
                                    } else {
                                        handle = FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k]));
                                        entry->modelHandle[k] = B3D_SetModel(FIFO_GetAddress(handle), entry->txdHandle[k], entry->modelHandle[k]);
                                    }
                                    if (mode == 1) {
                                        func_0053A940(i, k);
                                    } else if (k < 6) {
                                        if (mode == 2) {
                                            func_0053B2C8(i);
                                        }
                                    } else {
                                        func_0053A940(i, k);
                                    }
                                    if (k != 0) {
                                        continue;
                                    }
                                    enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                                    state->partCount = 0;
                                    for (j = 0; j < 3; j++) {
                                        if (enemy->unk3A[0] < 0x10C) {
                                            used = D_00593AD0[enemy->unk3A[0]][j];
                                        } else {
                                            used = D_00593B48[enemy->unk3A[0] - 0x10C][j];
                                        }
                                        if (used != 0) {
                                            state->partCount++;
                                        }
                                    }
                                    txdNo = i * 0x16 + 0x10;
                                    modelNo = (i - 6) * 6 + 0x3F;
                                    for (j = 0; j < 3; j++) {
                                        if (enemy->unk3A[0] < 0x10C) {
                                            used = D_00593AD0[enemy->unk3A[0]][j];
                                        } else {
                                            used = D_00593B48[enemy->unk3A[0] - 0x10C][j];
                                        }
                                        if (used == 0) {
                                            continue;
                                        }
                                        data = func_00553510(FIFO_GetAddress(handle), used);
                                        B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(handle), used + 1), txdNo);
                                        B3D_SetModel(data, txdNo, modelNo);
                                        if (enemy->unk3A[0] < 0x10C) {
                                            data = func_00553510(FIFO_GetAddress(handle), used + state->partCount * 2);
                                            B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(handle), used + state->partCount * 2 + 1), txdNo + state->partCount);
                                            B3D_SetModel(data, txdNo + state->partCount, modelNo + state->partCount);
                                        }
                                        txdNo++;
                                        modelNo++;
                                    }
                                }
                                D_005DEFB0[slotNo].unk2 = 1;
                            } else {
                                entry->modelID = B3D_CloneModel(D_005DEFB0[slotNo].unk3 + 0x17, entry->modelID);
                                for (k = 0; k < 16; k++) {
                                    if (entry->modelHandle[k] == i + 0x22) {
                                        entry->txdHandle[k] = B3D_SetTextureDictionary(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k]))), entry->txdHandle[k]);
                                        entry->modelHandle[k] = B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k]))), entry->txdHandle[k], entry->modelHandle[k]);
                                        break;
                                    }
                                }
                                enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                                state->partCount = D_005DF028[D_005DEFB0[slotNo].unk3].partCount;
                                tmp = (D_005DEFB0[slotNo].unk3 - 6) * 6 + 0x3F;
                                modelNo = (i - 6) * 6 + 0x3F;
                                for (k = 0; k < 3; k++) {
                                    if (enemy->unk3A[0] < 0x10C) {
                                        used = D_00593AD0[enemy->unk3A[0]][k];
                                    } else {
                                        used = D_00593B48[enemy->unk3A[0] - 0x10C][k];
                                    }
                                    if (used == 0) {
                                        continue;
                                    }
                                    B3D_CloneModel(tmp, modelNo);
                                    if (enemy->unk3A[0] < 0x10C) {
                                        B3D_CloneModel(tmp + state->partCount, modelNo + state->partCount);
                                    }
                                    tmp++;
                                    modelNo++;
                                }
                            }
                        }
                    } else {
                        entry->modelID = -1;
                    }
                }
                for (i = 6; i < 11; i++) {
                    state = &D_005DF028[i];
                    entry = &D_005DF058[i];
                    modelNo = (i - 6) * 6 + 0x3F;
                    if (entry->modelFile[0] != -1) {
                        enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                        for (k = 0; k < 3; k++) {
                            if (enemy->unk3A[0] < 0x10C) {
                                used = D_00593AD0[enemy->unk3A[0]][k];
                            } else {
                                used = D_00593B48[enemy->unk3A[0] - 0x10C][k];
                            }
                            if (used != 0) {
                                B3D_JointModel(entry->modelID, modelNo, D_00593AC8[k], D_00593AC8[k]);
                                modelNo++;
                            }
                        }
                    }
                    state->active = 1;
                    state->unk1 = 0;
                }
                for (k = 0; k < 2; k++) {
                    if (D_005DEFB0[k].unk2 != 1) {
                        continue;
                    }
                    entry = &D_005DF058[D_005DEFB0[k].unk3];
                    for (j = 0; j < 16; j++) {
                        if (entry->modelFile[j] != -1) {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[j])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[j])));
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[j])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[j])));
                        }
                    }
                }
                work->unk1 = 5;
            } else {
                work->done = 1;
                work->unk1 = 7;
            }
        } else {
            work->unk1 = 1;
        }
        break;
    case 3:
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        list = D_005DEC90;
        for (n = 0; n < count; n++) {
            if (*status == 0 && DISC_RegistTenkai(*list, 0, 0xFFFFFFFF) == 1) {
                *status = 2;
                loaded++;
            }
            status++;
            list++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 4:
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        ids = D_005DEE20;
        for (n = 0; n < count; n++) {
            if (*status == 2) {
                if (DISC_ReadEndChk(*ids) == 1) {
                    *status = 1;
                    loaded++;
                }
            } else if (*status == 1) {
                loaded++;
            }
            status++;
            ids++;
        }
        if (loaded != work->unk4) {
            break;
        }
        if (loaded == count) {
            for (i = 0, cur = D_005DF058; i < 11; i++, cur++) {
                entry = cur;
                if (entry->modelFile[0] != -1) {
                    entry->modelID = i + 1;
                    if (i <= 5) {
                        mode = 1;
                    } else {
                        mode = 0;
                    }
                    for (k = 0; k < 16; k++) {
                        if (entry->txdFile[k] == -1) {
                            continue;
                        }
                        entry->txdHandle[k] = FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k]));
                        entry->txdHandle[k] = B3D_SetTextureDictionary(FIFO_GetAddress(entry->txdHandle[k]), i * 0x16 + k);
                        entry->modelHandle[k] = FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k]));
                        entry->modelHandle[k] = B3D_SetModel(FIFO_GetAddress(entry->modelHandle[k]), entry->txdHandle[k], entry->modelID + 1);
                        if (mode == 1) {
                            func_0053A940(i, k);
                        }
                    }
                } else {
                    entry->modelID = -1;
                }
            }
            for (i = 0, cur = D_005DF058; i < 11; i++, cur++) {
                entry = cur;
                if (entry->modelFile[0] == -1) {
                    continue;
                }
                for (k = 0; k < 16; k++) {
                    if (entry->txdFile[k] == -1) {
                        continue;
                    }
                    flag = 1;
                    if (k >= 6 && k < 12) {
                        s32 part = k - 6;

                        if (i < 6) {
                            ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0];
                            if (ms->unk22[part].type == 0) {
                                flag = 0;
                            }
                        } else {
                            enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i - 6].unk0].unk2];
                            if (enemy->unk22[part].type == 0) {
                                flag = 0;
                            }
                        }
                    }
                    if (flag != 1) {
                        continue;
                    }
                    if (i < 6) {
                        mode = 1;
                    } else if (entry->modelFile[1] != -1 && entry->modelFile[2] != -1 && entry->modelFile[3] != -1) {
                        mode = 1;
                    } else {
                        mode = 0;
                    }
                    if (mode == 0 || (mode == 1 && k >= 6)) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k])));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[k])));
                    }
                    FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k])));
                    FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[k])));
                }
            }
            work->unk1 = 5;
        } else {
            work->unk1 = 3;
        }
        break;
    case 5:
        tmp = FIFO_GetHandle(DISC_GetFifoId(0x3D6));
        for (i = 0; i < 11; i++) {
            entry = &D_005DF058[i];
            if (entry->modelFile[0] == -1) {
                continue;
            }
            D_005DEFE8[i] = B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(tmp), 1), i + 0xFE);
            D_005DEFB8[i] = B3D_SetModel(func_00553510(FIFO_GetAddress(tmp), 0), D_005DEFE8[i], i + 0x5D);
        }
        D_005DF018[0] = B3D_SetImageTexture((s32 *)func_00553510(FIFO_GetAddress(tmp), 2), 0, 0, -1, 0xA5);
        D_005DF018[1] = B3D_SetImageTexture((s32 *)func_00553510(FIFO_GetAddress(tmp), 3), 0, 0, -1, 0xA6);
        D_005DF020[0] = B3D_SetImageTexture((s32 *)func_00553510(FIFO_GetAddress(tmp), 4), 0, 0, -1, 0xA7);
        D_005DF020[1] = B3D_SetImageTexture((s32 *)func_00553510(FIFO_GetAddress(tmp), 5), 0, 0, -1, 0xA8);
        FIFO_UnLockMemory(tmp);
        FIFO_OpenMemory(tmp);
        tmp = FIFO_GetHandle(DISC_GetFifoId(0x3E56));
        B3D_SetAnimation(FIFO_GetAddress(tmp), 0x21);
        D_005E0EE0[0x3E56].fileNo = 0x3E56;
        FIFO_UnLockMemory(tmp);
        FIFO_OpenMemory(tmp);
        tmp = FIFO_GetHandle(DISC_GetFifoId(0x3E55));
        B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(0x3E55))), 0x22);
        D_005E0EE0[0x3E55].fileNo = 0x3E55;
        FIFO_UnLockMemory(tmp);
        FIFO_OpenMemory(tmp);
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 4; j++) {
                work->readId[k][j] = -2;
                work->animFile[k][j] = 0xFFFF;
            }
        }
        for (k = 0; k < 5; k++) {
            if (GLB_DATA->unk12F60[k].unk0 == 0xFFFF) {
                continue;
            }
            enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[k].unk0].unk2];
            if (func_0053D8D8(k + 6) != 2) {
                continue;
            }
            animNo = D_005960F0[enemy->unk3A[0] - 0x10C];
            for (j = 0; j < 4; j++) {
                file = D_00596178[animNo][j];
                if (file == -1) {
                    continue;
                }
                if (work->animFile[0][j] != file && work->animFile[1][j] != file) {
                    if (work->animFile[0][j] == 0xFFFF) {
                        work->animFile[0][j] = file;
                        work->readId[0][j] = _DISC_RegistReadFile(file, 4, 0xFFFFFFFF);
                        D_005E0FF8.unk0 = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[k].unk0].unk2;
                    } else {
                        work->animFile[1][j] = file;
                        work->readId[1][j] = _DISC_RegistReadFile(file, 4, 0xFFFFFFFF);
                        D_005E0FF8.unk2 = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[k].unk0].unk2;
                    }
                } else if (GLB_DATA->unk12FB0[GLB_DATA->unk12F60[k].unk0].unk2 != D_005E0FF8.unk0) {
                    work->animFile[1][j] = file;
                    work->readId[1][j] = -2;
                    D_005E0FF8.unk2 = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[k].unk0].unk2;
                }
            }
            if (D_005E0FF8.unk0 != 0xFFFF && D_005E0FF8.unk2 != 0xFFFF) {
                break;
            }
        }
        work->unk1 = 6;
        break;
    case 6:
        done = 0;
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 4; j++) {
                readId = work->readId[k][j];
                if (readId == -1) {
                    work->readId[k][j] = _DISC_RegistReadFile(work->animFile[k][j], 4, 0xFFFFFFFF);
                } else if (readId == -2 || work->animFile[k][j] == 0xFFFF) {
                    done++;
                } else if (DISC_ReadEndChk(readId) == 1) {
                    done++;
                    work->readId[k][j] = -2;
                }
            }
        }
        if (done != 8) {
            break;
        }
        for (k = 0; k < 2; k++) {
            for (j = 0; j < 4; j++) {
                if (work->animFile[k][j] != 0xFFFF) {
                    B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(work->animFile[k][j]))), 0x19 + k * 4 + j);
                    D_005E0EE0[0x16 + k * 4 + j].fileNo = 0x19 + k * 4 + j;
                    FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(work->animFile[k][j])));
                    FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->animFile[k][j])));
                } else {
                    D_005E0EE0[0x16 + k * 4 + j].fileNo = 0xFFFF;
                }
            }
        }
        work->done = 1;
        work->unk1 = 7;
        break;
    case 7:
        break;
    }
}

/* from ovl/sento/work/n038/func_005392D8.c */
/* Unit (kotai) model load task: requests the unit's part/weapon/sub model files, waits for them and builds the cloned model. */
void func_005392D8(Task *task)
{
    SesLoadWork *work;
    SesModelEntry *entry;
    SesModelState *state;
    GlbRec1DA8 *ms;
    u16 *list;
    s8 *status;
    s8 *ids;
    s32 i;
    s32 j;
    s32 count;
    s32 loaded;
    s32 ofs;
    s32 col;
    s32 txdNo;
    s32 modelNo;
    s8 readId;
    u8 partNo;
    u8 type;
    s32 handle;
    B3dChunkHeader *body;
    GlbPartEntry *sub;
    u16 *weapon;
    B3dChunkHeader *data;

    work = (SesLoadWork *)task->state;
    switch (work->unk1) {
    case 0:
        status = D_005DEEE8;
        for (i = 0; i < 200; i++) {
            *status++ = 0;
        }
        loaded = 0;
        if (work->fileNo != 2) {
            ids = D_005DEE20;
            for (i = 0; i < 200; i++) {
                *ids++ = -1;
            }
            type = 2;
            if (work->fileNo == 0) {
                type = 4;
            }
            entry = &D_005DF058[D_005E0CC8];
            list = D_005DEC90;
            for (j = 0; j < 16; j++) {
                entry->txdFile[j] = -1;
                entry->modelFile[j] = -1;
            }
            entry->unk4 = 1;
            count = 8;
            ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[D_005E0CC9]].unk0];
            *list++ = entry->modelFile[0] = D_00593548[ms->unk52[0]].fileId;
            *list++ = entry->txdFile[0] = D_00593548[ms->unk52[0]].txdFileId + ms->unk66[0];
            *list++ = entry->modelFile[1] = D_00593548[ms->unk52[5]].fileId;
            *list++ = entry->txdFile[1] = D_00593548[ms->unk52[5]].txdFileId + ms->unk66[5];
            *list++ = entry->modelFile[2] = D_00593548[ms->unk52[4]].fileId;
            *list++ = entry->txdFile[2] = D_00593548[ms->unk52[4]].txdFileId + ms->unk66[4];
            *list++ = entry->modelFile[3] = D_00593548[ms->unk52[3]].fileId;
            *list++ = entry->txdFile[3] = D_00593548[ms->unk52[3]].txdFileId + ms->unk66[3];
            if (ms->unk52[2] != 0xFFFF) {
                count = 10;
                *list++ = entry->modelFile[4] = D_00593548[ms->unk52[2]].fileId;
                *list++ = entry->txdFile[4] = D_00593548[ms->unk52[2]].txdFileId + ms->unk66[2];
            }
            if (ms->unk52[1] != 0xFFFF) {
                count += 2;
                *list++ = entry->modelFile[5] = D_00593548[ms->unk52[1]].fileId;
                *list++ = entry->txdFile[5] = D_00593548[ms->unk52[1]].txdFileId + ms->unk66[1];
            }
            sub = ms->unk22;
            weapon = &ms->unk52[6];
            for (j = 0; j < 6; j++) {
                ofs = 0;
                col = 0;
                switch (((GlbPartEntry *)((u8 *)sub + (j << 2)))->type) {
                case 1:
                case 5:
                    continue;
                case 0:
                    if (SES_KakutoFileLoadCheck(ms->unk22[j].part) == 0) {
                        continue;
                    }
                    break;
                case 2:
                    col = ms->unk66[8];
                    break;
                case 3:
                    if ((u32)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[j].part].unk20].unkF - 0x1F) < 4) {
                        continue;
                    }
                    col = ms->unk66[9];
                    break;
                case 4:
                    if ((u32)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[j].part].unk20].unkF - 0x1F) < 4) {
                        continue;
                    }
                    ofs = (ms->unk22[j].part < 0x1B3) ? 0 : 0x1A1;
                    col = ms->unk66[10];
                    break;
                default:
                    continue;
                }
                count += 2;
                *list++ = entry->modelFile[6 + j] = (s16)D_00593D40[ms->unk22[j].part + (s16)(ofs - 0x19C)].unk0;
                *list++ = entry->txdFile[6 + j] = (s16)D_00593D40[ms->unk22[j].part + (s16)(ofs - 0x19C)].unk2 + col;
            }
            for (j = 0; j < 4; j++) {
                if (weapon[j] == 0xFFFF || D_00593C48[weapon[j] - 0x15F].fileId == -1) {
                    continue;
                }
                switch (GLB_WEAPON[GLB_DATA->unk22FC[weapon[j]].unk20].unk0) {
                default:
                    col = ms->unk66[6];
                    break;
                case 8:
                case 10:
                    col = ms->unk66[7];
                    break;
                }
                count += 2;
                *list++ = entry->modelFile[12 + j] = D_00593C48[weapon[j] - 0x15F].fileId;
                *list++ = entry->txdFile[12 + j] = D_00593C48[weapon[j] - 0x15F].txdFileId + col;
            }
            *list = 0x4167;
            count++;
            ids = D_005DEE20;
            status = D_005DEEE8;
            list = D_005DEC90;
            for (i = 0; i < count; i++) {
                readId = _DISC_RegistReadFile(*list, type, 0xFFFFFFFF);
                if (readId >= 0) {
                    *ids = readId;
                    loaded++;
                    *status = 2;
                }
                ids++;
                list++;
                status++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 2;
            } else {
                work->unk1 = 1;
            }
        } else {
            status = D_005DEEE8;
            count = 0;
            list = D_005DEC90;
            for (i = 0; i < 200 && *list != 0xFFFF; i++) {
                if (DISC_RegistTenkai(*list, 0, 0xFFFFFFFF) == 1) {
                    *status = 2;
                    loaded++;
                }
                count++;
                status++;
                list++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 4;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 1:
        type = 2;
        if (work->fileNo == 0) {
            type = 4;
        }
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        list = D_005DEC90;
        ids = D_005DEE20;
        for (i = 0; i < count; i++) {
            if (*status == 0) {
                readId = _DISC_RegistReadFile(*list, type, 0xFFFFFFFF);
                if (readId >= 0) {
                    *ids = readId;
                    loaded++;
                    *status = 2;
                }
            }
            status++;
            list++;
            ids++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 2:
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        for (i = 0; i < count; i++) {
            if (*status == 2) {
                if (DISC_ReadEndChk(D_005DEE20[i]) == 1) {
                    *status = 1;
                    loaded++;
                }
            } else if (*status == 1) {
                loaded++;
            }
            status++;
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                if (work->fileNo == 0) {
                    work->unk1 = 5;
                } else {
                    work->done = 1;
                    work->unk1 = 6;
                }
            } else {
                work->unk1 = 1;
            }
        }
        break;
    case 3:
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        list = D_005DEC90;
        for (i = 0; i < count; i++) {
            if (*status == 0 && DISC_RegistTenkai(*list, 0, 0xFFFFFFFF) == 1) {
                *status = 2;
                loaded++;
            }
            status++;
            list++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 4:
        count = work->unk3;
        loaded = 0;
        status = D_005DEEE8;
        ids = D_005DEE20;
        for (i = 0; i < count; i++) {
            if (*status == 2) {
                if (DISC_ReadEndChk(*ids) == 1) {
                    *status = 1;
                    loaded++;
                }
            } else if (*status == 1) {
                loaded++;
            }
            status++;
            ids++;
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                entry = &D_005DF058[D_005E0CC8];
                entry->modelID = B3D_CloneModel(D_005DF050, -1);
                for (j = 0; j < 16; j++) {
                    if (entry->txdFile[j] == -1) {
                        continue;
                    }
                    entry->txdHandle[j] = FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[j]));
                    entry->txdHandle[j] = B3D_SetTextureDictionary(FIFO_GetAddress(entry->txdHandle[j]), -1);
                    if (j == 0) {
                        handle = FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[0]));
                        /* the body model's pack entry is fetched but dropped; the original passes an uninitialized pointer */
                        func_00553510(FIFO_GetAddress(handle), 0);
                        entry->modelHandle[0] = B3D_SetModel(body, entry->txdHandle[0], -1);
                    } else {
                        entry->modelHandle[j] = FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[j]));
                        entry->modelHandle[j] = B3D_SetModel(FIFO_GetAddress(entry->modelHandle[j]), entry->txdHandle[j], -1);
                    }
                }
                B3D_DelModel(D_005DF050);
                state = &D_005DF028[D_005E0CC9];
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[D_005E0CC9]].unk0];
                txdNo = D_005E0CC9 * 0x16 + 0x10;
                modelNo = (D_005E0CC9 - 3) * 6 + 0x2D;
                state->partCount = 0;
                for (j = 0; j < 3; j++) {
                    if (D_00593AD0[ms->unk52[0]][j] != 0) {
                        state->partCount++;
                    }
                }
                for (j = 0; j < 3; j++) {
                    partNo = D_00593AD0[ms->unk52[0]][j];
                    if (partNo == 0) {
                        continue;
                    }
                    data = func_00553510(FIFO_GetAddress(handle), partNo);
                    B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(handle), partNo + 1), txdNo);
                    B3D_SetModel(data, txdNo, modelNo);
                    B3D_JointModel(entry->modelID, modelNo, D_00593AC8[j], D_00593AC8[j]);
                    data = func_00553510(FIFO_GetAddress(handle), partNo + state->partCount * 2);
                    B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(handle), partNo + state->partCount * 2 + 1), txdNo + state->partCount);
                    B3D_SetModel(data, txdNo + state->partCount, modelNo + state->partCount);
                    modelNo++;
                    txdNo++;
                    state->partCount++;
                }
                state->unk1 = 0;
                state->active = 1;
                work->unk1 = 5;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 5:
        work->done = 1;
        work->unk1 = 6;
        break;
    case 6:
        break;
    }
}

/* from ovl/sento/work/q0024/func_00539FB0.c */
/* Task step: registers the battle performance files (D_005DEC90) for reading, waits for them, then loads the camera data. */
void func_00539FB0(Task *task)
{
    SesLoadWork *work = (SesLoadWork *)task->state;
    s8 *flag;
    s8 *id;
    u16 *file;
    s32 i;
    s32 count;
    s32 loaded;
    u8 type;
    s8 ret;
    s32 result;

    switch (work->unk1) {
    case 0:
        flag = D_005DEEE8;
        for (i = 0; i < 200; i++) {
            *flag++ = 0;
        }
        loaded = 0;
        if (work->fileNo != 2) {
            id = D_005DEE20;
            for (i = 0; i < 200; i++) {
                *id++ = -1;
            }
            type = work->fileNo ? 2 : 4;
            count = 0;
            file = D_005DEC90;
            for (i = 0; i < 200 && *file++ != 0xFFFF; i++) {
                count++;
            }
            flag = D_005DEEE8;
            file = D_005DEC90;
            id = D_005DEE20;
            for (i = 0; i < count; i++) {
                if (*flag == 0) {
                    ret = _DISC_RegistReadFile(*file, type, 0xFFFFFFFF);
                    if (ret >= 0) {
                        *id = ret;
                        loaded = 1;
                        *flag = 2;
                        break;
                    }
                }
                flag++;
                file++;
                id++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 2;
            } else {
                work->unk1 = 1;
            }
        } else {
            count = 0;
            file = D_005DEC90;
            for (i = 0; i < 200 && *file != 0xFFFF; i++) {
                if (DISC_RegistTenkai(*file, 0, 0xFFFFFFFF) == 1) {
                    *flag = 2;
                    loaded++;
                }
                count++;
                file++;
                flag++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 4;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 1:
        type = 2;
        if (work->fileNo == 0) {
            type = 4;
        }
        count = work->unk3;
        flag = D_005DEEE8;
        file = D_005DEC90;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 0) {
                ret = _DISC_RegistReadFile(*file, type, 0xFFFFFFFF);
                if (ret >= 0) {
                    *id = ret;
                    loaded = 1;
                    *flag = 2;
                    break;
                }
            }
            flag++;
            file++;
            id++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 2:
        count = work->unk3;
        flag = D_005DEEE8;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 2) {
                if (DISC_ReadEndChk(*id) == 1) {
                    *flag = 1;
                    loaded++;
                }
            } else if (*flag == 1 || *flag == 3) {
                loaded++;
            }
            flag++;
            id++;
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                SEC_StartLoadCameraData();
                work->unk1 = 6;
            } else {
                work->unk1 = 1;
            }
        }
        break;
    case 3:
        count = work->unk3;
        flag = D_005DEEE8;
        file = D_005DEC90;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 0 && DISC_RegistTenkai(*file, 0, 0xFFFFFFFF) == 1) {
                *flag = 2;
                loaded++;
            }
            flag++;
            file++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 4:
        count = work->unk3;
        flag = D_005DEEE8;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 2) {
                if (DISC_ReadEndChk(*id) == 1) {
                    *flag = 1;
                    loaded++;
                }
            } else if (*flag == 1 || *flag == 3) {
                loaded++;
            }
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                SEC_StartLoadCameraData();
                work->unk1 = 6;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 6:
        result = SEC_LoadIsEndCameraData();
        if (result == 1) {
            work->done = result;
            work->unk1 = 7;
        }
        break;
    case 7:
        break;
    }
}

/* from ovl/sento/work/q0024/func_0053A468.c */
/* Task step: registers all battle performance files (D_005DEC90) for reading at once, waits for them and for the camera data. */
void func_0053A468(Task *task)
{
    SesLoadWork *work = (SesLoadWork *)task->state;
    s8 *flag;
    s8 *id;
    u16 *file;
    s32 i;
    s32 count;
    s32 loaded;
    u8 type;
    s8 ret;
    s32 result;

    switch (work->unk1) {
    case 0:
        flag = D_005DEEE8;
        for (i = 0; i < 200; i++) {
            *flag++ = 0;
        }
        loaded = 0;
        if (work->fileNo != 2) {
            id = D_005DEE20;
            for (i = 0; i < 200; i++) {
                *id++ = -1;
            }
            type = work->fileNo ? 2 : 4;
            count = 0;
            file = D_005DEC90;
            for (i = 0; i < 200 && *file++ != 0xFFFF; i++) {
                count++;
            }
            flag = D_005DEEE8;
            file = D_005DEC90;
            id = D_005DEE20;
            for (i = 0; i < count; i++) {
                if (*flag == 0) {
                    ret = _DISC_RegistReadFile(*file, type, 0xFFFFFFFF);
                    if (ret >= 0) {
                        *id = ret;
                        loaded++;
                        *flag = 2;
                    }
                }
                flag++;
                file++;
                id++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 2;
            } else {
                work->unk1 = 1;
            }
        } else {
            count = 0;
            file = D_005DEC90;
            for (i = 0; i < 200 && *file != 0xFFFF; i++) {
                if (DISC_RegistTenkai(*file, 0, 0xFFFFFFFF) == 1) {
                    *flag = 2;
                    loaded++;
                }
                count++;
                file++;
                flag++;
            }
            work->unk3 = count;
            work->unk4 = loaded;
            if (loaded > 0) {
                work->unk1 = 4;
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 1:
        type = 2;
        if (work->fileNo == 0) {
            type = 4;
        }
        count = work->unk3;
        flag = D_005DEEE8;
        file = D_005DEC90;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 0) {
                ret = _DISC_RegistReadFile(*file, type, 0xFFFFFFFF);
                if (ret >= 0) {
                    *id = ret;
                    loaded++;
                    *flag = 2;
                }
            }
            flag++;
            file++;
            id++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 2:
        count = work->unk3;
        flag = D_005DEEE8;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 2) {
                if (DISC_ReadEndChk(*id) == 1) {
                    *flag = 1;
                    loaded++;
                }
            } else if (*flag == 1 || *flag == 3) {
                loaded++;
            }
            flag++;
            id++;
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                result = SEC_LoadIsEndCameraData();
                if (result == 1) {
                    work->done = result;
                    work->unk1 = 7;
                } else {
                    work->unk1 = 6;
                }
            } else {
                work->unk1 = 1;
            }
        }
        break;
    case 3:
        count = work->unk3;
        flag = D_005DEEE8;
        file = D_005DEC90;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 0 && DISC_RegistTenkai(*file, 0, 0xFFFFFFFF) == 1) {
                *flag = 2;
                loaded++;
            }
            flag++;
            file++;
        }
        work->unk4 += loaded;
        if (loaded > 0) {
            work->unk1 = 2;
        }
        break;
    case 4:
        count = work->unk3;
        flag = D_005DEEE8;
        id = D_005DEE20;
        loaded = 0;
        for (i = 0; i < count; i++) {
            if (*flag == 2) {
                if (DISC_ReadEndChk(*id) == 1) {
                    *flag = 1;
                    loaded++;
                }
            } else if (*flag == 1 || *flag == 3) {
                loaded++;
            }
        }
        if (loaded == work->unk4) {
            if (loaded == count) {
                result = SEC_LoadIsEndCameraData();
                if (result == 1) {
                    work->done = result;
                    work->unk1 = 7;
                } else {
                    work->unk1 = 6;
                }
            } else {
                work->unk1 = 3;
            }
        }
        break;
    case 6:
        result = SEC_LoadIsEndCameraData();
        if (result == 1) {
            work->done = result;
            work->unk1 = 7;
        }
        break;
    case 7:
        break;
    }
}

/* from ovl/sento/work/q0025/func_0053A940.c */
/* Merges the geometry of part model `part` into battle model slot `slot` (party 0..5, enemy 6..10) and frees the part model. */
void func_0053A940(u8 slot, u8 part)
{
    SesModelEntry *entry;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    u16 type;
    u16 kind;
    u16 body;
    u8 i;

    entry = &D_005DF058[slot];
    switch (part) {
    case 0:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[0];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0];
        }
        for (i = 0; i < 9; i++) {
            if (D_005944A0[kind][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594478[i], entry->modelHandle[part], D_00594478[i]);
            }
        }
        if (entry->unk4 == 0 && D_005944A0[kind][2] == 1) {
            B3D_ModelSetNodeDisp(entry->modelID, 4, 1);
        }
        B3D_DelModel(entry->modelHandle[part]);
        break;
    case 1:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[5];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[5];
        }
        for (i = 0; i < 8; i++) {
            if (D_00594600[kind - 0x27][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594488[i], entry->modelHandle[part], D_00594488[i]);
            }
        }
        B3D_DelModel(entry->modelHandle[part]);
        break;
    case 2:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[4];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[4];
        }
        for (i = 0; i < 5; i++) {
            if (D_00594890[kind - 0x7F][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594498[i], entry->modelHandle[part], D_00594498[i]);
            }
        }
        B3D_DelModel(entry->modelHandle[part]);
        break;
    case 3:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[3];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[3];
        }
        for (i = 0; i < 5; i++) {
            if (D_00594798[kind - 0x4E][i] == 1) {
                B3D_AddGeometry(entry->modelID, D_00594490[i], entry->modelHandle[part], D_00594490[i]);
            }
        }
        B3D_DelModel(entry->modelHandle[part]);
        break;
    case 4:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[2];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[2];
        }
        if (D_00594768[kind - 0xDD] == 1) {
            B3D_AddGeometry(entry->modelID, 0x14, entry->modelHandle[part], 0x14);
            B3D_DelModel(entry->modelHandle[part]);
        }
        break;
    case 5:
        if (slot < 6) {
            kind = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[1];
        } else {
            kind = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[1];
        }
        if (D_00594738[kind - 0xAE] == 1) {
            B3D_AddGeometry(entry->modelID, 0x13, entry->modelHandle[part], 0x13);
            B3D_DelModel(entry->modelHandle[part]);
        }
        break;
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
        if (slot < 6) {
            ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0];
            kind = ms->unk22[part - 6].part - 0x19C;
            type = ms->unk22[part - 6].type;
        } else {
            teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2];
            kind = teki->unk22[part - 6].part - 0x19C;
            type = teki->unk22[part - 6].type;
        }
        switch (type) {
        case 0:
        case 1:
        case 5:
            break;
        case 4:
            if (kind >= 0x17) {
                kind += 0x1A1;
            }
        case 2:
        case 3:
            B3D_AddGeometry(entry->modelID, D_00594E38[kind], entry->modelHandle[part], D_00594E38[kind]);
            B3D_DelModel(entry->modelHandle[part]);
            break;
        }
        break;
    case 12:
    case 13:
    case 14:
    case 15:
        if (slot < 6) {
            kind = SES_GLB_WEAPON->ms[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].weapon[part - 12] - 0x15F;
            body = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[0];
        } else {
            kind = SES_GLB_WEAPON->teki[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].weapon[part - 12] - 0x15F;
            body = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0];
        }
        B3D_AddGeometry(entry->modelID, D_00595008[kind], entry->modelHandle[part], D_00595008[kind]);
        kind += 0x15F;
        if (kind >= 0x16B && kind < 0x174) {
            if (D_005944A0[body][2] == 1) {
                B3D_ModelSetNodeDisp(entry->modelID, 4, 1);
                entry->unk4 = 0;
            }
            if (kind == 0x16E) {
                B3D_AddGeometry(entry->modelID, 0x28, entry->modelHandle[part], 0x28);
                B3D_AddGeometry(entry->modelID, 0x29, entry->modelHandle[part], 0x29);
                B3D_AddGeometry(entry->modelID, 0x2A, entry->modelHandle[part], 0x2A);
                B3D_AddGeometry(entry->modelID, 0x2B, entry->modelHandle[part], 0x2B);
            }
        }
        B3D_DelModel(entry->modelHandle[part]);
        break;
    }
}

/* from ovl/sento/work/q0025/func_0053B2C8.c */
/* Adds the body geometry of enemy model slot `slot` (6..10) from its base model and frees that model. */
void func_0053B2C8(u8 slot)
{
    SesModelEntry *entry;
    u8 *bodyType;
    u8 i;

    entry = &D_005DF058[slot];
    bodyType = &D_005949A0[(u16)(GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0] - 0x10C)];
    for (i = 0; i < 31; i++) {
        if (D_005949F8[*bodyType][i] == 1) {
            B3D_AddGeometry(entry->modelID, D_00594980[i], entry->modelHandle[0], D_00594980[i]);
        }
    }
    B3D_DelModel(entry->modelHandle[0]);
}

/* from ovl/sento/work/q0026/func_0053B400.c */
/* Builds the battle model of slot `slot` from its loaded files: texture dictionaries, part models, attached
 * sub-parts, then releases the file buffers.
 * The original keeps the slot's entry pointer in two registers (one for the head and the release loop, one
 * for the build loop). The second look-up (`files`) only stays a separate value if the first compiler CSE
 * pass cannot tie it to `entry`, which the (redundant) conditional re-assignment of `entry` achieves. */
void func_0053B400(u8 slot)
{
    s32 clone;
    s32 handle;
    s32 modelNo;
    SesModelEntry *entry = &D_005DF058[slot];
    SesModelEntry *files;
    SesModelState *state = &D_005DF028[slot];
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    B3dChunkHeader *data;
    B3dChunkHeader *partData;
    s32 i;
    s32 j;
    s32 txdNo;
    s32 partModel;
    u8 partNo;
    s32 texNo;

    entry->modelID = slot + 1;
    if (slot < 6) {
        entry = &D_005DF058[slot];
    }
    files = &D_005DF058[slot];
    if (slot < 6) {
        modelNo = 0x16;
        clone = 1;
        entry->modelID = B3D_CloneModel(D_003C98AC, slot + 1);
    } else if (entry->modelFile[1] != -1 && entry->modelFile[2] != -1 && entry->modelFile[3] != -1) {
        modelNo = 0x16;
        clone = 1;
    } else {
        clone = 0;
        modelNo = files->modelID;
    }
    for (i = 0; i < 16; i++) {
        if (files->modelFile[i] == -1) {
            continue;
        }
        data = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(files->txdFile[i])));
        if (slot < 3) {
            files->txdHandle[i] = slot * 0x16 + i;
        } else {
            texNo = i + 0x43;
            files->txdHandle[i] = slot * 0x16 + texNo;
        }
        files->txdHandle[i] = B3D_SetTextureDictionary(data, files->txdHandle[i]);
        if (i == 0) {
            handle = FIFO_GetHandle(DISC_GetFifoId(files->modelFile[0]));
            data = func_00553510(FIFO_GetAddress(handle), 0);
        } else {
            data = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(files->modelFile[i])));
        }
        if ((u32)(i - 6) < 6) {
            if (slot < 6) {
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0];
                modelNo = 0x16;
                if (ms->unk22[i - 6].type == 0) {
                    modelNo = slot + 0x22;
                }
            } else {
                teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2];
                modelNo = 0x16;
                if (teki->unk22[i - 6].type == 0) {
                    modelNo = slot + 0x22;
                }
            }
        } else if (i >= 12) {
            modelNo = 0x16;
        }
        files->modelHandle[i] = B3D_SetModel(data, files->txdHandle[i], modelNo);
        if (clone == 1) {
            func_0053A940(slot, i);
        }
        if (i != 0) {
            continue;
        }
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0];
        state->partCount = 0;
        for (j = 0; j < 3; j++) {
            if (D_00593AD0[ms->unk52[0]][j] != 0) {
                state->partCount++;
            }
        }
        txdNo = slot * 0x16 + 0x10;
        if (slot < 3) {
            partModel = slot * 6 + 4;
        } else {
            partModel = (slot - 3) * 6 + 0x2D;
        }
        for (j = 0; j < 3; j++) {
            partNo = D_00593AD0[ms->unk52[0]][j];
            if (partNo == 0) {
                continue;
            }
            partData = func_00553510(FIFO_GetAddress(handle), partNo);
            B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(handle), partNo + 1), txdNo);
            B3D_SetModel(partData, txdNo, partModel);
            B3D_JointModel(files->modelID, partModel, D_00593AC8[j], D_00593AC8[j]);
            partData = func_00553510(FIFO_GetAddress(handle), partNo + state->partCount * 2);
            B3D_SetTextureDictionary(func_00553510(FIFO_GetAddress(handle), partNo + state->partCount * 2 + 1), txdNo + state->partCount);
            B3D_SetModel(partData, txdNo + state->partCount, partModel + state->partCount);
            partModel++;
            txdNo++;
        }
        state->unk1 = 0;
        state->active = 1;
    }
    if (files->modelFile[0] != -1) {
        for (i = 0; i < 16; i++) {
            if (entry->modelFile[i] != -1) {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[i])));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->txdFile[i])));
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[i])));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(entry->modelFile[i])));
            }
        }
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053BA10);

/* from ovl/sento/work/q0049/func_0053C2E8.c */
#define ACT_VIEW (((SentoActResultTable *)actionResult)->act)
#define COUNTER_VIEW (((SentoCounterTable *)counterResult)->act)
/* Enemy-MS version of func_0053BA10: adds the animation files one performance entry needs to the load list; returns the new count. */
s32 func_0053C2E8(SesEnshutsuData *data, s32 count, u8 no)
{
    u16 type;
    u16 fileNo;
    u16 tech;
    s32 animNo;
    s32 i;
    s32 j;
    s32 result;
    s32 noBase;
    GlbRec1BAE8 *ms;
    GlbRec144C8 *pilot;
    SesAnimSlot *slot;

    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data->attacker - 6].unk0].unk2];
    animNo = D_005960F0[ms->unk3A[0] - 0x10C];
    type = D_0059B158[data->kind];
    if (type == 7 && (ms->unk12 & 1) && data->kind != 0x2D && data->kind != 0x43 && data->kind != 0x44) {
        type = 0xFFF7;
    } else if (type == 7) {
        type = 0xFFFF;
    }
    if (type == 0xFFFC) {
        noBase = ms->unk22[0].type == 0;
        tech = data->tech & 0x7FFF;
        for (i = 0; i < 6 && ms->unk22[i].part != tech; i++) {
        }
        type = i + 0xE - noBase;
    } else if (type == 0xFFF7) {
        result = 0;
        for (i = 0; i < no; i++) {
            for (j = 0; j < 11 && ACT_VIEW[i].target[j].unit != 0xFF; j++) {
                if (ACT_VIEW[i].target[j].unit == data->attacker && (ACT_VIEW[i].unk828[data->attacker][0] & 0x800004)) {
                    result = 1;
                } else if (COUNTER_VIEW[i][j].unit == data->attacker && (COUNTER_VIEW[i][j].unk828[data->attacker][0] & 0x800004)) {
                    result = 1;
                }
            }
            if (ACT_VIEW[i].unit == data->attacker) {
                if (ACT_VIEW[i].kind == 5
                    || (ACT_VIEW[i].kind == 3 && (ACT_VIEW[i].waza == 0xF || ACT_VIEW[i].waza == 0x5B)
                        && ACT_VIEW[i].hit[ACT_VIEW[i].unit].result != 0x1F)) {
                    result = 2;
                } else if (ACT_VIEW[i].kind == 3 && ACT_VIEW[i].waza == 0x2A
                           && ACT_VIEW[i].hit[ACT_VIEW[i].unit].result != 0x1F) {
                    result = 3;
                }
            }
        }
        if (result == 2) {
            type = 3;
        } else {
            type = 5;
        }
    } else if (type == 0xFFFA) {
        if (D_00595CE0[data->tech] == 0xFFF8) {
            pilot = &GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[data->attacker - 6].unk0].unk4];
            for (i = 0; i < 4 && pilot->unk54[i] != data->tech; i++) {
            }
            type = i + 0x13;
        } else if (D_00595CE0[data->tech] == 0xFFFC) {
            noBase = ms->unk22[0].type == 0;
            tech = data->unk8 & 0x7FFF;
            for (i = 0; i < 6 && ms->unk22[i].part != tech; i++) {
            }
            type = i + 0xE - noBase;
        }
    }
    if (type == 0xFFFF) {
        return count;
    }

    for (i = 0; i < 3 && D_00595BB0[type][i].unk2 != 0xFFFF; i++) {
        fileNo = D_005962F8[animNo][D_00595BB0[type][i].unk2].unk2;
        if (fileNo == 0x80) {
            break;
        }
        slot = D_005E1084;
        j = 0x21;
        while (j < (u8)D_005E0ED8 + 0x21 && fileNo != slot->fileNo) {
            j++;
            slot++;
        }
        if (j == (u8)D_005E0ED8 + 0x21) {
            slot->unk0 = data->attacker;
            slot->fileNo = fileNo;
            D_005E0ED8++;
            D_005DEC90[count] = fileNo;
            count++;
        }
    }

    if (data->kind == 0x2A) {
        fileNo = D_0059553E;
        slot = D_005E1084;
        j = 0x21;
        while (j < (u8)D_005E0ED8 + 0x21 && fileNo != slot->fileNo) {
            j++;
            slot++;
        }
        if (j == (u8)D_005E0ED8 + 0x21) {
            slot->unk0 = data->attacker;
            slot->fileNo = fileNo;
            D_005E0ED8++;
            D_005DEC90[count++] = fileNo;
        }
    }
    return count;
}

/* from ovl/sento/work/q0028/func_0053C930.c */
/* Sets a unit's motion: enemy units of kind 2 use the alternate handler; a reset to motion 0 while a status is active becomes motion 6. */
void func_0053C930(u8 unit, u16 motion, u8 arg2, u8 arg3)
{
    SesUnitEffect *effect = &D_005DE7D8[unit];

    if (unit < 6) {
        /* party unit */
        if (motion == 0 && (effect->flags & 0xA) != 0) {
            if (effect->unkC == 7) {
                return;
            }
            motion = 6;
        }
        func_0053CA00(unit, motion, arg2, arg3);
    } else if (func_0053D8D8(unit) != 2) {
        /* enemy unit that uses the normal handler (same steps as a party unit) */
        if (motion == 0 && (effect->flags & 0xA) != 0) {
            if (effect->unkC == 7) {
                return;
            }
            motion = 6;
        }
        func_0053CA00(unit, motion, arg2, arg3);
    } else {
        func_0053CF68(unit, motion, arg2, arg3);
    }
}

/* from ovl/sento/work/q0029/func_0053CA00.c */
/* Starts motion `motion` on a battle model (player units and ordinary enemies): resolves its (up to three) animation files, sets the model's animation and the unit's play speed. */
void func_0053CA00(u8 unit, u16 motion, u8 arg2, u8 arg3)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *enemy;
    SesAnimSlot *slot;
    SesFadeFlag *step;
    s32 alt;
    s32 i;
    s32 k;
    s16 fileNo;
    f32 frames;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    alt = 0;
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    if (motion != 0x13 && motion == effect->unkC) {
        return;
    }
    if (motion == 6 && effect->unkC == 7) {
        return;
    }
    if (motion == 0 && effect->unkC == 7 && (effect->flags & 0xA)) {
        return;
    }
    if (motion == 0xFE) {
        motion = 0x1A;
        alt = 1;
    }
    for (i = 0; i < 3 && (step = &D_00595750[motion][i])->unk2 != 0xFFFF; i++) {
        slot = D_005E0F64;
        fileNo = D_005954F2[step->unk2].unk0;
        if (motion == 0x1A || motion == 0x1D) {
            if (alt == 0) {
                if (unit < 6) {
                    fileNo += GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[unit]].unk0].unkF;
                } else {
                    fileNo += GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk4].unkE;
                }
            } else {
                fileNo += 5;
            }
        } else if (motion == 0x1E || motion == 0x23) {
            if (unit < 6) {
                ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[unit]].unk0];
                for (k = 0; k < 6 && ms->unk22[k].type != 0; k++) {
                }
                fileNo += (s8)D_00595338[ms->unk22[k].part - 0x19C] - 1;
            } else {
                enemy = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
                for (k = 0; k < 6 && enemy->unk22[k].type != 0; k++) {
                }
                fileNo += (s8)D_00595338[enemy->unk22[k].part - 0x19C] - 1;
            }
        }
        if (fileNo < 0x3E59) {
            entry->motion[i] = fileNo;
        } else {
            for (k = 0x21; k < 0x46 && fileNo != slot->fileNo; k++, slot++) {
            }
            if (k == 0x46) {
                PS2_SysError3(D_005CBD78, fileNo, motion, 0, 0);
            }
            entry->motion[i] = k + 3;
        }
    }
    step = &D_00595750[motion][i - 1];
    for (; i < 3; i++) {
        entry->motion[i] = -1;
    }
    if ((step->unk0 & 1) || arg2 >= 2) {
        model->flags |= 4;
    } else {
        model->flags &= ~4;
    }
    model->anim = entry->motion[0];
    model->unk2C = 0;
    model->duration = B3D_GetAnimationDuration(entry->motion[0]);
    model->speed = 1.0f;
    model->time = 0;
    entry->unk108 = 0;
    effect->unkC = motion;
    effect->unk0 |= 1;
    effect->unk18 = frames = D_005954F0[D_00595750[motion][0].unk2].unk0;
    effect->unk10 = model->duration / frames;
    effect->unk14 = 0;
    effect->unk24 = arg2;
    effect->unk1C = (arg3 != 0xFF) ? arg3 : D_00595750[motion][0].unk1;
}

/* from ovl/sento/work/q0029/func_0053CF68.c */
/* Starts motion `motion` on an enemy battle model of the alternate kind: its animation files come from the per-kind table of its MS. */
void func_0053CF68(u8 unit, u16 motion, u8 arg2, u8 arg3)
{
    s32 kind;
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;
    GlbRec1BAE8 *ms;
    SesAnimSlot *slot;
    SesFadeFlag *step;
    s32 i;
    s32 k;
    s16 fileNo;
    f32 frames;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
    kind = D_005960F0[ms->unk3A[0] - 0x10C];
    if (motion != 6 && motion == effect->unkC) {
        return;
    }
    if (motion == 0xFE) {
        motion = 0xA;
    }
    for (i = 0; i < 3 && (step = &D_00595BB0[motion][i])->unk2 != 0xFFFF; i++) {
        fileNo = D_005962FA[kind][step->unk2].unk0;
        slot = D_005E0F64;
        if (fileNo == 0x80) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x19;
            } else {
                entry->motion[i] = 0x1D;
            }
        } else if (fileNo == 0x81) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x1A;
            } else {
                entry->motion[i] = 0x1E;
            }
        } else if (fileNo == 0x82) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x1B;
            } else {
                entry->motion[i] = 0x1F;
            }
        } else if (fileNo == 0x83) {
            if (D_005E0FF8.unk0 == GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2) {
                entry->motion[i] = 0x1C;
            } else {
                entry->motion[i] = 0x20;
            }
        } else {
            for (k = 0x21; k < 0x46 && fileNo != slot->fileNo; k++, slot++) {
            }
            if (k == 0x46) {
                PS2_SysError3(D_005CBD78, fileNo, motion, 0, 0);
            }
            entry->motion[i] = k + 3;
        }
    }
    step = &D_00595BB0[motion][i - 1];
    for (; i < 3; i++) {
        entry->motion[i] = -1;
    }
    if ((step->unk0 & 1) || arg2 >= 2) {
        model->flags |= 4;
    } else {
        model->flags &= ~4;
    }
    model->anim = entry->motion[0];
    model->unk2C = 0;
    model->duration = B3D_GetAnimationDuration(entry->motion[0]);
    model->speed = 1.0f;
    model->time = 0;
    entry->unk108 = 0;
    effect->unkC = motion;
    effect->unk0 |= 1;
    effect->unk18 = frames = D_005962F8[kind][D_00595BB0[motion][0].unk2].unk0;
    effect->unk10 = model->duration / frames;
    effect->unk14 = 0;
    effect->unk24 = arg2;
    if (arg3 != 0xFF) {
        effect->unk1C = arg3;
    } else {
        effect->unk1C = D_00595BB0[motion][0].unk1;
    }
}

/* from ovl/sento/work/q0030/func_0053D448.c */
/* Starts animation step `step` of a battle model's current motion and sets the unit's play speed and frame count. */
void func_0053D448(u8 unit, u8 step, u8 flags, u8 arg3, u8 arg4)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;
    GlbRec1BAE8 *ms;
    u8 kind;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    entry->unk108 = step;
    model->anim = entry->motion[step];
    model->unk2C = 0;
    model->duration = B3D_GetAnimationDuration(entry->motion[step]);
    model->speed = 1.0f;
    model->time = 0;
    effect->unk0 |= 1;
    if (unit < 6 || func_0053D8D8(unit) != 2) {
        effect->unk18 = D_005954F0[D_00595750[effect->unkC][step].unk2].unk0;
    } else {
        ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
        kind = D_005960F0[ms->unk3A[0] - 0x10C];
        effect->unk18 = D_005962F8[kind][D_00595BB0[effect->unkC][step].unk2].unk0;
    }
    effect->unk10 = model->duration / effect->unk18;
    effect->unk24 = arg3;
    effect->unk14 = 0;
    if (arg4 != 0xFF) {
        effect->unk1C = arg4;
    } else if (unit < 6 || func_0053D8D8(unit) != 2) {
        effect->unk1C = D_00595750[effect->unkC][step].unk1;
    } else {
        effect->unk1C = D_00595BB0[effect->unkC][step].unk1;
    }
    if (flags & 2) {
        effect->unk20 = effect->unk1C;
        effect->unk0 |= flags;
    } else {
        effect->unk0 &= ~2;
    }
}

/* from ovl/sento/work/n045/func_0053D708.c */
/* Sets a unit's motion and jumps the model and the unit's frame counter to the end of its first animation step. */
void func_0053D708(u8 unit, u8 motion)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;
    SesModelAnim *model;

    func_0053C930(unit, motion, 1, 0xFF);
    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    model = (SesModelAnim *)B3D_GetModel(entry->modelID);
    entry->unk108 = 0;
    effect->unk14 = effect->unk18;
    model->time = model->duration;
}

/* from ovl/sento/work/q0030/func_0053D788.c */
/* Advances a battle model to its step animation step once the current one has finished: 0 = still playing, 1 = step step (started unless `hold`), 2 = motion over. */
s32 func_0053D788(u8 unit, u8 hold, u8 arg2, u8 arg3)
{
    SesModelEntry *entry;
    SesUnitEffect *effect;

    entry = &D_005DF058[unit];
    effect = &D_005DE7D8[unit];
    B3D_GetModel(entry->modelID);
    if (effect->unk18 <= effect->unk14 && effect->unk24 == 0) {
        if (entry->unk108 == 2 || entry->motion[entry->unk108 + 1] == -1) {
            entry->unk108 = 3;
            return 2;
        }
        if (hold == 0) {
            entry->unk108++;
            func_0053D448(unit, entry->unk108, 0, arg2, arg3);
        }
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/n045/func_0053D890.c */
/* Clears (on == 1) or sets bit 0 of a unit's effect flags. */
void func_0053D890(u8 unit, u8 on)
{
    SesUnitEffect *effect;

    effect = &D_005DE7D8[unit];
    if (on == 1) {
        effect->unk0 &= ~1;
    } else {
        effect->unk0 |= 1;
    }
}

/* from ovl/sento/work/n045/func_0053D8D8.c */
/* Classifies an enemy unit's MS: 0 when its slots 3-5 are all filled, else 1, or 2 when its MS kind has no entry (0xFF) in D_005949A0. */
s32 func_0053D8D8(u8 id)
{
    GlbRec1BAE8 *ms;

    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2];
    if (ms->unk3A[4] != 0xFFFF && ms->unk3A[3] != 0xFFFF && ms->unk3A[5] != 0xFFFF) {
        return 0;
    }
    if (D_005949A0[(u16)(ms->unk3A[0] - 0x10C)] != 0xFF) {
        return 1;
    }
    return 2;
}

/* from ovl/sento/work/n045/func_0053D988.c */
/* Returns 1 when a technique's item kind is in the range 5-16, otherwise 0. */
s32 func_0053D988(u16 tech)
{
    GlbRecBFA8 *item;

    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[tech & 0x7FFF].unk20];
    switch (item->unkF) {
    case 5:
    case 6:
    case 7:
    case 8:
    case 9:
    case 10:
    case 11:
    case 12:
    case 13:
    case 14:
    case 15:
    case 16:
        return 1;
    case 17:
    case 18:
    case 19:
    case 20:
    case 21:
    case 22:
    case 23:
    case 24:
    case 25:
    case 26:
    case 31:
    case 32:
    case 33:
    case 34:
        return 0;
    }
    return 0;
}

/* from ovl/sento/work/n045/func_0053D9F8.c */
/* Picks the battle effect type for technique `tech` from its item kind (weapon class, own/enemy side, self-targeted). */
u16 func_0053D9F8(u8 unit, u16 tech, u16 sub)
{
    GlbRecBFA8 *item;
    u16 type;

    item = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[tech & 0x7FFF].unk20];
    switch (item->unkF) {
    case 5:
        type = 0x28;
        break;
    case 6:
        type = 0x29;
        break;
    case 7:
        type = 0x2A;
        break;
    case 8:
        type = 0x2B;
        break;
    case 9:
        type = 0x44;
        break;
    case 10:
        type = 0x45;
        break;
    case 11:
        type = 0x2C;
        break;
    case 12:
        type = 0x2D;
        break;
    case 13:
        type = 0x2E;
        break;
    case 14:
        type = 0x2F;
        break;
    case 15:
        type = 0x30;
        break;
    case 16:
        type = 0x31;
        break;
    case 17:
    case 18:
    case 19:
    case 20:
    case 31:
    case 32:
    case 33:
    case 34:
        if (tech != sub) {
            if (tech & 0x8000) {
                if (item->unkF == 17) {
                    type = 0x34;
                } else if (item->unkF == 18) {
                    type = 0x35;
                } else if (item->unkF == 19) {
                    type = 0x38;
                } else if (item->unkF == 20) {
                    type = 0x39;
                } else if (item->unkF == 31) {
                    type = 0x34;
                } else if (item->unkF == 32) {
                    type = 0x35;
                } else if (item->unkF == 33) {
                    type = 0x38;
                } else if (item->unkF == 34) {
                    type = 0x39;
                }
            } else {
                if (item->unkF == 17) {
                    type = 0x32;
                } else if (item->unkF == 18) {
                    type = 0x33;
                } else if (item->unkF == 19) {
                    type = 0x36;
                } else if (item->unkF == 20) {
                    type = 0x37;
                } else if (item->unkF == 31) {
                    type = 0x32;
                } else if (item->unkF == 32) {
                    type = 0x33;
                } else if (item->unkF == 33) {
                    type = 0x36;
                } else if (item->unkF == 34) {
                    type = 0x37;
                }
            }
        } else {
            if (item->unkF == 17) {
                type = 0x3A;
            } else if (item->unkF == 18) {
                type = 0x3B;
            } else if (item->unkF == 19) {
                type = 0x3C;
            } else if (item->unkF == 20) {
                type = 0x3D;
            } else if (item->unkF == 31) {
                type = 0x3A;
            } else if (item->unkF == 32) {
                type = 0x3B;
            } else if (item->unkF == 33) {
                type = 0x3C;
            } else if (item->unkF == 34) {
                type = 0x3D;
            }
        }
        break;
    case 21:
        if (D_00594E38[(tech & 0x7FFF) - 0x19C] != 7) {
            type = 0x3E;
        } else {
            type = 0x40;
        }
        break;
    case 22:
        if (D_00594E38[(tech & 0x7FFF) - 0x19C] != 7) {
            type = 0x3F;
        } else {
            type = 0x41;
        }
        break;
    case 23:
        type = 0x40;
        break;
    case 24:
        type = 0x41;
        break;
    case 25:
        type = 0x42;
        break;
    case 26:
        type = 0x43;
        break;
    }
    return type;
}

/* from ovl/sento/work/n046/func_0053DC70.c */
/* Registers the repeated hit effects of technique `tech` on a unit (count, colour, timing and sounds from the effect record). */
void func_0053DC70(u8 flags, u8 unit, u16 tech, u8 repeat, u8 delay, u8 time)
{
    f32 scale[3];
    u8 color[4];
    s32 gap;
    s32 step;
    s32 kind;
    u16 effNo;
    GlbRecBFA8 *rec;
    u8 left;
    u8 total;
    u8 pattern;
    u32 colorNo;
    s32 i;

    effNo = GLB_DATA->unk22FC[tech & 0x7FFF].unk20;
    rec = &GLB_DATA->unkBFA8[effNo];
    kind = rec->unk14 & 0x1F;
    scale[0] = scale[1] = (s16)rec->unk18 / 10.0f;
    scale[2] = (s16)rec->unk16 / 10.0f;
    if (tech & 0x8000) {
        if (effNo >= 0xB9 && effNo < 0xCF) {
            effNo = (u16)(effNo + 0x115);
        } else if ((u16)(effNo - 0x17) < 0x16) {
            effNo = (u16)(effNo + 0x1A1);
        } else if (effNo == 0x193) {
            effNo = 0x1DA;
        }
    }
    left = rec->unk1B;
    step = 0;
    if (flags & 1) {
        gap = time; /* the last parameter is the wave interval; its variable then holds the start time */
        total = repeat;
        time = delay;
    } else {
        time = 10;
        total = rec->unk1A;
        if (rec->unkF == 0x24) {
            gap = 6;
        } else if (rec->unkF == 5 || rec->unkF == 7 || rec->unkF == 9 || rec->unkF == 11 || rec->unkF == 13 ||
                   rec->unkF == 15 || rec->unkF == 17 || rec->unkF == 19 || rec->unkF == 21 || rec->unkF == 23 ||
                   rec->unkF == 25 || rec->unkF == 31 || rec->unkF == 33) {
            gap = 6;
        } else {
            gap = 0x10;
        }
        if (kind == 2 || kind == 3) {
            step = (left < 3) ? 0 : 2;
        }
    }
    pattern = 0;
    total = total * left;
    colorNo = rec->unk14 >> 5;
    if (flags & 8) {
        left = 1;
        total = 1;
    }
    switch (kind) {
    case 0:
        color[0] = color[1] = color[2] = color[3] = 0;
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x34, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    func_00536820(0x10E, time);
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            time += step;
        }
        break;
    case 1:
    case 2:
        if (colorNo == 15) {
            break;
        }
        color[0] = D_0059B630[colorNo][0];
        color[1] = D_0059B630[colorNo][1];
        color[2] = D_0059B630[colorNo][2];
        color[3] = D_0059B630[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x32, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    if (kind == 1) {
                        func_00536820(0x10F, time);
                    } else {
                        func_00536820(0x10F, time);
                    }
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                func_00536820(0x10F, time);
            }
            time += step;
        }
        break;
    case 3:
    case 4:
        if (colorNo == 15) {
            break;
        }
        color[0] = D_0059B630[colorNo][0];
        color[1] = D_0059B630[colorNo][1];
        color[2] = D_0059B630[colorNo][2];
        color[3] = D_0059B630[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x33, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    if (kind == 4) {
                        func_00536820(0x111, time);
                    } else {
                        func_00536820(0x111, time);
                    }
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                func_00536820(0x10F, time);
            }
            time += step;
        }
        break;
    case 5:
    case 6:
    case 7:
    case 8:
    case 16:
        if (colorNo == 15) {
            break;
        }
        color[0] = D_0059B610[colorNo][0];
        color[1] = D_0059B610[colorNo][1];
        color[2] = D_0059B610[colorNo][2];
        color[3] = D_0059B610[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x31, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern >= rec->unk1B) {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    switch (kind) {
                    case 5:
                        func_00536820(0x113, time);
                        break;
                    case 6:
                        func_00536820(0x112, time);
                        break;
                    case 7:
                    case 16:
                        func_00536820(0x114, time);
                        break;
                    case 8:
                        func_00536820(0x10F, time);
                        break;
                    }
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                switch (kind) {
                case 5:
                    func_00536820(0x113, time);
                    break;
                case 6:
                    func_00536820(0x112, time);
                    break;
                case 7:
                case 16:
                    func_00536820(0x114, time);
                    break;
                case 8:
                    func_00536820(0x10F, time);
                    break;
                }
            }
            time += step;
        }
        break;
    case 15:
    case 17:
        if (colorNo == 15) {
            break;
        }
        time = 1;
        color[0] = D_0059B610[colorNo][0];
        color[1] = D_0059B610[colorNo][1];
        color[2] = D_0059B610[colorNo][2];
        color[3] = D_0059B610[colorNo][3];
        for (i = 0; i < total; i++) {
            SEF_FuncRgst2(0x35, unit, unit, effNo, scale, color, pattern, time, 1);
            pattern++;
            if (pattern < rec->unk1B) {
            } else {
                pattern = 0;
            }
            left--;
            if (left == 0) {
                if (flags & 2) {
                    func_00536820(0x135, time);
                }
                if (flags & 4) {
                    func_00536938(3, 0, 0, time);
                }
                left = rec->unk1B;
                time += gap;
            }
            if (step != 0) {
                func_00536820(0x135, time);
            }
            time += step;
        }
        break;
    }
}

/* from ovl/sento/work/n046/func_0053E4B0.c */
/* Registers three hit effects on a unit, scaled by the enemy's size, with patterns rotated randomly from a table. */
void func_0053E4B0(u8 unit, u8 target, u8 kind, u8 delay, u8 arg4)
{
    f32 scale[3];
    u8 color[4];
    f32 size;
    u32 row;
    u8 col;
    s32 reverse;

    scale[0] = scale[1] = scale[2] = 1.5f;
    color[1] = color[2] = color[3] = 0xFF;
    color[0] = 0xFF;
    if (unit >= 6) {
        size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2].unk20 / 10.0f;
        scale[0] = scale[1] = scale[2] = size;
        if (size < 1.5f) {
            scale[2] = 1.5f;
            scale[1] = 1.5f;
            scale[0] = 1.5f;
        }
    }
    row = RND_Godo0() >> 30;
    col = (u32)((RND_Godo0() >> 8) * 3) >> 24;
    if ((s32)RND_Godo0() < 0) {
        reverse = 1;
    } else {
        reverse = 0;
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_00595300[row][col], delay, arg4);
    if (!reverse) {
        col++;
        if (col >= 3) {
            col = 0;
        }
    } else {
        if (col == 0) {
            col = 3;
        }
        col--;
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_00595300[row][col], delay + 4, arg4);
    if (!reverse) {
        col++;
        if (col >= 3) {
            col = 0;
        }
    } else {
        if (col == 0) {
            col = 3;
        }
        col--;
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_00595300[row][col], delay + 8, arg4);
}

/* from ovl/sento/work/n047/func_0053E708.c */
/* Schedules a burst of randomly chosen hit effects on a unit over `duration` frames, plus a final one. */
void func_0053E708(u8 unit, u8 target, u8 kind, u16 duration)
{
    f32 scale[3];
    u8 color[4];
    f32 size;
    u8 wait;
    s32 waiting;
    s32 time;
    u8 range;
    u8 pattern;
    u8 last;

    scale[0] = scale[1] = scale[2] = 1.5f;
    color[0] = color[1] = color[2] = color[3] = 0xFF;
    if (unit >= 6) {
        size = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2].unk20 / 10.0f;
        scale[0] = scale[1] = scale[2] = size;
        if (size < 1.5f) {
            scale[0] = scale[1] = scale[2] = 1.5f;
        }
    }
    wait = 5;
    waiting = 0;
    range = duration / 7;
    for (time = 0; time < duration; time++) {
        if (wait == 0) {
            if (!waiting) {
                pattern = (RND_Godo0() >> 8) * range >> 24;
                waiting = 1;
            } else if (pattern == 0) {
                pattern = (RND_Godo0() >> 8) * 10 >> 24;
                if (last == pattern) {
                    pattern += 1 + ((RND_Godo0() >> 8) * 9 >> 24);
                    if (pattern >= 10) {
                        pattern = (u8)(pattern - 10);
                    }
                }
                SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_0059B650[pattern], time, 1);
                last = pattern;
                func_00536820(0x11F, time);
                wait = 5;
                func_00536938(4, 0, 0, time);
                waiting = 0;
            } else {
                pattern--;
            }
        } else {
            wait--;
        }
    }
    pattern = (RND_Godo0() >> 8) * 10 >> 24;
    if (last == pattern) {
        pattern += 1 + ((RND_Godo0() >> 8) * 9 >> 24);
        if (pattern >= 10) {
            pattern = (u8)(pattern - 10);
        }
    }
    SEF_FuncRgst2(kind, unit, target, 0, scale, color, D_0059B650[pattern], duration, 1);
    func_00536820(0x11F, time);
    func_00536938(4, 0, 0, duration);
}

/* from ovl/sento/work/n047/func_0053EA20.c */
/* Registers a random number (3..6) of hit effects per wave, each wave delayed 25 frames more. */
void func_0053EA20(u8 unit, u8 target, u8 kind, u8 delay, u8 waves)
{
    s32 count;
    s32 wave;
    s32 i;
    u16 start;

    count = (RND_Godo0() >> 30) + 3;
    for (wave = 0; wave < waves; wave++) {
        for (i = 0; i < count; i++) {
            start = delay + ((RND_Godo0() >> 8) * 20 >> 24);
            SEF_FuncRgst(kind, unit, target, 0, 0, start, 1);
            func_00536820(0x119, start);
        }
        delay += 25;
    }
}

/* from ovl/sento/work/q0030/func_0053EB28.c */
/* Shows (mode 2) or hides and re-attaches (modes 0/1) the extra part models of a battle slot. */
void func_0053EB28(u8 slot, u8 mode)
{
    SesModelState *state;
    B3dModel *model;
    s32 type;
    s32 partModel;
    u8 flag;
    SesPartShown shown; /* one-byte struct: keeps the stored flag an 8-bit temporary, as the original has it */
    s32 j;

    state = &D_005DF028[slot];
    if (slot < 6) {
        if (slot < 3) {
            partModel = slot * 6 + 4;
        } else {
            partModel = (slot - 3) * 6 + 0x2D;
        }
        type = 0;
    } else {
        type = 2;
        if (func_0053D8D8(slot) == 0) {
            type = 1;
        }
        partModel = (slot - 6) * 6 + 0x3F;
    }
    for (j = 0; j < 3; j++) {
        if (type == 0) {
            flag = D_00593AD0[GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk0].unk52[0]][j];
        } else if (type == 1) {
            flag = D_00593AD0[GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0]][j];
        } else {
            flag = D_00593B48[GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2].unk3A[0] - 0x10C][j];
        }
        if (flag != 0) {
            if (mode == 2) {
                if (state->active == 1) {
                    model = B3D_GetModel(partModel);
                } else if (state->active == 0) {
                    model = B3D_GetModel(partModel + state->partCount);
                }
                model->unkE = (u16)model->unkE & 0xFFFE;
                shown.value = 1;
                state->unk1 = shown.value;
            } else {
                if (mode == 1) {
                    if (state->active != mode && state->active == 0) {
                        B3D_RemoveChildModel(partModel + state->partCount);
                        model = B3D_GetModel(partModel + state->partCount);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                        B3D_JointModel(SES_GetModelID(slot), partModel, D_00593AC8[j], D_00593AC8[j]);
                    }
                    model = B3D_GetModel(partModel);
                } else if (mode == 0) {
                    if (state->active != mode && state->active == 1) {
                        B3D_RemoveChildModel(partModel);
                        model = B3D_GetModel(partModel);
                        model->unkE = (u16)model->unkE & 0xFFFE;
                        B3D_JointModel(SES_GetModelID(slot), partModel + state->partCount, D_00593AC8[j], D_00593AC8[j]);
                    }
                    model = B3D_GetModel(partModel + state->partCount);
                }
                model->unk8 = 0;
                model->unkE |= 1;
                shown.value = 0;
                state->unk1 = shown.value;
            }
            partModel++;
        }
    }
    if (mode != 2) {
        state->active = mode;
    }
}

/* from ovl/sento/work/q0030/func_0053EE98.c */
/* Turns the model back to face its home position and removes its pending model callback. */
void func_0053EE98(s32 modelID)
{
    B3dV3d target;
    B3dModel *model;
    SesUnitEffect *unit;
    s32 slot;

    for (slot = 0; slot < 11; slot++) {
        if (D_005DF058[slot].modelID == modelID) {
            break;
        }
    }
    model = B3D_GetModel(modelID);
    unit = &D_005DE7D8[slot];
    target.x = D_005950C0[unit->unk9].x;
    target.y = D_005950C0[unit->unk9].y;
    target.z = 0.0f;
    B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &target, &D_00595098);
    SES_ClearModelCallback(slot, unit->unkA);
    unit->unkA = 0xFF;
}

/* from ovl/sento/work/q0050/func_0053EF68.c */
/* Battle performance step: sets up all unit models (positions, weapons, effects), queues the action
 * nodes of the current performance entries and runs them until the scene's entries are used up. */
void func_0053EF68(SesMainWork *work)
{
    s16 items[8];
    s16 kinds[8];
    B3dV3d pos;
    B3dV3d target;
    s32 i;
    s32 k;
    s32 num;
    s32 animNo;
    u16 limit;
    s32 active;
    s32 mikata;
    u8 slot;
    u8 n;
    u8 end;
    u8 next;
    u8 free;
    u8 act;
    u8 *p;
    SesUnitEffect *effect;
    SesModelEntry *entry;
    SesActionNode *node;
    SesAnimSlot *anim;
    B3dModel *model;
    B3dV3d *mpos;
    u16 prevKind;
    u16 kind;

    switch (work->unk5) {
    case 0:
        D_005E1119 = 0xFF;
        D_005E111A = 0;
        D_005E1118 = 0;
        D_005E1C85 = 0;
        D_005E1C86 = 0;
        D_005E1C87 = 0;
        D_005E1C88 = 0;
        D_005E1C83 = 0;
        work->unkA = 0;
        work->unk8 = D_005DFD10[work->unk6];
        p = D_005E1120;
        for (free = 1; free < 100; free++) {
            *p++ = free;
        }
        entry = D_005DF058;
        effect = D_005DE7D8;
        for (i = 0; i < 11; effect++, entry++, i++) {
            if (entry->modelID == 0xFFFFFFFF) {
                continue;
            }
            mikata = i < 6;
            active = 0;
            if (mikata || !(D_005E1C78[i] & 1) || (D_005E1C78[i] & 2)) {
                active = 1;
            }
            if (active) {
                slot = i;
                model = B3D_GetModel(entry->modelID);
                if (!(model->unkE & 1)) {
                    model->unkE |= 1;
                    B3D_GetModel(D_005DEFB8[i])->unkE |= 1;
                    if ((mikata || func_0053D8D8(slot) == 0) && (D_005E1C78[i] & 1)) {
                        func_0053EB28(slot, 0);
                    } else {
                        func_0053EB28(slot, 1);
                    }
                }
                if (D_005E0CCA == 0 && (mikata || func_0053D8D8(slot) != 2)) {
                    k = 0;
                    num = SentoNaibu_GetSobiBuki(slot, (u16 *)items, (u16 *)kinds);
                    for (; k < num; k++) {
                        if (kinds[k] == 0 && SES_KakutoFileLoadCheck(items[k]) == 1) {
                            SEF_WeaponDispChange(slot, GLB_DATA->unk22FC[items[k]].unk20, 1, 0, 1);
                            break;
                        }
                    }
                    if (k == num) {
                        SEF_WeaponEraseCustomMS(slot, 1);
                    }
                }
                mpos = &model->matrix->pos;
                mpos->x = D_005950C0[i].x;
                mpos->y = D_005950C0[i].y;
                mpos->z = D_005950C0[i].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                effect->unk28 = D_005950C0[i].x;
                effect->unk2C = D_005950C0[i].y;
                effect->unk30 = D_005950C0[i].z;
                if (effect->flags & 1) {
                    if (effect->effect[0] != 0xFF) {
                        SEF_FuncDelete(effect->effect[0]);
                        effect->effect[0] = 0xFF;
                    }
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    if (effect->effect[1] != 0xFF) {
                        SEF_FuncDelete(effect->effect[1]);
                        effect->effect[1] = 0xFF;
                    }
                    effect->flags |= 0x80;
                }
                if (effect->flags & 4) {
                    if (effect->effect[2] != 0xFF) {
                        SEF_FuncDelete(effect->effect[2]);
                        effect->effect[2] = 0xFF;
                    }
                    effect->flags |= 0x80;
                }
                if (effect->unkA != 0xFF) {
                    SES_ClearModelCallback(slot, effect->unkA);
                }
                effect->unk9 = i;
                effect->unkA = SES_SetModelCallback(slot, (SesModelCallback)func_0053EE98);
                model = B3D_GetModel(D_005DEFB8[i]);
                mpos = &model->matrix->pos;
                SES_GetModelPosition(slot, &pos);
                mpos->x = pos.x;
                mpos->y = pos.y;
                mpos->z = pos.z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
            } else if (D_005E1C78[i] & 1) {
                model = B3D_GetModel(entry->modelID);
                mpos = &model->matrix->pos;
                mpos->x = D_005950C0[i].x;
                mpos->y = D_005950C0[i].y;
                mpos->z = D_005950C0[i].z;
                B3D_MatrixUpdate((B3dMatrix *)model->matrix);
                effect->unk28 = D_005950C0[i].x;
                effect->unk2C = D_005950C0[i].y;
                effect->unk30 = D_005950C0[i].z;
                target.z = 0.0f;
                target.x = D_005950C0[i].x;
                target.y = D_005950C0[i].y;
                B3D_SetMatrixLookAt((B3dMatrix *)model->matrix, &target, &D_00595098);
            }
        }
        work->unk5 = 1;
    case 1:
        entry = D_005DF058;
        effect = D_005DE7D8;
        for (i = 0; i < 11; i++, effect++, entry++) {
            model = B3D_GetModel(entry->modelID);
            if (entry->modelID != 0xFFFFFFFF && (model->unkE & 1) && (effect->flags & 0x80)) {
                if ((effect->flags & 1) && effect->effect[0] == 0xFF) {
                    effect->effect[0] = SEF_FuncRgst(0x1E, i, i, 0, 0, 0, -1);
                }
                if ((effect->flags & 2) && effect->effect[1] == 0xFF) {
                    effect->effect[1] = SEF_FuncRgst(0x1F, i, i, 0, 0, 0, -1);
                }
                if ((effect->flags & 4) && !(effect->flags & 2) && effect->effect[2] == 0xFF) {
                    effect->effect[2] = SEF_FuncRgst(0x20, i, i, 0, 0, 0, -1);
                }
                effect->flags &= 0x7F;
            }
        }
        do {
            work->unkB = D_005DFD28[work->unk8].unit;
            work->unkC = D_0059B960[D_005DFD28[work->unk8].unk4];
            work->unkA = 1;
            kind = D_005DFD28[work->unk8].unk4;
            end = D_0059B660[kind + 1].start;
            for (act = D_0059B660[kind].start; act < end; act++) {
                if (D_005E1119 == 0xFF) {
                    D_005E1119 = D_005E111A;
                    node = &D_005E1188[D_005E1119];
                    node->next = 0xFF;
                    D_005E111A = D_005E1120[D_005E111A];
                } else {
                    node = &D_005E1188[D_005E1119];
                    while (1) {
                        if (node->next == 0xFF) {
                            node->next = D_005E111A;
                            D_005E111A = D_005E1120[D_005E111A];
                            node = &D_005E1188[node->next];
                            node->next = 0xFF;
                            break;
                        }
                        node = &D_005E1188[node->next];
                    }
                }
                node->func = D_00599BF0[act];
                node->unk1 = 0;
                node->unit = D_005DFD28[work->unk8].unit;
                node->target = D_005DFD28[work->unk8].target;
                node->kind = D_005DFD28[work->unk8].unk4;
                node->unk6 = D_005DFD28[work->unk8].unk6;
                node->unk8 = D_005DFD28[work->unk8].unk8;
                node->entryNo = work->unk8;
                node->startFrame = D_0059B660[D_005DFD28[work->unk8].unk4].frame + D_005E1C85;
                node->actionNo = act;
                if (node->kind == 0x1D) {
                    prevKind = D_005DFD28[work->unk8 - 1].unk4;
                    if (prevKind == 4) {
                        node->startFrame = D_0059B660[18].frame + D_005E1C85;
                    } else if (prevKind == 5) {
                        node->startFrame = D_0059B660[19].frame + D_005E1C85;
                    }
                }
                if (node->kind == 0x17 && D_005DFD28[work->unk8 - 1].unk4 == 5) {
                    node->startFrame = D_0059B660[19].frame + D_005E1C85;
                }
                D_005E1118++;
            }
            if (!D_0059B660[D_005DFD28[work->unk8].unk4].chain) {
                break;
            }
            work->unk8++;
        } while (work->unk8 < D_005DFD10[work->unk6 + 1]);
        work->unk5 = 2;
    case 2:
        if (D_005E1118 != 0) {
            node = &D_005E1188[D_005E1119];
            n = D_005E1119;
            do {
                next = node->next;
                node->func(n);
                n = next;
                if (n == 0xFF) {
                    break;
                }
                node = &D_005E1188[node->next];
            } while (1);
            work->unkA = 2;
            if (node->next != 0xFE) {
                break;
            }
            node->next = 0xFF;
        }
        limit = D_005DFD10[work->unk6 + 1];
        if (++work->unk8 < limit) {
            work->unk5 = 1;
            work->unkA = 3;
        } else {
            work->unkA = 4;
            anim = D_005E0F64;
            for (animNo = 0x24; animNo < 0x49; animNo++, anim++) {
                if (anim->fileNo != 0xFFFF) {
                    B3D_DelAnimation(animNo);
                    anim->fileNo = 0xFFFF;
                }
            }
        }
        break;
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0053FAD0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00544A00);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00545D80);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005480F8);

/* from ovl/sento/work/q0036/func_0054EDA8.c */
/* ses_EnshutsuSaiseChargeEnd: end of a charge action node: fades the background light back, waits for
 * the node's frames and its ADX voice, resets the units' motions/weapons, then frees the node. */
void func_0054EDA8(u8 no)
{
    u16 items[8];
    s16 kinds[8];
    B3dRGBA color;
    SesLightWork *light = &D_005E0D28;
    SesWazaInfo *info;
    SesActionNode *node;
    SentoActResult *result = actionResult;
    SesUnitEffect *effect;
    SesModelEntry *entry;
    B3dModel *model;
    u8 tech;
    u8 unit;
    s32 isAlly;
    s32 sceneNo;
    s16 se;
    s32 i;
    u8 slot;
    s32 num;
    u8 mode;
    u8 lastAlly;
    s32 side;
    SesActionNode *prev;

    node = &D_005E1188[no];
    tech = node->unk6;
    unit = node->unit;
    info = &SES_WAZA_INFO[tech];
    if (info->kind == 0xC || info->kind == 6) {
        if (!(light->flags & 0x10)) {
            color = SEB_GetBgLightColor();
            light->bgColor[0] = color.r;
            light->bgColor[1] = color.g;
            light->bgColor[2] = color.b;
            light->bgColor[3] = color.a;
            light->bgStep[0] = (light->bgTarget.r - light->bgColor[0]) / 10.0f;
            light->bgStep[1] = (light->bgTarget.g - light->bgColor[1]) / 10.0f;
            light->bgStep[2] = (light->bgTarget.b - light->bgColor[2]) / 10.0f;
            light->bgStep[3] = (light->bgTarget.a - light->bgColor[3]) / 10.0f;
            light->bgFrames = 10.0f;
            light->flags |= 0x10;
        }
    }
    if ((light->flags & 0x10) && light->bgFrames > 0.0f) {
        light->bgColor[0] += light->bgStep[0] * sesPlaySpeed;
        light->bgColor[1] += light->bgStep[1] * sesPlaySpeed;
        light->bgColor[2] += light->bgStep[2] * sesPlaySpeed;
        light->bgColor[3] += light->bgStep[3] * sesPlaySpeed;
        SEB_SetBgLightColor(light->bgColor[0], light->bgColor[1], light->bgColor[2],
                            light->bgColor[3]);
        light->bgFrames -= sesPlaySpeed;
    }
    if (light->bgEffect != 0xFF) {
        SEF_FuncDelete(light->bgEffect);
        light->bgEffect = 0xFF;
    }
    if (node->startFrame > 0.0f) {
        node->startFrame -= 1.0f;
        if (node->startFrame > 0.0f) {
            return;
        }
    }

    isAlly = unit < 6;
    if (unit >= 6 && tech >= 0x31) {
        sceneNo = D_00595DC0[tech - 0x31];
    } else {
        sceneNo = tech;
    }
    if (isAlly) {
        se = D_00595E90[sceneNo];
    } else {
        se = D_00595F70[sceneNo];
    }
    if (se != -1) {
        if (D_005E0EB8[0].id == se && D_005E0EB8[0].owner == unit) {
            if (SNDDRV_GetStat(D_005E0EB8[0].id) != 4 && SNDDRV_GetStat(D_005E0EB8[0].id) != 0) {
                return;
            }
            if (D_005E0EB8[0].id != D_005E0EB8[1].id) {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
            }
            D_005E0EB8[0].id = -1;
        } else if (D_005E0EB8[1].id == se && D_005E0EB8[1].owner == unit) {
            if (SNDDRV_GetStat(D_005E0EB8[1].id) != 4 && SNDDRV_GetStat(D_005E0EB8[1].id) != 0) {
                return;
            }
            if (D_005E0EB8[1].id != D_005E0EB8[0].id) {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
            }
            D_005E0EB8[1].id = -1;
        } else {
            PS2_SysError2("ses_EnshutsuSaiseChargeEnd:\n ADX End Check Error ( u:%d, se:%d )\n", unit, se);
        }
    }

    for (i = 0; i < 8; i++, result++) {
        if (result->chara[0] == unit) {
            break;
        }
    }

    if (info->kind < 0xC && (tech < 0x23 || tech > 0x24) && tech != 0x27) {
        if (isAlly) {
            for (slot = 0; slot < 6; slot++) {
                entry = &D_005DF058[slot];
                effect = &D_005DE7D8[slot];
                model = B3D_GetModel(SES_GetModelID(slot));
                if (entry->modelID == 0xFFFFFFFF) {
                    continue;
                }
                if (slot == unit) {
                    if ((model->unkE & 1) && ((light->flags & 1) || info->kind == 6)) {
                        i = 0;
                        num = SentoNaibu_GetSobiBuki(unit, items, (u16 *)kinds);
                        for (; i < num; i++) {
                            if (kinds[i] == 0 && SES_KakutoFileLoadCheck(items[i]) == 1) {
                                SEF_WeaponDispChange(unit, GLB_DATA->unk22FC[(s16)items[i]].unk20, 1, 0, 0);
                                break;
                            }
                        }
                        if (i == num) {
                            SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                        }
                    }
                    if (SentoNaibu_ChargeHangekiChk(tech) == 0 && tech != 8 && tech != 0xA && tech != 0xC &&
                        tech != 0xF && tech != 0x5B && !(D_005E1C78[unit] & 1)) {
                        func_0053C930(unit, 0, 1, 0xFF);
                        D_005E0EA8[unit] = 1;
                    }
                } else {
                    if (effect->flags & 1) {
                        effect->flags |= 0x80;
                    }
                    if (effect->flags & 2) {
                        effect->flags |= 0x80;
                    }
                    if (!(effect->flags & 2) && (effect->flags & 4)) {
                        effect->flags |= 0x80;
                    }
                }
            }
            for (slot = 6; slot < 11; slot++) {
                if (D_005E1C78[slot] & 0x81) {
                    continue;
                }
                if (B3D_GetModel(SES_GetModelID(slot))->unkE & 1) {
                    mode = D_005E0CE0[slot];
                    if (mode == 1) {
                        if (func_0053D8D8(slot) != 2) {
                            func_0053C930(slot, 9, 1, 0xFF);
                        } else {
                            func_0053C930(slot, 2, 1, 0xFF);
                        }
                    } else if (mode == 2) {
                        if (func_0053D8D8(slot) != 2) {
                            func_0053C930(slot, 0xC, 1, 0xFF);
                        } else {
                            func_0053C930(slot, 2, 1, 0xFF);
                        }
                    } else {
                        func_0053C930(slot, 0, 1, 0xFF);
                    }
                }
                effect = &D_005DE7D8[slot];
                if (effect->flags & 1) {
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    effect->flags |= 0x80;
                }
                if (!(effect->flags & 2) && (effect->flags & 4)) {
                    effect->flags |= 0x80;
                }
            }
        } else {
            for (slot = 6; slot < 11; slot++) {
                model = B3D_GetModel(SES_GetModelID(slot));
                effect = &D_005DE7D8[slot];
                if (D_005E1C78[slot] & 0x81) {
                    continue;
                }
                if (slot == unit) {
                    if ((model->unkE & 1) && ((light->flags & 1) || info->kind == 6) &&
                        func_0053D8D8(unit) != 2) {
                        i = 0;
                        num = SentoNaibu_GetSobiBuki(unit, items, (u16 *)kinds);
                        for (; i < num; i++) {
                            if (kinds[i] == 0 && SES_KakutoFileLoadCheck(items[i]) == 1) {
                                SEF_WeaponDispChange(unit, GLB_DATA->unk22FC[(s16)items[i]].unk20, 1, 0, 0);
                                break;
                            }
                        }
                        if (i == num) {
                            SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                        }
                    }
                    if (SentoNaibu_ChargeHangekiChk(tech) == 0 && tech != 8 && tech != 0xA && tech != 0xC &&
                        tech != 0xF && tech != 0x5B && !(D_005E1C78[unit] & 1)) {
                        func_0053C930(unit, 0, 1, 0xFF);
                        D_005E0EA8[unit] = 1;
                    }
                } else {
                    if (effect->flags & 1) {
                        effect->flags |= 0x80;
                    }
                    if (effect->flags & 2) {
                        effect->flags |= 0x80;
                    }
                    if (!(effect->flags & 2) && (effect->flags & 4)) {
                        effect->flags |= 0x80;
                    }
                }
            }
            for (slot = 0; slot < 6; slot++) {
                entry = &D_005DF058[slot];
                if (entry->modelID == 0xFFFFFFFF) {
                    continue;
                }
                if ((B3D_GetModel(SES_GetModelID(slot))->unkE & 1) && !(D_005E1C78[slot] & 0x81)) {
                    if (D_005E0CE0[slot] == 1) {
                        func_0053C930(slot, 9, 1, 0xFF);
                    } else if (D_005E0CE0[slot] == 2) {
                        func_0053C930(slot, 0xC, 1, 0xFF);
                    } else {
                        func_0053C930(slot, 0, 1, 0xFF);
                    }
                }
                effect = &D_005DE7D8[slot];
                if (effect->flags & 1) {
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    effect->flags |= 0x80;
                }
                if ((effect->flags & 4) && effect->effect[2] != 0xFF) {
                    effect->flags |= 0x80;
                }
            }
        }
    }

    lastAlly = 5;
    side = unit > lastAlly;
    if (tech == 0x23) {
        (&D_005E0CF0.unk0)[side] |= 1;
    } else if (tech == 0x24) {
        (&D_005E0CF0.unk0)[side] |= 2;
    } else if (tech == 0x27) {
        (&D_005E0CF0.unk0)[side] |= 4;
    }

    /* Return the node to the free list and unlink it from the active list. */
    D_005E1120[no] = D_005E111A;
    D_005E111A = no;
    if (D_005E1119 == no) {
        if ((u8)node->next != 0xFF) {
            D_005E1119 = node->next;
        } else {
            D_005E1119 = 0xFF;
        }
    } else {
        for (prev = &D_005E1188[D_005E1119];; prev = &D_005E1188[prev->next]) {
            if (prev->next == no) {
                prev->next = node->next;
                break;
            }
        }
    }
    D_005E1118--;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0054FAC0);

/* from ovl/sento/work/q0038/func_005528B0.c */
/* End of a fighting action node: waits for the node's frames and its ADX voice, resets the units'
 * motions and weapons, restores the background light, then frees the node. */
void func_005528B0(u8 no)
{
    u16 items[8];
    s16 kinds[8];
    SesActionNode *node;
    SentoActResult *result = actionResult;
    SesUnitEffect *effect;
    SesModelEntry *entry;
    u8 unit;
    s32 i;
    u8 slot;
    s32 num;
    u8 mode;
    SesActionNode *prev;

    node = &D_005E1188[no];
    unit = node->unit;
    if (node->startFrame > 0.0f) {
        node->startFrame -= 1.0f;
        if (node->startFrame > 0.0f) {
            return;
        }
    }

    if (D_005E0EB8[0].id >= 0xE3 && D_005E0EB8[0].id < 0xE8 && D_005E0EB8[0].owner == unit) {
        if (SNDDRV_GetStat(D_005E0EB8[0].id) != 4 && SNDDRV_GetStat(D_005E0EB8[0].id) != 0) {
            return;
        }
        if (D_005E0EB8[0].id != D_005E0EB8[1].id) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[0].id))));
        }
        D_005E0EB8[0].id = -1;
    } else if (D_005E0EB8[1].id >= 0xE3 && D_005E0EB8[1].id < 0xE8 && D_005E0EB8[1].owner == unit) {
        if (SNDDRV_GetStat(D_005E0EB8[1].id) != 4 && SNDDRV_GetStat(D_005E0EB8[1].id) != 0) {
            return;
        }
        if (D_005E0EB8[1].id != D_005E0EB8[0].id) {
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(SNDDRV_GetFileId(D_005E0EB8[1].id))));
        }
        D_005E0EB8[1].id = -1;
    }

    for (i = 0; i < 8; i++, result++) {
        if (result->chara[0] == unit) {
            break;
        }
    }

    if (unit < 6) {
        for (slot = 0; slot < 6; slot++) {
            entry = &D_005DF058[slot];
            effect = &D_005DE7D8[slot];
            if (entry->modelID == 0xFFFFFFFF) {
                continue;
            }
            if (slot == unit) {
                i = 0;
                num = SentoNaibu_GetSobiBuki(slot, items, (u16 *)kinds);
                for (; i < num; i++) {
                    if (kinds[i] == 0 && SES_KakutoFileLoadCheck(items[i]) == 1) {
                        SEF_WeaponDispChange(unit, GLB_DATA->unk22FC[(s16)items[i]].unk20, 1, 0, 0);
                        break;
                    }
                }
                if (i == num) {
                    SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                }
                func_0053C930(unit, 0, 1, 0xFF);
            } else {
                if (effect->flags & 1) {
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    effect->flags |= 0x80;
                }
                if (!(effect->flags & 2) && (effect->flags & 4)) {
                    effect->flags |= 0x80;
                }
            }
        }
        for (slot = 6; slot < 11; slot++) {
            if (D_005E1C78[slot] & 0x81) {
                continue;
            }
            if (B3D_GetModel(SES_GetModelID(slot))->unkE & 1) {
                mode = D_005E0CE0[slot];
                if (mode == 1) {
                    if (func_0053D8D8(slot) != 2) {
                        func_0053C930(slot, 9, 1, 0xFF);
                    } else {
                        func_0053C930(slot, 2, 1, 0xFF);
                    }
                } else if (mode == 2) {
                    if (func_0053D8D8(slot) != 2) {
                        func_0053C930(slot, 0xC, 1, 0xFF);
                    } else {
                        func_0053C930(slot, 2, 1, 0xFF);
                    }
                } else {
                    func_0053C930(slot, 0, 1, 0xFF);
                }
            }
        }
    } else {
        for (slot = 6; slot < 11; slot++) {
            effect = &D_005DE7D8[slot];
            if (D_005E1C78[slot] & 0x81) {
                continue;
            }
            if (slot == unit) {
                if (func_0053D8D8(slot) != 2) {
                    i = 0;
                    num = SentoNaibu_GetSobiBuki(slot, items, (u16 *)kinds);
                    for (; i < num; i++) {
                        if (kinds[i] == 0 && SES_KakutoFileLoadCheck(items[i]) == 1) {
                            SEF_WeaponDispChange(unit, GLB_DATA->unk22FC[(s16)items[i]].unk20, 1, 0, 0);
                            break;
                        }
                    }
                    if (i == num) {
                        SEF_WeaponDispChange(unit, 0xFFFF, 1, 0, 0);
                    }
                }
                func_0053C930(unit, 0, 1, 0xFF);
            } else {
                if (effect->flags & 1) {
                    effect->flags |= 0x80;
                }
                if (effect->flags & 2) {
                    effect->flags |= 0x80;
                }
                if (!(effect->flags & 2) && (effect->flags & 4)) {
                    effect->flags |= 0x80;
                }
            }
        }
        for (slot = 0; slot < 6; slot++) {
            entry = &D_005DF058[slot];
            if (entry->modelID == 0xFFFFFFFF) {
                continue;
            }
            if ((B3D_GetModel(SES_GetModelID(slot))->unkE & 1) && !(D_005E1C78[slot] & 0x81)) {
                if (D_005E0CE0[slot] == 1) {
                    func_0053C930(slot, 9, 1, 0xFF);
                } else if (D_005E0CE0[slot] == 2) {
                    func_0053C930(slot, 0xC, 1, 0xFF);
                } else {
                    func_0053C930(slot, 0, 1, 0xFF);
                }
            }
        }
    }
    SEB_ResetBgLightColor();

    /* Return the node to the free list and unlink it from the active list. */
    D_005E1120[no] = D_005E111A;
    D_005E111A = no;
    if (D_005E1119 == no) {
        if (node->next != 0xFF) {
            D_005E1119 = node->next;
        } else {
            D_005E1119 = 0xFF;
        }
    } else {
        prev = &D_005E1188[D_005E1119];
        while (1) {
            if (prev->next == no) {
                prev->next = node->next;
                break;
            }
            prev = &D_005E1188[prev->next];
        }
    }
    D_005E1118--;
}

/* from ovl/sento/work/n055/func_00553040.c */
/* Registers the effects of a unit's equipped parts and of its MS; unlocks the effect data file when none were registered. */
void func_00553040(u8 no, u8 kind, u8 arg)
{
    GlbRec1DA8 *ms;
    GlbRec1BAE8 *teki;
    SefPartEffect *effect;
    s32 registered;
    s32 special;
    s32 i;
    s32 j;
    s32 next;
    u8 *parts;
    u8 *tekiParts;
    u16 part;

    special = 0;
    registered = 0;
    if (no < 6) {
        ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0];
        parts = (u8 *)&ms->unk52[6];
        /* the part index doubles as the effect counter; next keeps the slot */
        for (i = 0; i < 4; i = next) {
            next = i + 1;
            if (*(u16 *)(parts + (i << 1)) != 0xFFFF) {
                part = *(u16 *)(parts + (i << 1));
                if ((u16)(part - 0x16B) <= 8) {
                    special = 1;
                }
                for (i = 0; i < D_0059CA50[part - 0x15F].count; i++) {
                    registered = 1;
                    SEF_FuncRgst(kind, no, no, part, i, arg, 1);
                }
            }
        }
        effect = &D_0059C958[ms->unk52[0]];
        for (j = 0; j < effect->count; j++) {
            if (special != 1 || ((effect->mask >> j) & 1) == 0) {
                SEF_FuncRgst(kind, no, no, ms->unk52[0], j, arg, 1);
                registered = 1;
            }
        }
    } else {
        teki = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2];
        if (func_0053D8D8(no) == 0) {
            tekiParts = (u8 *)&teki->unk3A[6];
            for (i = 0; i < 4; i = next) {
                next = i + 1;
                if (*(u16 *)(tekiParts + (i << 1)) != 0xFFFF) {
                    part = *(u16 *)(tekiParts + (i << 1));
                    if ((u16)(part - 0x16B) <= 8) {
                        special = 1;
                    }
                    for (i = 0; i < D_0059CA50[part - 0x15F].count; i++) {
                        registered = 1;
                        SEF_FuncRgst(kind, no, no, part, i, arg, 1);
                    }
                }
            }
            effect = &D_0059C958[teki->unk3A[0]];
            for (j = 0; j < effect->count; j++) {
                if (special != 1 || ((effect->mask >> j) & 1) == 0) {
                    SEF_FuncRgst(kind, no, no, teki->unk3A[0], j, arg, 1);
                    registered = 1;
                }
            }
        } else {
            effect = &D_0059C790[teki->unk3A[0]];
            for (j = 0; j < effect->count; j++) {
                SEF_FuncRgst(kind, no, no, teki->unk3A[0], j, arg, 1);
            }
        }
    }
    if (registered == 0) {
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x4162)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x4162)));
    }
}

/* from ovl/sento/work/n056/func_00553460.c */
/* Returns 1 if the enemy unit's machine (unit numbers 6 and up) is of a special kind; kinds 0x126/0x128 count only when kind == 0. */
s32 func_00553460(u8 unit, u8 kind)
{
    if (unit < 6) {
        return 0;
    }
    switch (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2].unk3A[0]) {
    case 0x125:
    case 0x127:
    case 0x129:
    case 0x12A:
    case 0x12B:
    case 0x12C:
    case 0x12D:
    case 0x12E:
    case 0x13B:
    case 0x13C:
    case 0x13D:
    case 0x13E:
    case 0x13F:
    case 0x140:
    case 0x141:
    case 0x142:
    case 0x14D:
    case 0x14E:
    case 0x14F:
    case 0x150:
    case 0x151:
    case 0x152:
    case 0x153:
    case 0x154:
    case 0x155:
    case 0x158:
    case 0x159:
    case 0x15A:
    case 0x15B:
    case 0x15C:
    case 0x15D:
    case 0x15E:
        return 1;
    case 0x126:
    case 0x128:
        return kind == 0;
    default:
        return 0;
    }
}

/* from ovl/sento/work/n056/func_00553510.c */
/* Returns the address of entry index of a packed file (offset table starts at word 3). */
B3dChunkHeader *func_00553510(void *pack, s32 index)
{
    return (B3dChunkHeader *)((u8 *)pack + ((s32 *)pack)[index + 3]);
}

/* from ovl/sento/work/n056/EVENT_funcS.c */
/* Battle event command handler: runs event script command cmd with its arguments and starts a wait task for commands that take time. */
void EVENT_funcS(s32 cmd, s32 *args, s32 argc)
{
    switch (cmd) {
    case 0x41: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        slot = func_00553A28();
        task = SYS_RgstTask(func_005539B8, 0x20, 0xFF);
        gEvtFuncInfo[slot].state = 1;
        gEvtFuncInfo[slot].unk0 = (s32)task;
        work = (EvfTaskWork *)task->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x42:
        SENTO_EVT_SYS->mapNo = args[0];
        SENTO_EVT_SYS->unk25AE = args[2];
        SENTO_EVT_SYS->unk25B0 = 2;
        SENTO_EVT_SYS->unk2870 = args[1];
        SENTO_EVT_SYS->unk25AF = 1;
        break;
    case 0x17:
        if (args[1] != -1) {
            SENTO_EVT_SYS->bgm[args[0]] = args[1];
        }
        SNDDRV_StartSound(SENTO_EVT_SYS->bgm[args[0]]);
        if (args[3] == 0) {
            SNDDRV_SetVolume(args[1], args[2]);
        } else {
            EvfTaskWork *work;

            SNDDRV_SetVolume(args[1], 0);
            work = (EvfTaskWork *)SYS_RgstTask(func_00553A60, 0x20, 0xFF)->state;
            work->unk0 = 0x17;
            work->slot = 0;
            work->unk8 = args[1];
            work->unkC = args[2];
            work->unk10 = args[3];
            work->unk14 = 0;
        }
        break;
    case 0x18:
        if (args[1] == 0) {
            SNDDRV_StopSound(SENTO_EVT_SYS->bgm[args[0]]);
        } else {
            EvfTaskWork *work;

            work = (EvfTaskWork *)SYS_RgstTask(func_00553AE0, 0x20, 0xFF)->state;
            work->unk0 = 0x18;
            work->slot = 0;
            work->unk8 = SENTO_EVT_SYS->bgm[args[0]];
            work->unkC = args[1];
            work->unk10 = SNDDRV_GetVolume(SENTO_EVT_SYS->bgm[args[0]]);
        }
        break;
    case 0x60: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;
        s32 bgm;

        printf("WAIT_BGM: %d\n", args[0]);
        bgm = SENTO_EVT_SYS->bgm[args[0]];
        if (SNDDRV_GetStat(bgm) != 4) {
            slot = func_00553A28();
            task = SYS_RgstTask(func_00553B68, 0x20, 0xFF);
            gEvtFuncInfo[slot].state = 1;
            gEvtFuncInfo[slot].unk0 = (s32)task;
            work = (EvfTaskWork *)task->state;
            work->unk0 = cmd;
            work->slot = slot;
            work->unk8 = bgm;
        }
        break;
    }
    case 0x33:
        SENTO_EVT_SYS->enemyTarget[args[0]] = 1;
        break;
    case 0x34:
        SENTO_EVT_SYS->enemyTarget[args[0]] = 0;
        break;
    case 0x6F: {
        GlbRec12F60 *teki;
        GlbRec1BAE8 *ms;
        u32 i;
        u16 enemy;
        s32 tp;

        for (i = 0; i < 5; i++) {
            teki = &GLB_DATA->unk12F60[i];
            if (teki->unk0 != 0xFFFF) {
                enemy = GLB_DATA->unk12FB0[teki->unk0].unk2;
                if (enemy == args[0]) {
                    ms = &GLB_DATA->unk1BAE8[enemy];
                    tp = ms->unk14;
                    EvtSetHensu((u16)args[1], (teki->unk4 * 100 + tp - 1) / tp);
                    break;
                }
            }
        }
        break;
    }
    case 0x70:
        Sento_SkipWinPose();
        break;
    case 0x6E: {
        u32 i;
        u8 member;

        EvtSetHensu((u16)args[1], 0);
        for (i = 0; i < 6; i++) {
            member = GLB_DATA->unkB89[i];
            if (member != 0xFF && GLB_DATA->unkB90[member].unk0 == args[0]) {
                EvtSetHensu((u16)args[1], 1);
                break;
            }
        }
        break;
    }
    case 0x7C: {
        GlbRec12F60 *teki;
        u32 i;

        EvtSetHensu((u16)args[1], 0);
        for (i = 0; i < 5; i++) {
            teki = &GLB_DATA->unk12F60[i];
            if (teki->unk0 != 0xFFFF && GLB_DATA->unk12FB0[teki->unk0].unk2 == args[0]) {
                EvtSetHensu((u16)args[1], 1);
                break;
            }
        }
        break;
    }
    case 0x7D:
        EvtSetHensu((u16)args[1], GLB_DATA->unk1880[args[0]].unkE);
        break;
    }
}

/* from ovl/sento/work/n056/func_005539B8.c */
/* Event task: shows the message until it is closed, then frees its event slot and ends. */
void func_005539B8(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (EVMF_SetMsg(work->unk8) == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/sento/work/n056/func_00553A28.c */
/* Returns the first free event function slot (0 if all are used). */
s32 func_00553A28(void)
{
    s32 i;

    for (i = 0; i < 18; i++) {
        if (gEvtFuncInfo[i].state == 0) {
            return i;
        }
    }
    return 0;
}

/* from ovl/sento/work/n056/func_00553A60.c */
/* Event task: fades the BGM volume in over unk10 frames, then sets the final volume and ends. */
void func_00553A60(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 volume;

    if (work->unk14 < work->unk10) {
        volume = work->slot * work->unk14 / work->unk8;
        work->unk14++;
    } else {
        volume = work->unkC;
        SYS_DelTask(task);
    }
    SNDDRV_SetVolume(work->unk8, volume);
}

/* from ovl/sento/work/n056/func_00553AE0.c */
/* Event task: fades the BGM out over unkC frames from volume unk10, then stops it and ends. */
void func_00553AE0(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;

    if (work->unkC > work->slot) {
        SNDDRV_SetVolume(work->unk8, work->unk10 - work->unk10 * work->slot / work->unkC);
        work->slot++;
    } else {
        SNDDRV_StopSound(work->unk8);
        SYS_DelTask(task);
    }
}

/* from ovl/sento/work/n056/func_00553B68.c */
/* Event task: waits until the BGM is playing (state 4) or stopped, then frees its event slot and ends. */
void func_00553B68(Task *task)
{
    EvfTaskWork *work = (EvfTaskWork *)task->state;
    s32 stat = SNDDRV_GetStat(work->unk8);

    if (stat == 4 || stat == 0) {
        gEvtFuncInfo[work->slot].unk0 = 0;
        gEvtFuncInfo[work->slot].state = 2;
        SYS_DelTask(task);
    }
}

/* from ovl/sento/work/n057/EVMF_InitMsg.c */
/* Starts loading event message file msgNo (if any) and resets the message system and window state; 0 if the read could not be queued. */
s32 EVMF_InitMsg(s32 msgNo)
{
    s32 i;
    u32 j;

    D_0059CAD0[0] = msgNo;
    D_0059CAD8[1] = -1;
    D_0059CAD8[0] = -1;
    if (msgNo >= 0) {
        D_0059CAD8[0] = _DISC_RegistReadFile(msgNo, 4, (u32)D_005E1CB0);
        if (D_0059CAD8[0] < 0) {
            return 0;
        }
    }
    MSF_Init();
    D_005E1C94 = 0;
    for (i = 0; i < 1; i++) {
        D_005E1C98[i] = D_005E1CA0[i] = 0;
    }
    for (j = 0; j < 8; j++) {
        D_005EC0B0[j] = 0;
    }
    return 1;
}

/* from ovl/sento/work/n057/EVMF_InitNpcMsg.c */
/* Starts loading NPC message file msgNo (if any); 0 if the read could not be queued. */
s32 EVMF_InitNpcMsg(s32 msgNo)
{
    D_0059CAD0[1] = msgNo;
    D_0059CAD8[1] = -1;
    if (msgNo >= 0) {
        D_0059CAD8[1] = _DISC_RegistReadFile(msgNo, 4, (u32)D_005E5CB0);
        if (D_0059CAD8[1] < 0) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/sento/work/n057/EVMF_IsUseMsg.c */
/* Waits for the message files to load, then unpacks the system messages and creates the message window and form; 0 while still loading. */
s32 EVMF_IsUseMsg(void)
{
    s32 i;
    s32 id;
    s32 handle;
    u8 *sysFile;

    for (i = 0; i < 2; i++) {
        if (D_0059CAD8[i] >= 0) {
            if (DISC_ReadEndChk(D_0059CAD8[i]) != 1) {
                return 0;
            }
            D_0059CAD8[i] = -1;
        }
    }
    handle = FIFO_GetMemory(0xCB21, D_0059CAE8.size);
    FIFO_LockMemory(handle);
    sysFile = FIFO_GetAddress(handle);
    PS_DecSlide(sysFile, &D_0059CAE8);
    D_0059CDC4 = func_005557F8((MrgArchive *)sysFile, 0);
    D_0059D018[1] = func_005557F8((MrgArchive *)sysFile, 1);
    D_0059D018[7] = func_005557F8((MrgArchive *)sysFile, 2);
    for (id = 0; id < 1; id++) {
        if (MSF_MsgCreate(id, 0, D_0059D170, 0) < 0) {
            continue;
        }
        MSF_MsgSetInsertCallBack(id, func_00554C18);
        MSF_MsgSetSelectCallBack(id, func_00554DB0);
        MSF_MsgSetPakCallBack(id, func_00554DD0);
        MSF_MsgSetAnimCallBack_Wnd(id, EVMF_MsgAnimCallBack);
        MSF_MsgSetAnimCallBack_Pgcur(id, EVMF_MsgAnimCallBack_Pgcur);
        MSF_MsgSetAnimCallBack_Edcur(id, EVMF_MsgAnimCallBack_Edcur);
        MSF_MsgSetSpkColor(id, D_005CC6D8);
        MSF_MsgSetRegion(id, 8, 0x10, 0x1F0, 0x1A0);
        MSF_MsgSetRegionFlag(id, D_0059D190[1]);
        MSF_MsgAdd(id, func_005557F8((MrgArchive *)D_0059D1B8, 0), 1);
        if (D_0059CAD0[0] >= 0) {
            MSF_MsgAdd(id, func_005557F8((MrgArchive *)D_005E1CB0, 0), 1);
        }
        if (D_0059CAD0[1] >= 0) {
            MSF_MsgAdd(id, func_005557F8((MrgArchive *)D_005E5CB0, 0), 1);
        }
    }
    MSF_SetupForm(D_005EC3E0, D_0059CFA8, D_005EC378, 3, 0, 0x120, 1, 1);
    FIFO_UnLockMemory(handle);
    FIFO_FreeMemory(handle);
    return 1;
}

/* from ovl/sento/work/n057/EVMF_ResetMsg.c */
/* Swaps the current window's message file for msgNo (event or NPC file): first call queues the read, a later call adds it once loaded; 0 when done. */
s32 EVMF_ResetMsg(s32 msgNo, s32 isNpc)
{
    u8 *file;
    s16 state;

    if (isNpc) {
        file = D_005E5CB0;
    } else {
        file = D_005E1CB0;
    }
    state = D_005E1C98[D_005E1C94];
    switch (state) {
    case 0:
        if (msgNo < 0) {
            return 0;
        }
        MSF_MsgAdd(D_005E1C94, func_005557F8((MrgArchive *)file, 0), 0);
        D_005E1C90 = _DISC_RegistReadFile(msgNo, 4, (u32)file);
        if (D_005E1C90 >= 0) {
            D_005E1C98[D_005E1C94]++;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(D_005E1C90) != state) {
            return 1;
        }
        MSF_MsgAdd(D_005E1C94, func_005557F8((MrgArchive *)file, 0), 1);
        D_005E1C98[D_005E1C94] = 0;
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/n057/EVMF_ExitMsg.c */
/* Removes the message form and shuts the message system down. */
s32 EVMF_ExitMsg(void)
{
    MSF_RemoveForm(D_005EC3E0);
    MSF_Exit();
    return 1;
}

/* from ovl/sento/work/n057/EVMF_GetMsgAddr.c */
/* Returns the first message of the event message file; *sysMsg (if given) gets the first system message. */
void *EVMF_GetMsgAddr(void **sysMsg)
{
    if (sysMsg != NULL) {
        *sysMsg = func_005557F8((MrgArchive *)D_0059D1B8, 0);
    }
    return func_005557F8((MrgArchive *)D_005E1CB0, 0);
}

/* from ovl/sento/work/n057/EVMF_GetNpcInfo.c */
/* Returns the NPC table of the event message file (NULL if the file has none); *count gets its number of 20-byte entries. */
void *EVMF_GetNpcInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_005E1CB0;
    u32 start;
    u32 end;

    if (archive->count < 3) {
        return NULL;
    }
    start = archive->offsets[2];
    end = archive->offsets[3];
    if (archive->count < 4) {
        end = archive->unk4;
    }
    end -= start;
    if (count != NULL) {
        *count = end / 20;
    }
    return D_005E1CB0 + start;
}

/* from ovl/sento/work/n057/EVMF_GetItemBoxInfo.c */
/* Returns the item box table of the event message file (NULL if the file has none); *count gets its number of 12-byte entries. */
void *EVMF_GetItemBoxInfo(u32 *count)
{
    MrgArchive *archive = (MrgArchive *)D_005E1CB0;
    u32 start;
    u32 end;

    if (archive->count < 4) {
        return NULL;
    }
    start = archive->offsets[3];
    end = archive->offsets[4];
    if (archive->count < 5) {
        end = archive->unk4;
    }
    end -= start;
    if (count != NULL) {
        *count = end / 12;
    }
    return D_005E1CB0 + start;
}

/* from ovl/sento/work/n058/EVMF_SetCharMsg.c */
/* Event step: shows message msgNo spoken by a character, optionally lip-syncing pak animation pakNo; returns 0 when done, 1 while busy. */
s32 EVMF_SetCharMsg(s32 pakNo, s32 msgNo, s32 fadeIn, s32 autoWait)
{
    s16 state = D_005E1CA0[D_005E1C94];
    s32 status;
    s32 pos;
    s32 flagOn;
    s32 waitKey;
    f32 speed;
    f32 fade;
    EvmfMsgTable *table;
    u8 *pakData;
    s32 index;

    switch (state) {
    case 0:
        if (fadeIn) {
            pos = -1;
            D_0059CADC = -1;
            speed = 0.0f;
            fade = 0.05f;
            flagOn = 1;
        } else if (autoWait) {
            D_0059CADC = autoWait;
            fade = 0.0f;
            speed = EVMA_msg_speed[*(u8 *)0x01FFF573];
            flagOn = 0;
            pos = -1;
        } else {
            fade = 0.0f;
            D_0059CADC = 0;
            flagOn = 1;
            speed = fade;
            pos = 9;
        }
        waitKey = 0;
        if (autoWait) {
            waitKey = 1;
        }
        func_00554920(flagOn, waitKey, 20, speed, fade);
        func_00554A70(msgNo, pos, 0);
        MSF_MsgOn(D_005E1C94, msgNo);
        D_005E1CA4 = pakNo;
        if (pakNo >= 0 && autoWait) {
            table = NULL;
            pakData = NULL;
            func_00554B58(msgNo, &table);
            if (table != NULL) {
                index = FSF_BSearchSJ_asm(msgNo, (u8 *)table + (table->count * table->keySize + 8), table->count);
                pakData = (u8 *)table + ((u16 *)table->data)[index];
            }
            D_005E1CA8 = pakData;
            EVPF_PakStart(pakNo, pakData, -1);
            D_0059CAE0 = 0;
            D_0059CAE2 = 1;
            EVPF_PakPause(1);
        }
        D_005E1CA0[D_005E1C94]++;
        break;
    case 1:
        status = MSF_MsgGetStatus(D_005E1C94);
        if (D_005E1CA4 >= 0) {
            if (D_0059CADC != 0 && D_0059CAE2 != 0 && D_0059CAE0 != 0) {
                EVPF_PakPause(0);
            }
            if (D_005E1CA4 >= 0 && (u32)(status - 1) < 2) {
                if (status == 2 || (u32)(MSF_MsgGeBusy(D_005E1C94) - 1) < 2) {
                    if (EVPF_PakQuery() == 1) {
                        EVPF_PakStop(0);
                        D_005E1CA0[D_005E1C94]++;
                    }
                }
                break;
            }
        }
        if (status == 0) {
            EVPF_PakStop(0);
            D_0059CADC = -1;
            D_005E1CA0[D_005E1C94] = 0;
            return 0;
        }
        break;
    case 2:
        status = MSF_MsgGetStatus(D_005E1C94);
        if ((u32)(status - 1) < 2) {
            if (status == state) {
                D_005E1CA4 = -1;
                goto done;
            }
            if ((u32)(MSF_MsgGeBusy(D_005E1C94) - 1) < 2) {
                break;
            }
        }
        EVPF_PakStart(D_005E1CA4, D_005E1CA8, -1);
        D_0059CAE2 = 1;
        D_0059CAE0 = 0;
        EVPF_PakPause(0);
    done:
        D_005E1CA0[D_005E1C94]--;
        break;
    }
    return 1;
}

/* from ovl/sento/work/n058/EVMF_SetMsg.c */
/* Event step: opens message msgNo at the configured text speed, then waits until it is closed; returns 0 when done, 1 while busy. */
s32 EVMF_SetMsg(s32 msgNo)
{
    switch (D_005E1CA0[D_005E1C94]) {
    case 0:
        D_0059CADC = -1;
        func_00554920(0, 1, 20, EVMA_msg_speed[*(u8 *)0x01FFF573], 0.0f);
        func_00554A70(msgNo, -1, 1);
        MSF_MsgOn(D_005E1C94, msgNo);
        D_005E1CA0[D_005E1C94]++;
        break;
    case 1:
        if (MSF_MsgGetStatus(D_005E1C94) == 0) {
            D_0059CADC = -1;
            D_005E1CA0[D_005E1C94] = 0;
            return 0;
        }
        break;
    }
    return 1;
}

/* from ovl/sento/work/n058/EVMF_DelMsg.c */
/* Closes the event message window (requesting the close animation when animate is set) and resets its state. */
void EVMF_DelMsg(s32 animate)
{
    MSF_MsgSetFlag(D_005E1C94, 0x10000, animate == 0);
    if (animate) {
        MSF_MsgReqOff(D_005E1C94);
    }
    D_005E1CA0[D_005E1C94] = 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", EVMF_SetInsVal);

/* from ovl/sento/work/n058/EVMF_GetInsVal.c */
/* Returns message insert slot idx (0-7), or -1 if idx is out of range. */
s32 EVMF_GetInsVal(u32 idx)
{
    if (idx >= 8) {
        return -1;
    }
    return D_005EC0B0[idx];
}

/* from ovl/sento/work/n058/EVMF_SetPriority.c */
/* Sets the draw priority of the event message window. */
void EVMF_SetPriority(s32 priority)
{
    MSF_MsgSetPriority(D_005E1C94, priority);
}

/* from ovl/sento/work/n058/EVMF_SetPageCursor.c */
/* Turns the page cursor flags of the event message window on or off. */
void EVMF_SetPageCursor(s32 on)
{
    MSF_MsgSetFlag(D_005E1C94, 0x600000, on);
}

/* from ovl/sento/work/n058/EVMF_SetCamera.c */
/* Sets the camera used by the event message window. */
void EVMF_SetCamera(s32 camera)
{
    MSF_MsgSetCamera(D_005E1C94, camera);
}

/* from ovl/sento/work/port/EVMF_GetCamera.c */
s32 EVMF_GetCamera(void)
{
    return MSF_MsgGetCamera(D_005E1C94);
}

/* from ovl/sento/work/n059/EVMF_SetTrigger.c */
/* Sets whether the event message waits for a button trigger (and whether it auto-advances) and assigns the trigger table. */
void EVMF_SetTrigger(s32 useTrigger, s32 waitKey)
{
    if (waitKey) {
        MSF_MsgSetFlag(D_005E1C94, 0x800, 0);
        D_0059DDD8[1] = 0xFFFFFFFF;
    } else {
        D_0059DDD8[1] = 0;
    }
    MSF_MsgSetFlag(D_005E1C94, 0x20000000, useTrigger ? waitKey : 1);
    MSF_MsgTriggerAssign(D_005E1C94, D_0059DDD8);
}

/* from ovl/sento/work/n059/EVMF_SetWndPos.c */
/* Selects the event message window position (region flag) from the position table. */
void EVMF_SetWndPos(s32 pos)
{
    MSF_MsgSetRegionFlag(D_005E1C94, D_0059D190[pos]);
}

/* from ovl/sento/work/port/EVMF_SetInsWord.c */
/* Removes the fade task and its resources. */
void EVMF_SetInsWord(void)
{
    EVMF_SetInsVal();
}

/* from ovl/sento/work/port/func_00554920.c */
void func_00554920(s32 flagOn, s32 waitKey, s32 offset, f32 speed, f32 fade)
{
    s32 autoOn = 0;

    MSF_MsgSetSpeed(D_005E1C94, speed);
    MSF_MsgSetFade(D_005E1C94, 1, fade);
    MSF_MsgSetFade(D_005E1C94, 0, fade);
    MSF_MsgSetFlag(D_005E1C94, 0xC0100C00, flagOn);
    if (MSF_MsgGetTrigger(D_005E1C94, 1) == 0) {
        MSF_MsgSetFlag(D_005E1C94, 0x800, 1);
    }
    MSF_MsgSetFlag(D_005E1C94, 0x20000000, waitKey);
    MSF_MsgSetFlag(D_005E1C94, 0x2000, waitKey == 0);
    if (fade != 0.0f) {
        MSF_MsgSetFlag(D_005E1C94, 0x20000000, 0);
        autoOn = 1;
    }
    MSF_MsgTriggerAutoOn(D_005E1C94, 3, autoOn);
    MSF_MsgSetOffset(D_005E1C94, -1, -1, -1, offset);
    MSF_MsgSetSpaceSize(D_005E1C94, 6, 12);
    MSF_MsgSetFlag(D_005E1C94, 0x10000, 0);
}

/* from ovl/sento/work/n059/func_00554A70.c */
/* Sets the message window position for message code: pos < 0 looks it up in the message file's position table (default 1, or 7 when alt). */
void func_00554A70(s32 code, s32 pos, s32 alt)
{
    MrgArchive *file = func_00554B58(code, NULL);
    EvmfMsgTable *table;
    u8 *posTable;
    s32 index;

    if (file != NULL) {
        table = func_005557F8(file, 0);
        posTable = func_005557F8(file, 1);
        if (pos < 0) {
            index = FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count);
            if (index >= 0) {
                pos = posTable[index];
            } else {
                pos = 0xFF;
            }
            if (pos == 0xFF) {
                pos = alt ? 7 : 1;
            }
        }
        MSF_MsgSetRegionFlag(D_005E1C94, D_0059D190[pos]);
    }
}

/* from ovl/sento/work/n059/func_00554B58.c */
/* Finds which of the three loaded message files has message code in its key table; returns the file (0 if none) and optionally its key table. */
MrgArchive *func_00554B58(s32 code, EvmfMsgTable **outTable)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        MrgArchive *file = D_0059DE00[i];
        EvmfMsgTable *table = func_005557F8(file, 0);

        if (table != NULL && FSF_BSearchSJ_asm(code, (u8 *)table + (table->count * table->keySize + 8), table->count) >= 0) {
            if (outTable != NULL) {
                *outTable = table;
            }
            return file;
        }
    }
    return 0;
}

/* from ovl/sento/work/n059/func_00554C18.c */
/* Event insert-value lookup: returns in *out the save-data record that insert value idx selects for the given kind (0 = pointer to data, 1 = pointer to the raw value, -1 = unknown kind). */
s32 func_00554C18(s32 arg0, s32 arg1, u32 kind, s32 idx, void **out)
{
    switch (kind) {
    case 0:
        *out = &GLB_DATA->unk1880[0];
        return 0;
    case 1:
    case 8:
    case 32:
        *out = &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[D_005EC0B0[idx]]].unk0];
        return 0;
    case 2:
    case 5:
    case 6:
    case 39:
    case 40:
    case 41:
    case 42:
    case 43:
        *out = &GLB_DATA->unk1880[D_005EC0B0[idx]];
        return 0;
    case 12:
    case 13:
    case 14:
    case 15:
    case 25:
    case 38:
        *out = &GLB_DATA->unk22FC[D_005EC0B0[idx]];
        return 0;
    case 26:
    case 33:
        *out = &GLB_DATA->unk116D8[D_005EC0B0[idx]];
        return 0;
    case 34:
        *out = &GLB_DATA->unk12024[D_005EC0B0[idx]];
        return 0;
    case 16:
        *out = &GLB_DATA->unk1BAE8[D_005EC0B0[idx]];
        return 0;
    case 17:
    case 18:
        *out = &D_005EC0B0[idx];
        return 1;
    default:
        return -1;
    }
}

/* from ovl/sento/work/n059/func_00554DB0.c */
/* Event command: stores value in event variable 7. */
void func_00554DB0(s32 arg0, s32 arg1, s32 value)
{
    EvtSetHensu(7, value);
}

/* from ovl/sento/work/n059/func_00554DD0.c */
/* Event command: pauses (value != 0) or resumes the event pack playback and records the pause state. */
void func_00554DD0(s32 arg0, s32 arg1, s32 pause)
{
    if (pause) {
        EVPF_PakPause(0);
        D_0059CAE2 = 1;
    } else {
        EVPF_PakPause(1);
        D_0059CAE2 = 0;
    }
}

/* from ovl/sento/work/n060/EVMF_MsgAnimCallBack.c */
/* Message animation callback of the event message window: runs the frame open/close animation, then lays out and fades the frame parts. */
s16 EVMF_MsgAnimCallBack(s32 msg, s32 mode, s32 result)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    f32 x;
    f32 y;
    s32 alpha;
    s32 i;
    s32 j;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (D_0059CADC == 0) {
        result = func_00555278(ctx, mode);
        D_0059CAE0 = result;
        return result;
    }
    anim = &ctx->anim;
    form = anim->form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (anim->fade != 0.0f) {
            for (j = 0; j < 4; j++) {
                elem->colors[j] = D_0059DE10[j];
            }
            elem++;
            for (i = 1; i < form->count; i++, elem++) {
                for (j = 0; j < 4; j++) {
                    elem->colors[j].a = 0;
                }
            }
        }
        break;
    case 1:
        x = elem->unkC;
        y = elem->unk10;
        elem++;
        for (i = 1; i < form->count; i++, elem++) {
            if (i == 1 || i == 2) {
                elem->unkC = x;
            }
            if (i == 3 || i == 4) {
                elem->unk10 = y - 4.0f;
            }
            if (i == 2) {
                elem->y = (y - 2.0f) + form->height;
            }
            if (i == 4) {
                elem->x = (x - 2.0f) + form->width;
            }
            if (i == 5 || i == 6) {
                elem->unkC = x - 4.0f;
            }
            if (i == 7 || i == 8) {
                elem->unk10 = y - 8.0f;
            }
            if (i == 6) {
                elem->y = (y - 4.0f) + form->height;
            }
            if (i == 8) {
                elem->x = (x - 4.0f) + form->width;
            }
            if (i == 10 || i == 12) {
                elem->x = (x - 32.0f) + form->width - 1.0f;
            }
            if (i == 11 || i == 12) {
                elem->y = (y - 32.0f) + form->height - 1.0f;
            }
            MSF_Update2D(elem, 0x80000000);
            alpha = form->parts[i].alpha * (1.0f - anim->fade * 0.5f);
            for (j = 0; j < 4; j++) {
                elem->colors[j].a = alpha;
            }
        }
        break;
    case 2:
        elem++;
        for (i = 1; i < form->count; i++, elem++) {
            alpha = elem->colors[0].a;
            alpha -= 0x30;
            if (alpha < 0) {
                alpha = 0;
            }
            for (j = 0; j < 4; j++) {
                elem->colors[j].a = alpha;
            }
        }
        break;
    }
    D_0059CAE0 = result;
    return result;
}

/* from ovl/sento/work/n060/func_00555278.c */
/* Animation of the event message window frame: fade in (mode 0/1) or fade out (mode 2); returns 1 while still busy. */
s32 func_00555278(MsfMsgContext *ctx, s32 mode)
{
    MsfMsgAnim *anim;
    MsfForm *form;
    MsfFormElem *elem;
    s32 busy;
    s32 alpha;
    s32 i;
    s32 j;

    anim = &ctx->anim;
    form = (MsfForm *)D_005EC3E0;
    busy = 1;
    anim->form = form;
    elem = form->elems;
    switch (mode) {
    case 0:
        if (ctx->flags & 0x2000000) {
            func_00555590(ctx, 1, 1);
            anim->fade = 0.0f;
            break;
        }
        if (MSM_AttrForm(form, 1)) {
            MSF_UpdateForm(anim->form, 0x10000000);
        }
        anim->fade = 1.0f;
        func_00555590(ctx, 1, 1);
        for (i = 0; i < form->count; i++, elem++) {
            elem->sprite->unkC = anim->local.elems->sprite->unkC;
            elem->sprite->unkE = ctx->unk1D0;
        }
        elem = form->elems;
        busy = 0;
    case 1:
        if (anim->fade != 0.0f) {
            anim->fade -= 0.1f;
            if (anim->fade < 0.00001f) {
                anim->fade = 0.0f;
                ctx->flags |= 0x2000000;
            }
            for (i = 0; i < form->count; i++, elem++) {
                alpha = form->parts[i].alpha * (1.0f - anim->fade);
                for (j = 0; j < 4; j++) {
                    if (i == 0 && j < 2) {
                        elem->colors[j].a = 0;
                    } else {
                        elem->colors[j].a = alpha;
                    }
                }
            }
        }
        if (anim->fade > 0.2f) {
            busy = 0;
        }
        break;
    case 2:
        busy = 0;
        for (i = 0; i < form->count; i++, elem++) {
            alpha = elem->colors[3].a;
            alpha -= 0x20;
            if (alpha < 0) {
                alpha = 0;
                busy = 1;
            }
            for (j = 0; j < 4; j++) {
                if (i == 0 && j < 2) {
                    elem->colors[j].a = 0;
                } else {
                    elem->colors[j].a = alpha;
                }
            }
        }
        break;
    }
    anim->form = &anim->local;
    return busy;
}

/* from ovl/sento/work/n060/func_00555590.c */
/* Positions the message window: centers it horizontally on the 512-wide screen and/or puts it at y 358. */
void func_00555590(MsfMsgContext *ctx, s32 centerX, s32 setY)
{
    u16 size[2];

    MSF_MsgGetSizeMax(ctx->msg, ctx->text, &size[0], &size[1]);
    if (centerX) {
        ctx->posX = (0x200 - size[0]) / 2;
    }
    if (setY) {
        ctx->posY = 0x166;
    }
}

/* from ovl/sento/work/n060/EVMF_MsgAnimCallBack_Pgcur.c */
/* Message animation callback of the page cursor: makes its four vertices pulse in alpha with a cosine. */
s32 EVMF_MsgAnimCallBack_Pgcur(s32 msg, s32 mode)
{
    MsfMsgContext *ctx;
    MsfPgcurAnim *pg;
    f32 amp;
    s32 alpha;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    pg = &ctx->pgcur;
    switch (mode) {
    case 0:
        pg->amp = 0x60;
        pg->speed = 0.13089967f;
        pg->frame = 0;
    case 1:
        amp = pg->amp;
        alpha = (s32)(amp - amp * cosf(pg->speed * pg->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            pg->obj->mesh->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
    return 1;
}

/* from ovl/sento/work/q0038/EVMF_MsgAnimCallBack_Edcur.c */
/* Message animation callback of the edit cursor: pulses the alpha of its four vertex colours. */
s32 EVMF_MsgAnimCallBack_Edcur(s32 msg, s32 mode)
{
    MsfMsgContext *ctx;
    MsfPgcurAnim *pg;
    f32 amp;
    s32 alpha;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    pg = &ctx->edcur;
    switch (mode) {
    case 0:
        pg->amp = 0x60;
        pg->speed = 0.13089967f;
        pg->frame = 0;
    case 1:
        amp = pg->amp;
        alpha = (s32)(amp - amp * cosf(pg->speed * pg->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            pg->obj->mesh->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
    return 1;
}

/* from ovl/sento/work/n060/func_005557F8.c */
/* Returns the address of entry `index` of an "MRG" archive in memory, or 0 if the header or index is invalid. */
void *func_005557F8(MrgArchive *archive, s32 index)
{
    if (archive->magic != 0x47524D) {
        return 0;
    }
    if (index < 0 || (u32)index >= archive->count) {
        return 0;
    }
    return (u8 *)archive + archive->offsets[index];
}

/* from ovl/sento/work/q0056/SK_SentoKeisanMain.c */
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
    SentoActResultInit *act;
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
            act = (SentoActResultInit *)&actionResult[turn];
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
            func_00557128(c, (SentoActResult *)act, 0, D_005EC4D0[id]);
            SK_WeaponTypeSet(c->unk0, weapons);
            if (((c->unkD == 1 && func_00562130(c->unkE) == 0 && (u32)(c->unkE - 0x34F) >= 4 &&
                  act->hit[c->unk0][0] == 0xFF) ||
                 (c->unkD == 3 && SentoNaibu_ChargeHangekiChk(c->unkE) == 1 &&
                  (weapons[0] != 0xFFFF || weapons[1] != weapons[0]) && act->hit[c->unk0][0] == 0xFF)) &&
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
            if (func_00562018((SentoActResult *)act) == 0 && Naibu_MsJyotaiChk(id, 0) == 1) {
                /* HP drain of the unit */
                act->unk174[id][1] = -(Naibu_GetMaxHp(id) / 10);
                if (Naibu_GetNowHp(id) + act->unk174[id][1] <= 0) {
                    act->unk174[id][1] = 1 - Naibu_GetNowHp(id);
                }
                act->hp[id][1] = Naibu_HpZogen(id, act->unk174[id][1]);
                act->tp[id][1] = Naibu_GetNowTp(id);
                act->unk48C[id][1] = SentoNaibu_GetNowCharge(id);
                act->hit[id][1] = 0x20;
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
        if (k == 11 || func_00562018((SentoActResult *)act) == 1) {
            if (turn < 7) {
                act = (SentoActResultInit *)&actionResult[turn + 1];
                noUnit = 0xFF;
                act->chara[0] = noUnit;
            }
            break;
        }
        loop++;
    } while (loop < 8);
    return turn;
}

/* from ovl/sento/work/n062/SK_TurnUserMake.c */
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

/* from ovl/sento/work/n062/SK_WeaponTypeSet.c */
/* Sorts a unit's equipped weapons into the nine weapon-class slots used by the battle calculation
 * (slot 1 falls back to the unit's knuckle when no fist weapon is equipped). */
void SK_WeaponTypeSet(u8 unit, u16 *weapons)
{
    u16 items[8];
    u16 kinds[8];
    GlbRecBFA8 *part;
    GlbRec1DA8 *member;
    GlbRec1BAE8 *ms;
    s32 num;
    s32 i;
    s32 noNackle;
    u16 arm;
    u16 msArm;
    u8 type;

    noNackle = 0;
    for (i = 0; i < 9; i++) {
        weapons[i] = 0xFFFF;
    }
    num = SentoNaibu_GetSobiBuki(unit, items, kinds);
    for (i = 0; i < num && (s16)items[i] != -1; i++) {
        part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[(s16)items[i]].unk20];
        switch ((s16)kinds[i]) {
        case 0:
            weapons[0] = items[i];
            break;
        case 1:
            if (weapons[2] == 0xFFFF) {
                weapons[2] = items[i];
            } else if ((s16)part->unk2 < (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapons[2]].unk20].unk2) {
                weapons[3] = weapons[2];
                weapons[2] = items[i];
            } else {
                weapons[3] = items[i];
            }
            break;
        case 2:
            weapons[6] = items[i];
            break;
        case 3:
            if (part->unk1A != 0 && part->unkF != 0x1E) {
                weapons[4] = items[i];
            }
            break;
        case 4:
            if (part->unk1A != 0) {
                type = part->unkF - 0x1B;
                if (type >= 4) {
                    weapons[5] = items[i];
                } else if (type < 2) {
                    if ((s16)items[i] == 0x1BD) {
                        weapons[1] = 0x26A;
                    } else {
                        weapons[1] = items[i];
                    }
                }
            }
            if (part->unk10 & 1) {
                noNackle = 1;
            }
            break;
        case 5:
            if (weapons[7] == 0xFFFF) {
                weapons[7] = items[i];
            } else if ((s16)part->unk2 < (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapons[7]].unk20].unk2) {
                weapons[8] = weapons[7];
                weapons[7] = items[i];
            } else {
                weapons[8] = items[i];
            }
            break;
        }
    }
    if (weapons[1] == 0xFFFF) {
        if (unit < 6) {
            member = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[unit]].unk0];
            if (member->unk52[4] != 0xFFFF) {
                arm = member->unk52[4];
                if (!(GLB_DATA->unkF6A8[arm].unk10 & 0x40000000) && noNackle == 0) {
                    weapons[1] = ComonNaibu_GetNackle(arm);
                }
            }
        } else {
            ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[unit - 6].unk0].unk2];
            if (ms->unk3A[4] != 0xFFFF) {
                msArm = ms->unk3A[4];
                if (!(GLB_DATA->unkF6A8[msArm].unk10 & 0x40000000) && noNackle == 0) {
                    weapons[1] = ComonNaibu_GetNackle(msArm);
                }
            } else if (ms->unk3A[5] == 0xFFFF && ms->unk3A[3] == 0xFFFF && weapons[0] != 0xFFFF) {
                weapons[1] = weapons[0];
            }
        }
    }
}

/* from ovl/sento/work/n062/SK_GetCancelEnemy.c */
/* Returns the bit mask of enemies whose action was cancelled this turn. */
s32 SK_GetCancelEnemy(void)
{
    return D_005EC5B8;
}

/* from ovl/sento/work/q0039/SK_GetChargeEnemy.c */
/* Returns the enemy-side charge flag of the battle calculation. */
u8 SK_GetChargeEnemy(void)
{
    return D_005EC5B9;
}

/* from ovl/sento/work/n062/SK_ChargeTypeCheck.c */
/* Tells whether a skill used with a weapon belongs to one of the charge classes selected by the bits of kind. */
s32 SK_ChargeTypeCheck(u16 skill, u16 weapon, u8 kind)
{
    SesWazaInfo *waza;
    GlbRecBFA8 *part;
    u8 wazaKind;
    s32 partKind;

    if (skill >= 0x31) {
        skill = D_0059DE20[skill - 0x31];
    }
    waza = &SES_WAZA_INFO[skill];
    if (weapon != 0xFFFF && weapon != 0x7FFF) {
        part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapon & 0x7FFF].unk20];
    }
    if (kind & 1) {
        wazaKind = waza->kind;
        if (wazaKind == 0 || wazaKind == 2 || wazaKind == 4 || wazaKind == 5 || wazaKind == 7) {
            return 1;
        }
        if (wazaKind == 6) {
            if (skill == 0x2B) {
                return 1;
            }
            if (weapon == 0xFFFF || weapon == 0x7FFF) {
                return 0;
            }
            if ((part->unk14 & 0x1F) >= 9 && (part->unk14 & 0x1F) < 15) {
                return 1;
            }
        }
    }
    if (kind & 2) {
        wazaKind = waza->kind;
        if (wazaKind == 1 || wazaKind == 3) {
            return 1;
        }
        if (wazaKind == 6 && skill != 0x2B) {
            return 1;
        }
    }
    if (kind & 4) {
        if (weapon == 0xFFFF) {
            return 0;
        }
        partKind = part->unk14 & 0x1F;
        if ((partKind >= 5 && partKind < 9) || partKind == 0xF) {
            return 1;
        }
    }
    if (kind & 8) {
        if (weapon == 0xFFFF) {
            return 0;
        }
        if ((part->unk14 & 0x1F) < 5) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n062/SK_ConfusionCheck.c */
/* Saves a copy of the turn's commands, then lets every acting unit's command be rewritten by confusion. */
void SK_ConfusionCheck(SentoComd *cmd)
{
    SentoComd *dst;
    s32 i;
    s32 j;

    dst = D_005EC4E0;
    for (i = 0; i < 12; i++) {
        dst->unk0 = cmd[i].unk0;
        for (j = 0; j < 0xC; j++) {
            dst->unk1[j] = cmd[i].unk1[j];
        }
        dst->unkD = cmd[i].unkD;
        dst->unkE = cmd[i].unkE;
        dst->unk10 = cmd[i].unk10;
        dst++;
    }
    for (i = 0; i < 11; i++) {
        D_005EC4D0[i] = 0;
        if (cmd[i].unk0 != 0xFF) {
            func_005645E0(&cmd[i]);
        }
    }
}

/* from ovl/sento/work/n063/func_00556B60.c */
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

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00557128);

/* from ovl/sento/work/n065/func_00562018.c */
/* Returns 1 when the battle is decided after this action (one side wiped out or a hit result says so). */
s32 func_00562018(SentoActResult *act)
{
    s32 i;
    u8 no;
    u8 mikata;
    u8 teki;

    for (i = 0; i < 11; i++) {
        if (act->hit[i].result == 8) {
            return 1;
        }
        if (act->hit[i].result == 9) {
            return 0;
        }
    }
    mikata = 0;
    for (no = 0; no < 3; no++) {
        if (Naibu_GetNowHp(no) > 0) {
            mikata++;
        }
    }
    teki = 0;
    for (no = 6; no < 11; no++) {
        if (GLB_DATA->unk12F60[no - 6].unk0 != 0xFFFF && Naibu_GetNowHp(no) > 0) {
            teki++;
        }
    }
    if (mikata != 0 && teki != 0) {
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/n065/func_00562130.c */
/* Returns 1 when the technique's weapon is a shooting weapon, 0 for melee kinds or no technique. */
s32 func_00562130(u16 waza)
{
    u8 kind;

    if (waza == 0x7FFF) {
        return 0;
    }
    waza &= 0x7FFF;
    kind = GLB_EQUIP[GLB_DATA->unk22FC[waza].unk20].unkF;
    if (kind < 5 || kind == 0x1B || kind == 0x1C || kind == 0x23) {
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/n065/func_005621A0.c */
/* Rolls one attack of attacker on target with weapon waza: critical / resisted result (returned) and
 * the damage, written as a negative value into damage[0] (damage[1..2] are cleared). */
u8 func_005621A0(u8 attacker, u8 target, u16 waza, s32 *damage, u8 flags)
{
    GlbRecBFA8 *equip;
    u8 sure;
    s32 i;
    s32 power;
    s32 soko;
    s32 jitter;
    s32 rate;
    s32 resist;
    s32 result;

    result = 0;
    if (flags & 2) {
        rate = 20;
    } else if (flags & 4) {
        rate = 40;
    } else if (flags & 8) {
        rate = 60;
    } else {
        rate = 0;
    }
    sure = (((RND_Godo0() >> 8) * 100) >> 24) < rate;
    for (i = 2; i >= 0; i--) {
        damage[i] = 0;
    }
    if (waza == 0x7FFF) {
        power = SentoNaibu_GetKakutoKogeki(attacker, 0x7FFF);
        rate = SentoNaibu_GetKakutoCritical(attacker) / 50;
    } else {
        equip = &GLB_EQUIP[GLB_DATA->unk22FC[waza].unk20];
        if (func_00562130(waza) == 0) {
            power = SentoNaibu_GetKakutoKogeki(attacker, waza);
            rate = SentoNaibu_GetKakutoCritical(attacker) / 50 + equip->unk5;
        } else {
            power = SentoNaibu_GetShagekiKogeki(attacker, waza);
            rate = SentoNaibu_GetShagekiCritical(attacker) / 50 + equip->unk5;
        }
    }
    if (sure == 1 || (((RND_Godo0() >> 8) * 100) >> 24) < rate) {
        result = 1;
        soko = 0;
        if ((((RND_Godo0() >> 8) * 100) >> 24) < 50 && SentoNaibu_SentoTokushuChk(target, 0xE) == 0) {
            if (target < 6) {
                resist = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[target]].unk0].unk74;
                if (resist & 0x100) {
                    if ((((RND_Godo0() >> 8) * 100) >> 24) < 50) {
                        result = 3;
                    }
                } else if (!(resist & 0x200)) {
                    result = 3;
                }
            } else {
                resist = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk2].unk5C;
                if (resist & 0x100) {
                    if ((((RND_Godo0() >> 8) * 100) >> 24) < 50) {
                        result = 3;
                    }
                } else if (!(resist & 0x200)) {
                    result = 3;
                }
            }
        }
    } else {
        soko = 0;
        if (!(flags & 1)) {
            soko = Naibu_GetMsSoko(target);
        }
    }
    if (result & 1) {
        rate = (((RND_Godo0() >> 8) * 11) >> 24) + 115;
    } else {
        rate = (((RND_Godo0() >> 8) * 11) >> 24) + 95;
    }
    jitter = (((RND_Godo0() >> 8) * 3) >> 24) - 1;
    *damage -= power * rate / 100 - soko + jitter;

    if (*damage > 0) {
        *damage = 0;
    }
    return result;
}

/* from ovl/sento/work/n065/func_00562538.c */
/* Applies the attacker's and target's special abilities to the three damage values and clamps them to +-9999. */
void func_00562538(u8 attacker, u8 target, s32 *damage)
{
    if (SentoNaibu_SentoTokushuChk(attacker, 0xF) > 0) {
        damage[0] += Naibu_GetCharSeishin(attacker);
    }
    if (SentoNaibu_SentoTokushuChk(attacker, 0x10) > 0) {
        damage[0] += Naibu_GetCharSeishin(attacker) * 2;
    }
    if (SentoNaibu_SentoTokushuChk(target, 0xD) > 0) {
        damage[0] /= 5;
        damage[1] /= 5;
        damage[2] /= 5;
    }
    if (SentoNaibu_SentoTokushuChk(target, 0xE) > 0) {
        damage[0] = 0;
        damage[1] = 0;
        damage[2] = 0;
    }
    if (D_005EC4C0[target] == 1) {
        damage[0] /= 2;
        damage[1] /= 2;
        damage[2] /= 2;
    }
    if (damage[0] < -9999) {
        damage[0] = -9999;
    }
    if (damage[0] > 9999) {
        damage[0] = 9999;
    }
    if (damage[1] < -9999) {
        damage[1] = -9999;
    }
    if (damage[1] > 9999) {
        damage[1] = 9999;
    }
    if (damage[2] < -9999) {
        damage[2] = -9999;
    }
    if (damage[2] > 9999) {
        damage[2] = 9999;
    }
}

/* from ovl/sento/work/n066/func_00562710.c */
/* Rolls the status effect of technique techNo on unit id and ORs the resulting status bits into *status
 * (resistance flags of the unit's MS / enemy block or halve the chance per equipped part). */
void func_00562710(u8 id, u16 techNo, u32 *status)
{
    GlbRecBFA8 *effect;
    s32 resist;
    s32 resist2;
    u8 count;
    s32 i;

    if (SentoNaibu_SentoTokushuChk(id, 14) > 0) {
        return;
    }
    if (techNo == 0xFFFF || techNo == 0x7FFF) {
        return;
    }
    effect = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[techNo & 0x7FFF].unk20];
    if (effect->unk6 == 0) {
        return;
    }
    if ((RND_Godo0() >> 8) * 100 >> 24 >= effect->unk7) {
        return;
    }
    if (SentoNaibu_SentoTokushuChk(id, 12) > 0) {
        return;
    }
    if (id < 6) {
        resist = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk74;
        resist2 = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk78;
    } else {
        resist = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk5C;
        resist2 = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk60;
    }

#define MS_REC(id) GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0]
#define COUNT_PARTS(mask)                                                                                \
    count = 0;                                                                                           \
    if (id < 6) {                                                                                        \
        for (i = 0; i < 4; i++) {                                                                        \
            u16 part = MS_REC(id).unk52[6 + i];                                                          \
            if (part != 0xFFFF && (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[part].unk20].unk10 & (mask))) {   \
                count++;                                                                                 \
            }                                                                                            \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[0]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[5]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[4]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[3]].unk20].unk10 & (mask)) {            \
            count++;                                                                                     \
        }                                                                                                \
        if (MS_REC(id).unk52[2] != 0xFFFF                                                                \
            && (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[2]].unk20].unk10 & (mask))) {       \
            count++;                                                                                     \
        }                                                                                                \
        if (MS_REC(id).unk52[1] != 0xFFFF                                                                \
            && (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[MS_REC(id).unk52[1]].unk20].unk10 & (mask))) {       \
            count++;                                                                                     \
        }                                                                                                \
    } else {                                                                                             \
        count = 1;                                                                                       \
    }                                                                                                    \
    if (count != 0) {                                                                                    \
        count = 64 / count;                                                                              \
    }                                                                                                    \
    if (RND_Godo0() >> 25 >= count) {                                                                    \
        return;                                                                                          \
    }

    switch (effect->unk6) {
    case 1:
        if (resist & 2) {
            return;
        }
        if (resist & 1) {
            COUNT_PARTS(1);
        }
        break;
    case 2:
        if (resist & 8) {
            return;
        }
        if (resist & 4) {
            COUNT_PARTS(4);
        }
        break;
    case 3:
        if (resist & 0x20) {
            return;
        }
        if (resist & 0x10) {
            COUNT_PARTS(0x10);
        }
        break;
    case 4:
    case 5:
    case 6:
        if (resist & 0x80) {
            return;
        }
        if (resist & 0x40) {
            COUNT_PARTS(0x40);
        }
        break;
    case 7:
        if (resist & 0x80) {
            return;
        }
        if (resist & 0x100) {
            COUNT_PARTS(0x100);
        }
        break;
    case 8:
        if (id >= 6 && (resist2 & 9)) {
            return;
        }
        break;
    case 9:
        if (id >= 6 && (resist2 & 0xA)) {
            return;
        }
        break;
    case 10:
        if (id >= 6 && (resist2 & 0xC)) {
            return;
        }
        break;
    }
#undef COUNT_PARTS
#undef MS_REC

    *status |= D_0059DF60[effect->unk6 - 1];
    if (*status & 0x02000000) {
        if (Naibu_CharJyotaiChk(id, 4) == 1) {
            *status |= 0x01000000;
        } else {
            *status |= 0x02000000;
        }
    }
}

/* from ovl/sento/work/n067/func_00563530.c */
/* Lowers *value by a technique's effect amount: a random roll plus a bonus from the user's intelligence (or spirit). */
void func_00563530(u8 charNo, u16 techNo, s32 *value)
{
    s16 chiryoku;
    s16 seishin;
    GlbRec116D8 *tech;

    tech = &GLB_DATA->unk116D8[techNo];
    chiryoku = Naibu_GetCharChiryoku(charNo);
    /* called through an int-returning prototype, as in the original build */
    seishin = ((s32 (*)(u8))Naibu_GetCharSeishin)(charNo);
    switch (tech->unk21) {
    case 0: {
        u32 roll = ((RND_Godo0() >> 8) * 50 >> 24);
        s32 bonus = chiryoku * 2 + 200;
        *value -= roll + bonus;
        break;
    }
    case 1: {
        u32 roll = ((RND_Godo0() >> 8) * 50 >> 24);
        s32 bonus = chiryoku * 150 / 100 + 200;
        *value -= roll + bonus;
        break;
    }
    case 2: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku + 120;
        *value -= roll + bonus;
        break;
    }
    case 3: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku + 120;
        *value -= roll + bonus;
        break;
    }
    case 4: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 4 + 40;
        *value -= roll + bonus;
        break;
    }
    case 5: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 4 + 40;
        *value -= roll + bonus;
        break;
    }
    case 6: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = seishin / 2 + 150;
        *value -= roll + bonus;
        break;
    }
    case 7: {
        u32 roll = ((RND_Godo0() >> 8) * 40 >> 24);
        s32 bonus = seishin / 3 + 100;
        *value -= roll + bonus;
        break;
    }
    case 8: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = seishin / 5 + 60;
        *value -= roll + bonus;
        break;
    }
    case 9: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = seishin / 6 + 40;
        *value -= roll + bonus;
        break;
    }
    case 17: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 4 + 30;
        *value -= roll + bonus;
        break;
    }
    case 18: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = chiryoku / 3 + 70;
        *value -= roll + bonus;
        break;
    }
    case 19: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku / 2 + 120;
        *value -= roll + bonus;
        break;
    }
    case 20: {
        u32 roll = ((RND_Godo0() >> 8) * 10 >> 24);
        s32 bonus = chiryoku / 6 + 20;
        *value -= roll + bonus;
        break;
    }
    case 21: {
        u32 roll = ((RND_Godo0() >> 8) * 20 >> 24);
        s32 bonus = chiryoku / 5 + 40;
        *value -= roll + bonus;
        break;
    }
    case 22: {
        u32 roll = ((RND_Godo0() >> 8) * 30 >> 24);
        s32 bonus = chiryoku / 5 + 60;
        *value -= roll + bonus;
        break;
    }
    }
}

/* from ovl/sento/work/n067/func_005638E8.c */
/* Rolls whether a technique's status effect lands on the target (1 = it does); the chance compares the user's intelligence or spirit with the target's. */
s32 func_005638E8(u8 userNo, u8 targetNo, u16 techNo, u8 strong)
{
    s16 userChiryoku;
    s16 userSeishin;
    s16 userHanno;
    s16 targetChiryoku;
    s16 targetSeishin;
    GlbRec116D8 *tech;
    s32 chance;

    if (Naibu_MsJyotaiChk(targetNo, 4) == 1 || Naibu_CharJyotaiChk(targetNo, 2) == 1) {
        return 1;
    }
    /* called through int-returning prototypes, as in the original build */
    userChiryoku = Naibu_GetCharChiryoku(userNo);
    userSeishin = ((s32 (*)(u8))Naibu_GetCharSeishin)(userNo);
    userHanno = Naibu_GetCharHanno(userNo);
    targetChiryoku = Naibu_GetCharChiryoku(targetNo);
    targetSeishin = ((s32 (*)(u8))Naibu_GetCharSeishin)(targetNo);
    tech = &GLB_DATA->unk116D8[techNo];
    switch (tech->unk1F) {
    case 0:
    case 13:
        return 1;
    case 8:
        if (strong == 0) {
            return 1;
        }
    case 1:
        chance = userChiryoku / 4 + 90 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 9:
        if (strong == 0) {
            return 1;
        }
        chance = userChiryoku / 4 + 80 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 10:
        if (strong == 0) {
            return 1;
        }
    case 2:
        chance = userChiryoku / 4 + 70 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 11:
        if (strong == 0) {
            return 1;
        }
        chance = userChiryoku / 4 + 60 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 12:
        if (strong == 0) {
            return 1;
        }
        chance = userChiryoku / 4 + 50 - (targetChiryoku / 8 + userHanno / 8);
        break;
    case 3:
        chance = userSeishin / 4 + 90 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 4:
        chance = userSeishin / 4 + 80 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 5:
        chance = userSeishin / 4 + 70 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 6:
        chance = userSeishin / 4 + 60 - (targetSeishin / 8 + userHanno / 8);
        break;
    case 7:
        chance = userSeishin / 4 + 50 - (targetSeishin / 8 + userHanno / 8);
        break;
    }
    return ((RND_Godo0() >> 8) * 100 >> 24) < chance;
}

/* from ovl/sento/work/n067/func_00563C90.c */
/* Rolls whether a charge attack's status effect lands on the target (1 = it does); the chance comes from the weapon used (the user's first equipped weapon of kind 0 when needed, item 0x261 if none). */
s32 func_00563C90(u8 userNo, u8 targetNo, u16 chargeNo, u16 weapon)
{
    s16 items[8];
    s16 kinds[8];
    s32 i;
    GlbRec12024 *charge;

    if (Naibu_MsJyotaiChk(targetNo, 4) == 1 || Naibu_CharJyotaiChk(targetNo, 2) == 1) {
        return 1;
    }
    charge = &GLB_DATA->unk12024[chargeNo];
    switch (charge->unk1F) {
    case 0:
    case 4:
        return 1;
    case 3:
        if (func_00562130(weapon) == 1) {
            goto roll;
        }
    case 1:
        SentoNaibu_GetSobiBuki(userNo, (u16 *)items, (u16 *)kinds);
        weapon = 0xFFFF;
        for (i = 0; i < 6; i++) {
            if (items[i] == -1) {
                break;
            }
            if (kinds[i] == 0) {
                weapon = items[i];
                break;
            }
        }
        if (weapon == 0xFFFF) {
            weapon = 0x261;
        }
    case 2:
    roll:
        return ((RND_Godo0() >> 8) * 100 >> 24) < GLB_DATA->unkBFA8[GLB_DATA->unk22FC[weapon].unk20].unk4;
    default:
        return 0;
    }
}

/* from ovl/sento/work/n068/func_00563E08.c */
/* Rolls skill `skill` of attacker on target (choosing the weapon for skill kinds that need one), scales the
 * damage by the skill's rate and adds it to total[0..2]; returns the roll result of func_005621A0. */
u8 func_00563E08(u8 attacker, u8 target, u16 skill, u16 weapon, u8 level, s32 *total)
{
    GlbRec12024 *waza;
    s16 items[8];
    s16 kinds[8];
    s32 damage[3];
    u8 result;
    u8 flags;
    s32 count;
    s32 i;
    u8 j;
    u16 rate;

    waza = &GLB_DATA->unk12024[skill];
    damage[2] = 0;
    damage[1] = 0;
    damage[0] = 0;
    result = 0;
    flags = 0;
    if (waza->unk1A == 6) {
        if (skill >= 0x31) {
            skill = D_0059DE20[skill - 0x31];
        }
        result = func_005621A0(attacker, target, weapon, damage, 0);
        rate = D_0059DFA0[skill - 0x2B][level];
        damage[0] = damage[0] * rate / 100;
        damage[1] = damage[1] * rate / 100;
        damage[2] = damage[2] * rate / 100;
    } else {
        switch (waza->unk1A) {
        case 4:
            flags = 1;
            /* fallthrough */
        case 0:
        case 2:
        case 5:
        case 7:
            weapon = 0x7FFF;
            /* fallthrough */
        case 1:
        case 3:
        case 8:
            if (weapon == 0x7FFF) {
                count = SentoNaibu_GetSobiBuki(attacker, (u16 *)items, (u16 *)kinds);
                weapon = 0xFFFF;
                for (i = 0; i < count && items[i] != -1; i++) {
                    if (kinds[i] == 0) {
                        if (items[i] == 0x260) {
                            weapon = 0x261;
                        } else {
                            weapon = items[i];
                        }
                        break;
                    }
                }
                if (weapon == 0xFFFF) {
                    if (LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[GLB_DATA->unk12F60[attacker - 6].unk0].unk2) == 2) {
                        weapon = 0x7FFF;
                    } else {
                        weapon = 0x261;
                    }
                }
            }
            for (j = 0; j < 3 && waza->unk1C[j] != 0xFF; j++) {
                if (waza->unk1C[j] == 0x43) {
                    flags |= 2;
                    break;
                } else if (waza->unk1C[j] == 0x44) {
                    flags |= 4;
                    break;
                } else if (waza->unk1C[j] == 0x45) {
                    flags |= 8;
                    break;
                }
            }
            result = func_005621A0(attacker, target, weapon, damage, flags);
            if (waza->unk22 == 9) {
                rate = (((RND_Godo0() >> 8) * 6 >> 24) + 3) * 100;
            } else if (waza->unk22 == 10) {
                rate = ((RND_Godo0() >> 30) + 2) * 100;
            } else {
                rate = D_0059DF88[waza->unk22];
            }
            damage[0] = damage[0] * rate / 100;
            damage[1] = damage[1] * rate / 100;
            damage[2] = damage[2] * rate / 100;
            break;
        case 15: /* kinds 9-15 deal no damage */
            break;
        }
    }
    total[0] += damage[0];
    total[1] += damage[1];
    total[2] += damage[2];
    return result;
}

/* from ovl/sento/work/n068/func_005641F8.c */
/* Returns 1 if unit `id` has battle special state 9, MS special 0x24, or (on turn 0) MS special 0x1C. */
s32 func_005641F8(u8 id)
{
    if (SentoNaibu_SentoTokushuChk(id, 9) > 0 || Naibu_GetMsTokushu(id, 0x24) > 0 ||
        (Sento_GetSentoTurn() == 0 && Naibu_GetMsTokushu(id, 0x1C) > 0)) {
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/n068/func_00564268.c */
/* Returns 1 if unit `id` has battle special state 0xB, or (on turn 0) MS special 0x1C. */
s32 func_00564268(u8 id)
{
    if (SentoNaibu_SentoTokushuChk(id, 0xB) > 0 || (Sento_GetSentoTurn() == 0 && Naibu_GetMsTokushu(id, 0x1C) > 0)) {
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/n068/func_005642C8.c */
/* Returns 1 if unit `id` can use item `itemNo` (special states 0xA/0x22, or 0x1D/0x1C on turn 0) and the item is of kind 5-8 or 15. */
s32 func_005642C8(u8 id, u16 itemNo)
{
    GlbRecBFA8 *rec;
    s32 kind;

    if (itemNo == 0xFFFF || itemNo == 0x7FFF) {
        return 0;
    }
    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo & 0x7FFF].unk20];
    if (SentoNaibu_SentoTokushuChk(id, 0xA) > 0 || Naibu_GetMsTokushu(id, 0x22) > 0 ||
        (Sento_GetSentoTurn() == 0 && (Naibu_GetMsTokushu(id, 0x1D) > 0 || Naibu_GetMsTokushu(id, 0x1C) > 0))) {
        kind = rec->unk14 & 0x1F;
        if ((u32)(kind - 5) < 4 || kind == 15) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n068/func_005643C0.c */
/* Returns 1 if unit `id` can use item `itemNo` (special states 0x18/0x23, or 0x1C on turn 0) and the item is of kind 0-4. */
s32 func_005643C0(u8 id, u16 itemNo)
{
    GlbRecBFA8 *rec;

    if (itemNo == 0xFFFF || itemNo == 0x7FFF) {
        return 0;
    }
    rec = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo & 0x7FFF].unk20];
    if (SentoNaibu_SentoTokushuChk(id, 0x18) > 0 || Naibu_GetMsTokushu(id, 0x23) > 0 ||
        (Sento_GetSentoTurn() == 0 && Naibu_GetMsTokushu(id, 0x1C) > 0)) {
        if ((rec->unk14 & 0x1F) < 5) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n068/func_00564490.c */
/* Builds the status-display flag word of unit `id` from its MS and pilot status ailments and MS specials. */
s32 func_00564490(u8 id)
{
    s8 msList[16];
    s8 charList[16];
    s32 flags;
    s32 count;
    s32 i;

    flags = 0;
    count = Naibu_GetMsJyotaiIjyo(id, msList);
    for (i = 0; i < count; i++) {
        flags |= D_0059E000[msList[i]];
    }
    if (Naibu_GetMsTokushu(id, 1) == 1) {
        flags |= 0x8;
    }
    if (Naibu_GetMsTokushu(id, 5) == 1) {
        flags |= 0x20;
    }
    if (Naibu_GetMsTokushu(id, 3) == 1) {
        flags |= 0x10;
    }
    count = Naibu_GetCharJyotaiIjyo(id, charList);
    for (i = 0; i < count; i++) {
        flags |= D_0059E050[charList[i]];
    }
    if (Naibu_GetMsTokushu(id, 7) == 1) {
        flags |= 0x20000000;
    }
    if (Naibu_GetMsTokushu(id, 9) == 1) {
        flags |= 0x10000000;
    }
    return flags;
}

/* from ovl/sento/work/q0058/esc_alloc/func_005645E0.c */
/* Picks a random automatic command (weapon, technique, charge or nothing) and its target for battle id c->unk0. */
void func_005645E0(SentoComd *cmd)
{
    u8 order[4];
    u16 bukiList[8];
    s16 posList[8];
    u16 cand[32];
    u16 techList[32];
    u16 chargeList[16];
    s32 i;
    s8 useOrgBone;
    s32 nBuki;
    SentoComd *c;
    u8 id;
    s32 side;
    u8 roll;
    s32 mode;
    s32 k;
    s32 tries;
    s32 nTech;
    s32 nCharge;
    u32 src;
    u32 dst;
    u8 swap;
    u8 nCand;
    u8 target;
    u16 tech;
    u16 charge;
    u8 kind;
    BlgOrgBoneChgWpn *bone;

    c = cmd;
    id = c->unk0;
    if (Naibu_CharJyotaiChk(id, 1) == 0) {
        return;
    }
    useOrgBone = 0;
    if (id < 6) {
        side = 0;
        useOrgBone = 0;
    } else {
        side = 1;
        useOrgBone = (LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2) != 2) ? 0 : side;
    }
    /* roll is reused: action percentage, then swap counter, then the picked candidate index */
    roll = RND_Godo0() >> 25;
    if (roll < D_0059E080[side][0]) {
        return;
    }
    mode = roll >= D_0059E080[side][1];
    for (i = 0; i < 4; i++) {
        order[i] = D_0059E078[i];
    }
    roll = 0;
    do {
        src = RND_Godo0() >> 30;
        dst = RND_Godo0() >> 30;
        if (src != dst) {
            swap = order[src];
            order[src] = order[dst];
            order[dst] = swap;
            roll++;
        }
    } while (roll < 20);
    nBuki = SentoNaibu_GetSobiBuki(id, bukiList, (u16 *)posList);
    for (i = 0; i < 4; i++) {
        nCand = 0;
        switch (order[i]) {
        case 1:
        {
            u16 work;

            for (k = 0; k < nBuki; k++) {
                if (SentoNaibu_BukiShiyoChk(id, bukiList[k]) == 0) {
                    cand[nCand] = bukiList[k];
                    if (posList[k] == 4) {
                        cand[nCand] |= 0x8000;
                    }
                    nCand++;
                }
            }
            if (nCand == 0) {
                break;
            }
            roll = ((RND_Godo0() >> 8) * nCand) >> 24;
            work = 1;
            c->unkD = work;
            work = cand[roll];
            c->unkE = work;
            if ((id < 6 && mode == 0) || (id >= 6 && mode == 1)) {
                if (func_00562130(cand[roll]) == 0 && mode == 1) {
                    if (id == 6) {
                        target = (RND_Godo0() >> 31) + 6;
                    } else if (id == 10) {
                        target = (RND_Godo0() >> 31) + 9;
                    } else {
                        target = id + (((RND_Godo0() >> 8) * 3) >> 24) - 1;
                    }
                    if (SentoNaibu_SelectBukiTaishoChk(id, target, cand[roll] & 0x7FFF) == -1) {
                        target = id;
                    }
                } else {
                    target = (((RND_Godo0() >> 8) * 5) >> 24) + 6;
                    for (tries = 6; tries < 11; tries++) {
                        if (SentoNaibu_SelectBukiTaishoChk(id, target, cand[roll] & 0x7FFF) == 0) {
                            break;
                        }
                        target++;
                        if (target >= 11) {
                            target = 6;
                        }
                    }
                }
            } else if ((id < 6 && mode == 1) || (id >= 6 && mode == 0)) {
                if (func_00562130(cand[roll]) == 0 && mode == 1) {
                    if (id == 0) {
                        target = RND_Godo0() >> 31;
                    } else if (id == 1) {
                        target = ((RND_Godo0() >> 8) * 3) >> 24;
                    } else {
                        target = id + (RND_Godo0() >> 31) - 1;
                    }
                    if (SentoNaibu_SelectBukiTaishoChk(id, target, cand[roll] & 0x7FFF) == -1) {
                        target = id;
                    }
                } else {
                    target = ((RND_Godo0() >> 8) * 3) >> 24;
                    for (tries = 0; tries < 3; tries++) {
                        if (SentoNaibu_SelectBukiTaishoChk(id, target, cand[roll] & 0x7FFF) == 0) {
                            break;
                        }
                        target++;
                        if (target >= 3) {
                            target = 0;
                        }
                    }
                }
            }
            c->unk1[0] = target;
            c->unk1[1] = 0xFF;
            goto done;
        }
        case 2:
        {
            u16 work;

            nTech = SentoNaibu_GetShutokuTech(id, techList);
            for (k = 0; k < nTech; k++) {
                if (SentoNaibu_TechShiyoChk(id, techList[k]) == 0) {
                    if (id < 6) {
                        if (techList[k] >= 0x3B && techList[k] <= 0x3E) {
                            continue;
                        }
                        if (mode != 0 && ((techList[k] >= 0x28 && techList[k] <= 0x2B) || techList[k] == 0x39 || techList[k] == 0x3A)) {
                            continue;
                        }
                        cand[nCand++] = techList[k];
                    } else {
                        if (((techList[k] >= 0x28 && techList[k] <= 0x2B) || techList[k] == 0x42) && mode == 1) {
                            continue;
                        }
                        cand[nCand++] = techList[k];
                    }
                }
            }
            if (nCand == 0) {
                break;
            }
            roll = ((RND_Godo0() >> 8) * nCand) >> 24;
            tech = cand[roll];
            /* kind: the technique's kind, then 0 = single target / 1 = whole side */
            kind = GLB_DATA->unk116D8[tech].unk1A;
            if (tech == 0x39 || kind == 0 || kind == 1 || kind == 2 || kind == 3 || kind == 5) {
                kind = 0;
            } else {
                kind = 1;
            }
            work = 2;
            c->unkD = work;
            work = cand[roll];
            c->unkE = work;
            if ((id < 6 && mode == 0 && kind == 0) || (id < 6 && mode == 1 && kind == 1) ||
                (id >= 6 && mode == 0 && kind == 1) || (id >= 6 && mode == 1 && kind == 0)) {
                target = (((RND_Godo0() >> 8) * 5) >> 24) + 6;
                for (tries = 6; tries < 11; tries++) {
                    if (SentoNaibu_SelectTechTaishoChk(id, target, cand[roll]) == 0) {
                        break;
                    }
                    target++;
                    if (target >= 11) {
                        target = 6;
                    }
                }
            } else if ((id < 6 && mode == 0 && kind == 1) || (id < 6 && mode == 1 && kind == 0) ||
                       (id >= 6 && mode == 0 && kind == 0) || (id >= 6 && mode == 1 && kind == 1)) {
                target = ((RND_Godo0() >> 8) * 3) >> 24;
                for (tries = 0; tries < 3; tries++) {
                    if (SentoNaibu_SelectTechTaishoChk(id, target, cand[roll]) == 0) {
                        break;
                    }
                    target++;
                    if (target >= 3) {
                        target = 0;
                    }
                }
            }
            c->unk1[0] = target;
            c->unk1[1] = 0xFF;
            goto done;
        }
        case 3:
        {
            u16 work;

            if (mode != 0) {
                break;
            }
            nCharge = SentoNaibu_GetShutokuCharge(id, chargeList);
            for (k = 0; k < nCharge; k++) {
                if (SentoNaibu_ChargeShiyoChk(id, chargeList[k]) == 0) {
                    cand[nCand++] = chargeList[k];
                }
            }
            if (nCand == 0) {
                break;
            }
            roll = ((RND_Godo0() >> 8) * nCand) >> 24;
            charge = cand[roll];
            if (Sento_GetShagekiChk(charge) == 1 || charge >= 0x31) {
                if (!useOrgBone) {
                    nCand = 0;
                    for (k = 0; k < nBuki; k++) {
                        if (SentoNaibu_ChargeBukiChk(id, bukiList[k], charge) == 0) {
                            cand[nCand++] = bukiList[k];
                        }
                    }
                    if (nCand == 0) {
                        break;
                    }
                    roll = ((RND_Godo0() >> 8) * nCand) >> 24;
                    c->unk10 = cand[roll];
                } else {
                    bone = BLGF_LogicGetOrgBoneChargeWeapon(id);
                    for (k = 0; k < 5; k++) {
                        if (bone->waza[k].waza == charge) {
                            c->unk10 = bone->waza[k].part;
                            break;
                        }
                    }
                }
            } else {
                c->unk10 = 0xFFFF;
            }
            if (id < 6) {
                target = (((RND_Godo0() >> 8) * 5) >> 24) + 6;
                for (tries = 6; tries < 11; tries++) {
                    if (SentoNaibu_SelectChargeTaishoChk(id, target, charge) == 0) {
                        break;
                    }
                    target++;
                    if (target >= 11) {
                        target = 6;
                    }
                }
            } else {
                target = ((RND_Godo0() >> 8) * 3) >> 24;
                for (tries = 0; tries < 3; tries++) {
                    if (SentoNaibu_SelectChargeTaishoChk(id, target, charge) == 0) {
                        break;
                    }
                    target++;
                    if (target >= 3) {
                        target = 0;
                    }
                }
            }
            work = 3;
            c->unkD = work;
            work = charge;
            c->unkE = work;
            c->unk1[0] = target;
            c->unk1[1] = 0xFF;
            goto done;
        }
        case 0:
            c->unkD = 0;
            c->unk1[0] = 0xFF;
            goto done;
        }
    }
done:
    D_005EC4D0[id] = 1;
}

/* from ovl/sento/work/q0059/MSF_SetupForm.c */
/* Builds the 2D elements of a form from its part list (terminated by type -1) at position (x, y). */
s32 MSF_SetupForm(MsfForm *form, MsfFormPart *parts, MsfFormElem *elems, s32 prio, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfPartTex *tex;
    MsfUV *uv;
    s32 count;
    s32 i;

    memset(form, 0, sizeof(MsfForm));
    form->parts = parts;
    form->elems = elems;
    form->alpha = alpha;
    form->width = x;
    form->height = y;
    count = 0;
    while (parts->type != -1) {
        tex = parts->tex;
        if (tex == NULL) {
            MSF_Setup2DColWnd(elems, parts->type, prio, parts->w, parts->h, parts->color,
                              x + parts->x, y + parts->y, alpha + parts->alphaAdd, parts->attr | attr);
        } else {
            uv = (tex->uv.w != 0 || tex->uv.h != 0) ? &tex->uv : NULL;
            MSF_Setup2DSprite(elems, parts->type, prio, tex->texture, tex->image, uv,
                              x + parts->x, y + parts->y, alpha + parts->alphaAdd, parts->attr | attr);
            if (elems->unkC == 0.0f && elems->unk10 == 0.0f) {
                elems->unkC = parts->w;
                elems->unk10 = parts->h;
                MSF_Update2D(elems, 0x80000000);
            }
            for (i = 0; i < 4; i++) {
                elems->colors[i] = parts->color;
            }
        }
        count++;
        parts++;
        elems++;
    }
    form->count = count;
    return 1;
}

/* from ovl/sento/work/q0059/MSF_UpdateForm.c */
/* Applies the form's position and alpha to every element and updates its quad. */
s32 MSF_UpdateForm(MsfForm *form, u32 flags)
{
    MsfFormPart *part;
    MsfFormElem *elem;
    s32 i;

    part = form->parts;
    elem = form->elems;
    for (i = 0; i < form->count; i++) {
        if (flags & 0x80000000) {
            elem->x = form->width + part->x;
            elem->y = form->height + part->y;
        }
        if (flags & 0x08000000) {
            elem->sprite->unkE = form->alpha + part->alphaAdd;
        }
        MSF_Update2D(elem, flags);
        elem++;
        part++;
    }
    return 1;
}

/* from ovl/sento/work/q0059/MSF_RemoveForm.c */
/* Removes the 2D elements of a form (freeing a part's texture when it owns an image). */
s32 MSF_RemoveForm(MsfForm *form)
{
    MsfFormPart *part;
    MsfFormElem *elem;
    s32 i;

    part = form->parts;
    elem = form->elems;
    for (i = 0; i < form->count; i++) {
        MSF_Remove2D(elem, part->tex != NULL && part->tex->image != NULL);
        elem++;
        part++;
    }
    return 1;
}

/* from ovl/sento/work/q0059/MSM_AttrForm.c */
/* Tests attribute bits of a form (taken from its first element). */
s32 MSM_AttrForm(MsfForm *form, u32 attr)
{
    return (form->elems->flags & attr) != 0;
}

/* from ovl/sento/work/n070/MSF_Setup2DColWnd.c */
/* Sets up an untextured window element filled with one color. */
s32 MSF_Setup2DColWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor color, s16 x, s16 y, u8 alpha, u32 attr)
{
    MsfColor colors[4];
    s32 i;

    for (i = 0; i < 4; i++) {
        colors[i] = color;
    }
    return func_00565888(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/sento/work/n070/MSF_Setup2DGrdWnd.c */
/* Sets up an untextured window element with a color gradient (one color per corner). */
s32 MSF_Setup2DGrdWnd(MsfFormElem *elem, s32 type, s32 prio, u16 width, u16 height, MsfColor *colors, s16 x, s16 y, u8 alpha, u32 attr)
{
    return func_00565888(elem, type, prio, -1, width, height, colors, NULL, x, y, alpha, attr);
}

/* from ovl/sento/work/n070/MSF_Setup2DSprite.c */
/* Sets up a textured sprite element, first loading the image into the texture slot if one is given. */
s32 MSF_Setup2DSprite(MsfFormElem *elem, s32 type, s32 prio, s32 texture, void *image, MsfUV *uv, s16 x, s16 y, u8 alpha, u32 attr)
{
    B3dTexture *tex;

    if (image != NULL && B3D_SetImageTexture(image, 0, 1, -1, texture) < 0) {
        return 0;
    }
    tex = B3D_GetTexture(texture);
    return func_00565888(elem, type, prio, texture, tex->width, tex->height, D_0059E088, uv, x, y, alpha, attr);
}

/* from ovl/sento/work/q0059/MSF_Update2D.c */
/* Updates a 2D element's quad: position (0xC0000000), UVs (0x20000000), visibility toggle (0x10000000), flips (0x04000000). */
s32 MSF_Update2D(MsfFormElem *elem, u32 flags)
{
    u32 attr;
    f32 left;
    f32 top;

    if (flags & 0xC0000000) {
        attr = elem->flags;
        if (attr & 0x6000) {
            if (attr & 0x4000) {
                elem->originX = elem->unkC;
                if (attr & 0x2000) {
                    elem->originY = elem->unk10 * 0.5f;
                }
            } else {
                elem->originX = elem->unkC * 0.5f;
                elem->originY = elem->unk10 * 0.5f;
            }
        }
        left = elem->x - elem->originX;
        top = elem->y - elem->originY;
        elem->sprite->x[0] = elem->sprite->x[3] = left;
        elem->sprite->x[1] = elem->sprite->x[2] = left + elem->unkC;
        elem->sprite->y[0] = elem->sprite->y[1] = top;
        elem->sprite->y[3] = elem->sprite->y[2] = top + elem->unk10;
    }
    if (flags & 0x20000000) {
        elem->sprite->u[0] = elem->sprite->u[3] = elem->unk1C;
        elem->sprite->u[1] = elem->sprite->u[2] = elem->unk1C + elem->unk24;
        elem->sprite->v[0] = elem->sprite->v[1] = elem->unk20;
        elem->sprite->v[3] = elem->sprite->v[2] = elem->unk20 + elem->unk28;
    }
    if (flags & 0x10000000) {
        elem->sprite->unk8 ^= 1;
        elem->flags ^= 1;
    }
    if (flags & 0x04000000) {
        if (elem->flags & 0x80000000) {
            u16 right = elem->sprite->u[1];
            u16 left = elem->sprite->u[0];
            elem->sprite->u[0] = elem->sprite->u[3] = right;
            elem->sprite->u[1] = elem->sprite->u[2] = left;
        }
        if (elem->flags & 0x40000000) {
            u16 bottom = elem->sprite->v[3];
            u16 top = elem->sprite->v[0];
            elem->sprite->v[0] = elem->sprite->v[1] = bottom;
            elem->sprite->v[3] = elem->sprite->v[2] = top;
        }
    }
    return 1;
}

/* from ovl/sento/work/n071/MSF_Remove2D.c */
/* Unlinks a 2D form element's draw prim (optionally freeing its texture); returns 1 on success. */
s32 MSF_Remove2D(MsfFormElem *elem, s32 freeTexture)
{
    if (elem->sprite == NULL) {
        return 0;
    }
    if (freeTexture != 0 && elem->sprite->texture >= 0) {
        B3D_DelTexture(elem->sprite->texture);
    }
    return B3D_UnLink2DDrawPrim(elem->sprite->unkA) == 1;
}

/* from ovl/sento/work/n071/func_00565888.c */
/* Sets up a textured 2D quad prim at (x, y) of size w x h and fills a form element for it; returns 1 on success. */
s32 func_00565888(MsfFormElem *elem, s32 primId, s32 type, s32 texture, u16 w, u16 h, MsfColor *colors, MsfRect *rect, s16 x, s16 y, u8 unkE, u32 flags)
{
    MsfSprite *prim;
    f32 fx;
    f32 fy;
    f32 fw;
    f32 fh;
    s32 i;

    prim = (MsfSprite *)B3D_Get2DDrawPrim(primId);
    if (prim == NULL) {
        return 0;
    }
    prim->unkC = type;
    prim->unk8 = 0x488D;
    prim->unkD = 1;
    prim->texture = texture;
    prim->unkF = 3;
    fx = x;
    fy = y;
    fw = w;
    fh = h;
    for (i = 0; i < 4; i++) {
        prim->colors[i] = colors[i];
    }
    prim->unkE = unkE;
    prim->u[0] = prim->u[3] = 0;
    prim->u[1] = prim->u[2] = w;
    prim->v[0] = prim->v[1] = 0;
    prim->v[3] = prim->v[2] = h;
    prim->x[0] = prim->x[3] = fx;
    prim->y[0] = prim->y[1] = fy;
    prim->x[1] = prim->x[2] = x + w;
    prim->y[3] = prim->y[2] = y + h;
    prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 65535.0f;
    B3D_Link2DDrawPrim(primId);
    memset(elem, 0, sizeof(MsfFormElem));
    elem->x = fx;
    elem->y = fy;
    elem->unkC = fw;
    elem->unk10 = fh;
    elem->sprite = prim;
    if (rect == NULL) {
        elem->unk24 = w;
        elem->unk28 = h;
        elem->unk20 = 0;
        elem->unk1C = 0;
    } else {
        elem->unk1C = rect->x;
        elem->unk20 = rect->y;
        elem->unk24 = rect->w;
        elem->unk28 = rect->h;
        elem->unkC = rect->w;
        elem->unk10 = rect->h;
        MSF_Update2D(elem, 0xA0000000);
    }
    elem->colors = prim->colors;
    elem->flags |= flags;
    if (flags & 0x8000) {
        prim->unkF = 0;
        prim->z[0] = prim->z[1] = prim->z[2] = prim->z[3] = 0.0f;
    }
    if (elem->flags & 0x6000) {
        MSF_Update2D(elem, 0x40000000);
    }
    if (flags & 1) {
        elem->sprite->unk8 ^= 1;
    }
    if (elem->flags & 0xC0000000) {
        MSF_Update2D(elem, 0x04000000);
    }
    if (elem->flags & 0x20000000) {
        elem->sprite->unkD = 3;
    }
    return 1;
}

/* from ovl/sento/work/n071/MSF_Init.c */
/* Starts the message system: registers its task and marks both message contexts free. */
void MSF_Init(void)
{
    MsfMsgContext *ctx;
    s32 i;

    if (D_0059E098.task == NULL) {
        D_0059E098.task = SYS_RgstTask(func_00567370, 0, 1);
        ctx = D_0059E098.ctx = D_005EC5D0;
        D_0059E098.unk4 = 0;
        for (i = 0; i < 2; i++) {
            ctx->msg = -1;
            ctx++;
        }
    }
}

/* from ovl/sento/work/n071/MSF_Exit.c */
/* Shuts the message system down: destroys both messages and removes its task. */
void MSF_Exit(void)
{
    s32 i;

    if (D_0059E098.task != NULL) {
        for (i = 0; i < 2; i++) {
            MSF_MsgDestroy(i);
        }
        SYS_DelTask(D_0059E098.task);
        D_0059E098.task = NULL;
    }
}

/* from ovl/sento/work/n071/MSF_MsgCreate.c */
/* Creates message window id (0 or 1) from a window definition: sets up its text area and font, its frame and its three cursor animations; returns id or -1. */
s32 MSF_MsgCreate(s32 id, u8 font, MsfMsgDef *def, void *msgData)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *anim;
    MsfPgcurAnim *pgcur;
    MsfPgcurAnim *edcur;
    MsfPgcurAnim *slcur;
    MsfAnimDef *adef;
    MsfAnimDef *pgDef;
    MsfAnimDef *edDef;
    MsfAnimDef *slDef;
    MsfFormDef *formDef;
    void *formWork;
    MsfFormDef *slFormDef;
    void *slFormWork;
    u16 sjW;
    u16 sjH;
    u16 asW;
    u16 fsfFlags;

    if ((u32)id >= 2) {
        return -1;
    }
    ctx = &D_0059E098.ctx[id];
    if (ctx->msg >= 0) {
        return -1;
    }
    memset(ctx, 0, sizeof(MsfMsgContext));
    ctx->msg = id;
    ctx->unk4 = 3;
    ctx->text = -1;
    ctx->x = def->x;
    ctx->y = def->y;
    ctx->w = def->w;
    ctx->h = def->h;
    ctx->unkAC = def->columns * 2;
    ctx->lines = def->lines;
    ctx->lineGap = def->lineGap;
    ctx->unk6C = 2.0f;
    ctx->attr = def->attr | 0x20800000;
    ctx->unk18A = 3;
    ctx->unk188 = 0;
    ctx->list[0] = msgData;
    if (msgData != NULL) {
        ctx->listCount++;
    }
    strcpy(ctx->colorTag, "<CL=$FFFFFF>");
    strcpy(ctx->colorTag2, "<CL=$FFFF20>");
    strcpy(ctx->colorTag3, "<CL=$808010>");
    MSF_MsgTriggerAssign(ctx->msg, NULL);

    FSF_GetImageFontSizeSJ(font, &sjW, &sjH);
    FSF_GetImageFontSizeAS(font, &asW, NULL);
    ctx->fontW = sjW;
    ctx->fontH = sjH;
    ctx->fontWAS = asW;
    if (sjW == 0) {
        ctx->fontW = asW;
    }
    ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)((s16)(ctx->x + ctx->w), (s16)(ctx->y + ctx->h),
        (u16)(def->columns * sjW), (u16)(ctx->lines * sjH + (ctx->lines - 1) * ctx->lineGap), 0);
    FSF_SetFont(font);
    FSF_SetPriority(2);
    FSF_SetLineSpace(sjH + ctx->lineGap);
    fsfFlags = (ctx->attr & 0x10000000) ? 0x1000 : 0;
    if (ctx->attr & 0x40000) {
        fsfFlags |= 0x6000;
    }
    if (ctx->attr & 0x2000) {
        fsfFlags |= 0x400;
    }
    FSF_FlagOn(fsfFlags);
    FSF_SetColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SaveCurrent((FsfDrawState *)ctx->drawState);

    /* window frame */
    anim = &ctx->anim;
    anim->form = &anim->local;
    adef = def->anim;
    if (adef != NULL) {
        anim->type = adef->type;
        anim->unk1 = adef->unk6;
        anim->unk4 = 0;
        formDef = D_0059E118[id];
        formWork = &D_005ECF30[id];
        if (adef->formDef != NULL) {
            formDef = adef->formDef;
            formWork = adef->formWork;
        } else {
            formDef->unk0 = adef->unk0;
            formDef->color = adef->color;
        }
        MSF_SetupForm(anim->form, formDef, formWork, ctx->unk4, ctx->x, ctx->y, 1, 1);
        anim->unk1C = ctx->w * 2 + ctx->unk1A8;
        anim->unk1E = ctx->h * 2 + ctx->unk1AA;
    } else {
        anim->type = -1;
    }

    /* page cursor */
    pgcur = &ctx->pgcur;
    pgcur->obj = (MsfPgcurObj *)&pgcur->local;
    pgDef = def->pgcur;
    if (pgDef != NULL) {
        pgcur->type = pgDef->type;
        pgcur->unk5 = pgDef->unk6;
        pgcur->unkC = 0;
        if (pgDef->type == 0) {
            pgcur->unk0 = pgDef->unk0;
            pgcur->color = pgDef->color;
        } else if (pgDef->formDef != NULL) {
            MSF_SetupForm(pgcur->obj, pgDef->formDef, pgDef->formWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        pgcur->type = -1;
    }

    /* end cursor */
    edcur = &ctx->edcur;
    edcur->obj = (MsfPgcurObj *)&edcur->local;
    edDef = def->edcur;
    if (edDef != NULL) {
        edcur->type = edDef->type;
        edcur->unk5 = edDef->unk6;
        edcur->unkC = 0;
        if (edDef->type == 0) {
            edcur->unk0 = edDef->unk0;
            edcur->color = edDef->color;
        } else if (edDef->formDef != NULL) {
            MSF_SetupForm(edcur->obj, edDef->formDef, edDef->formWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        edcur->type = -1;
    }

    /* select cursor */
    slcur = &ctx->slcur;
    slcur->obj = (MsfPgcurObj *)&slcur->local;
    slDef = def->slcur;
    if (slDef != NULL) {
        slcur->type = slDef->type;
        slcur->unk5 = slDef->unk6;
        slcur->unkC = 0;
        slcur->color = slDef->color;
        if (slDef->type == 0) {
            slcur->unk0 = slDef->unk0;
        } else {
            slFormDef = D_0059E190[id];
            slFormWork = &D_005ECF98[id];
            if (slDef->formDef != NULL) {
                slFormDef = slDef->formDef;
                slFormWork = slDef->formWork;
            } else {
                slFormDef->unk0 = slDef->unk0;
                slFormDef->color = slDef->color;
            }
            MSF_SetupForm(slcur->obj, slFormDef, slFormWork, ctx->unk4, ctx->x, ctx->y, 2, 1);
        }
    } else {
        slcur->type = -1;
    }
    return id;
}

/* from ovl/sento/work/n071/MSF_MsgDestroy.c */
/* Turns a message off, removes its four animation forms and frees its context; returns 1 on success. */
s32 MSF_MsgDestroy(s32 id)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    MSF_MsgOff(ctx->msg);
    if (ctx->anim.form->parts != NULL) {
        MSF_RemoveForm(ctx->anim.form);
    }
    if (ctx->pgcur.obj->parts != NULL) {
        MSF_RemoveForm(ctx->pgcur.obj);
    }
    if (ctx->edcur.obj->parts != NULL) {
        MSF_RemoveForm(ctx->edcur.obj);
    }
    if (ctx->slcur.obj->parts != NULL) {
        MSF_RemoveForm(ctx->slcur.obj);
    }
    ctx->msg = -1;
    return 1;
}

/* from ovl/sento/work/n071/MSF_MsgAdd.c */
/* Adds (add != 0) or removes a message text in the message's list of up to four; returns 1 on success. */
s32 MSF_MsgAdd(s32 id, void *msgData, s32 add)
{
    MsfMsgContext *ctx;
    void **entry;
    s32 i;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    for (i = 0, entry = ctx->list; i < 4; i++, entry++) {
        if (add != 0) {
            if (*entry == NULL) {
                if (ctx->listCount >= 4) {
                    return 0;
                }
                *entry = msgData;
                ctx->listCount++;
                return 1;
            }
        } else if (*entry == msgData) {
            if (ctx->listCount <= 0) {
                return 0;
            }
            *entry = NULL;
            ctx->listCount--;
            return 1;
        }
    }
    return 0;
}

/* from ovl/sento/work/n071/MSF_MsgSetInsertCallBack.c */
/* Sets the callback that inserts text into a message; returns 1 on success. */
s32 MSF_MsgSetInsertCallBack(s32 id, void *func)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    ctx->insertCallBack = func;
    return 1;
}

/* from ovl/sento/work/q0059/MSF_MsgSetSelectCallBack.c */
/* Sets the choice selection callback of a message window; returns 0 if the window does not exist. */
s32 MSF_MsgSetSelectCallBack(s32 id, void *func)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    ctx->selectCallBack = func;
    return 1;
}

/* from ovl/sento/work/q0059/MSF_MsgSetSoundCallBack.c */
/* Sets the sound callback of a message window; returns 0 if the window does not exist. */
s32 MSF_MsgSetSoundCallBack(s32 id, void *func)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    ctx->soundCallBack = func;
    return 1;
}

/* from ovl/sento/work/q0059/MSF_MsgSetPakCallBack.c */
/* Sets the key wait callback of a message window; returns 0 if the window does not exist. */
s32 MSF_MsgSetPakCallBack(s32 id, void *func)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(id);
    if (ctx == NULL) {
        return 0;
    }
    ctx->pakCallBack = func;
    return 1;
}

/* from ovl/sento/work/q0060/MSF_MsgSetAnimCallBack_Wnd.c */
/* Sets the callback of a message's window animation; returns 0 if the message has none. */
s32 MSF_MsgSetAnimCallBack_Wnd(s32 msg, void *func)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx != NULL && ctx->anim.type != -1) {
        ctx->anim.unk4 = (s32)func;
        return 1;
    }
    return 0;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetAnimCallBack_Pgcur);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetAnimCallBack_Edcur);

/* from ovl/sento/work/q0060/MSF_MsgSetAnimCallBack_Slcur.c */
/* Sets the callback of a message's select cursor animation; returns 0 if the message has none. */
s32 MSF_MsgSetAnimCallBack_Slcur(s32 id, void *func)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(id);

    if (ctx != NULL && ctx->slcur.type != -1) {
        ctx->slcur.unkC = (s32)func;
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/q0060/MSF_MsgOn.c */
/* Starts showing message text number `text` in a message window. */
s32 MSF_MsgOn(s32 msg, s32 text)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    ctx->text = text;
    ctx->flags |= 0x80000000;
    ctx->unk188 = 1;
    ctx->unk18A = 0;
    return 1;
}

/* from ovl/sento/work/q0060/MSF_MsgOff.c */
/* Closes a message window at once and refreshes its four animation forms. */
s32 MSF_MsgOff(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    ctx->text = -1;
    ctx->unk18A = 3;
    ctx->flags = 0;
    ctx->unk188 = 0;
    if (ctx->anim.form->parts != NULL && MSM_AttrForm(ctx->anim.form, 1) == 0) {
        MSF_UpdateForm(ctx->anim.form, 0x10000000);
    }
    if (ctx->pgcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->pgcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->pgcur.obj, 0x10000000);
    }
    if (ctx->edcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->edcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->edcur.obj, 0x10000000);
    }
    if (ctx->slcur.obj->parts != NULL && MSM_AttrForm((MsfForm *)ctx->slcur.obj, 1) == 0) {
        MSF_UpdateForm((MsfForm *)ctx->slcur.obj, 0x10000000);
    }
    return 1;
}

/* from ovl/sento/work/q0060/MSF_MsgReqOff.c */
/* Requests closing a message window: animated if it has a window animation, else immediately. */
s32 MSF_MsgReqOff(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return 0;
    }
    if (ctx->anim.type != -1) {
        ctx->flags |= 0x200;
    } else {
        MSF_MsgOff(ctx->msg);
    }
    return 1;
}

/* from ovl/sento/work/q0060/MSF_MsgGetStatus.c */
/* Returns the display status of a message window (-1 if it does not exist). */
s32 MSF_MsgGetStatus(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == NULL) {
        return -1;
    }
    return ctx->unk188;
}

/* from ovl/sento/work/q0061/MSF_MsgGeBusy.c */
/* Returns the busy state of a shown message window (3 when not shown, -1 if it does not exist). */
s32 MSF_MsgGeBusy(s32 msg)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    if (ctx->unk188 != 1) {
        return 3;
    }
    return ctx->unk18A;
}

/* from ovl/sento/work/q0061/MSF_MsgGetWndStatus.c */
/* Returns 1 when the message window is idle (its animation finished or not running). */
s32 MSF_MsgGetWndStatus(s32 msg)
{
    MsfMsgContext *ctx;
    MsfMsgAnim *wnd;

    /* the original takes the window's address before the context is fetched (uses a stale register) */
    wnd = &ctx->anim;
    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (wnd->type != -1 && (s32)ctx->attr >= 0 && (s8)wnd->unk1 == 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    if (wnd->unk4 != 0 && (ctx->flags & 0x2000000)) {
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/q0061/MSF_MsgGetContext.c */
/* Returns the context of a message window, or NULL if the id is out of range or the window is not in use. */
MsfMsgContext *MSF_MsgGetContext(s32 msg)
{
    MsfMsgContext *ctx;

    if ((u32)msg >= 2) {
        return 0;
    }
    ctx = &D_0059E098.ctx[msg];
    if (ctx->msg < 0) {
        return 0;
    }
    return ctx;
}

/* from ovl/sento/work/q0061/MSF_MsgSetPosition.c */
/* Sets the screen position of a message window (text position = frame position + offset) and moves its frame form there. */
s32 MSF_MsgSetPosition(s32 msg, s16 x, s16 y)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    ctx->posX = x + ctx->w;
    ctx->x = x;
    ctx->y = y;
    ctx->posY = y + ctx->h;
    if (ctx->anim.type != -1) {
        ctx->anim.form->width = x;
        ctx->anim.form->height = ctx->y;
        MSF_UpdateForm(ctx->anim.form, 0x80000000);
    }
    return 1;
}

/* from ovl/sento/work/q0061/MSF_MsgSetOffset.c */
/* Sets the text area of a message window (offset inside the frame, width, line count); negative values leave a setting unchanged. */
s32 MSF_MsgSetOffset(s32 msg, s16 x, s16 y, s16 w, s16 h)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (x >= 0) {
        ctx->w = x;
    }
    if (y >= 0) {
        ctx->h = y;
    }
    if (w >= 0) {
        ctx->unkAC = w * 2;
    }
    if (h >= 0) {
        ctx->lines = h;
    }
    return 1;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetColor);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetSpeed);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetPriority);

/* from ovl/sento/work/q0062/MSF_MsgSetSpkColor.c */
/* Sets the speaker color name inside the color tag of a message window (closed with '>'). */
s32 MSF_MsgSetSpkColor(s32 msg, char *name)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    strcpy(&ctx->colorTag[5], name);
    ctx->colorTag[0xB] = '>';
    return 1;
}

/* from ovl/sento/work/n073/MSF_MsgSetSpaceSize.c */
/* Sets the character and line spacing of a message window; negative values leave a setting unchanged. */
s32 MSF_MsgSetSpaceSize(s32 msg, s32 spaceX, s32 spaceY)
{
    MsfMsgContext *ctx;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return 0;
    }
    if (spaceX >= 0) {
        ctx->spaceX = spaceX;
    }
    if (spaceY >= 0) {
        ctx->spaceY = spaceY;
    }
    return 1;
}

/* from ovl/sento/work/q0062/MSF_MsgSetCamera.c */
/* Sets the camera of a message window, applies it to every sprite of its frame form, and returns the previous camera. */
s32 MSF_MsgSetCamera(s32 msg, s32 camera)
{
    MsfMsgContext *ctx;
    MsfForm *form;
    MsfFormElem *elem;
    s32 old;
    s32 i;

    ctx = MSF_MsgGetContext(msg);
    if (ctx == 0) {
        return -1;
    }
    old = ctx->unk4;
    ctx->unk4 = camera;
    if (ctx->anim.type != -1) {
        form = ctx->anim.form;
        elem = form->elems;
        for (i = 0; i < form->count; i++, elem++) {
            elem->sprite->unkC = camera;
        }
    }
    return old;
}

/* from ovl/sento/work/q0062/MSF_MsgGetCamera.c */
/* Returns the camera of message window `msg`, or -1 if it is not in use. */
s32 MSF_MsgGetCamera(s32 msg)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);

    if (ctx == 0) {
        return -1;
    }
    return ctx->unk4;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetFlag);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgTriggerAssign);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetTrigger);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgTriggerOn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgTriggerAutoOn);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetFade);

/* from ovl/sento/work/q0063/MSF_MsgGetSizeMax.c */
/* Measures the full text of message window `msg`: total width and height in pixels. */
s32 MSF_MsgGetSizeMax(s32 msg, s32 unused, s16 *width, s16 *height)
{
    MsfMsgContext *ctx = MSF_MsgGetContext(msg);
    s32 text;
    s32 lines;
    s32 lineWidth;
    s32 height0;

    if (ctx == 0) {
        return 0;
    }
    text = func_005676A8(ctx);
    if (text == 0) {
        return 0;
    }
    *width = lineWidth + func_00569090(ctx, (u8 *)text, 0xFF, &lines, &D_005ECB30, &lineWidth, 0);
    height0 = lines * ctx->fontH;
    *height = height0;
    *height = (lines - 1) * ctx->lineGap + height0;
    return 1;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetRegion);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgSetRegionFlag);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", MSF_MsgGetLetterNum);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00567370);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00567440);

/* from ovl/sento/work/q0063/func_005676A8.c */
/* Looks up the text of a message context in its "MD2" text tables; returns the text address or 0. */
s32 func_005676A8(MsfMsgContext *ctx)
{
    MsfMsgTable *table;
    u32 offset = 0;
    s32 text = 0;
    s32 index;
    s32 i;

    for (i = 0; i < ctx->listCount; i++) {
        table = ctx->list[i];
        if (table == NULL || table->magic != 0x32444D) {
            continue;
        }
        index = FSF_BSearchSJ_asm(ctx->text, table->data + table->count * table->width, table->count);
        if (index < 0) {
            continue;
        }
        if (table->width == 1) {
            offset = *(table->data + index);
        } else if (table->width == 2) {
            offset = ((u16 *)table->data)[index];
        } else if (table->width == 4) {
            offset = ((u32 *)table->data)[index];
        }
        text = (s32)((u8 *)table + offset);
        break;
    }
    return text;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005677D8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_005678A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00567980);

/* from ovl/sento/work/n077/func_00568740.c */
/* Advances to the next text line; returns 1 while the window still has room, 0 when its line count is reached. */
s32 func_00568740(MsfMsgContext *ctx, u8 *text, s32 *line)
{
    *line += 1;
    if (ctx->unk108 == NULL) {
        ctx->unk108 = text;
        ctx->unk110 = ctx->unk88 - ctx->unk110;
        ctx->unk10C = ctx->unk48 - ctx->unk10C;
    }
    if (*line < ctx->lines) {
        return 1;
    }
    if ((ctx->attr & 0x04004000) == 0x04000000 && ctx->unk112 == 0) {
        ctx->unk112 = *line;
    }
    return 0;
}

/* from ovl/sento/work/n077/func_005687D0.c */
/* Advances the column and pixel width counters past one character (or a tab); returns the character's width. */
s32 func_005687D0(MsfMsgContext *ctx, u8 *text, s32 printable, s32 len, s32 *column, s32 *width)
{
    s32 charWidth;
    s32 cells;

    charWidth = 0;
    if (printable != 0) {
        if (ctx->attr & 0x40000) {
            charWidth = func_00569710(ctx, (len == 1) ? text[0] : ((text[0] << 8) | text[1]));
        } else {
            if (len == 1 && printable == 1) {
                if (text[0] == ' ') {
                    charWidth = ctx->spaceX;
                }
                if (ctx->attr & 0x01000000) {
                    len = 2;
                    if (text[0] == ' ') {
                        charWidth = ctx->spaceY;
                    }
                }
            } else if (((text[0] << 8) | text[1]) == 0x8140) {
                charWidth = ctx->spaceY;
            }
            if (charWidth == 0) {
                charWidth = len * ctx->fontWAS;
            }
        }
        *width += charWidth;
        *column += len;
    } else if (text[0] == '\t') {
        if (ctx->attr & 0x40000) {
            cells = (s32)((f32)*width / (f32)ctx->spaceX + 0.5f);
            *width = ctx->spaceX * (cells + (ctx->tabSize - cells % ctx->tabSize));
        }
        *column = (*column / 4) * 4 + 4;
    }
    return charWidth;
}

/* from ovl/sento/work/port/func_00568980.c */
/* After a line-break candidate at text, measures the following characters up to the next break point; returns 1 if they would overflow the line width. */
s32 func_00568980(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 column, s32 width)
{
    u8 tmp[16];
    u8 *str;
    s32 len;
    s32 index;
    s32 printable;
    u8 c;
    MsfInsertCallBack callBack;
    s32 result;

    index = 0;
    if (column == 0) {
        return 0;
    }
    len = func_00568C00(text[0], text[1]);
    if (len == 0) {
        return 0;
    }
    text += len;
    for (;;) {
        c = *text;
        if (c >= 0xE9) {
            if (c == 0xFF) {
                break;
            }
            text++;
            switch (c) {
            case 0xFC:
                text += 12;
                break;
            case 0xFB:
                text += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                text += 4;
                break;
            case 0xF6:
                callBack = (MsfInsertCallBack)ctx->insertCallBack;
                if (callBack != NULL) {
                    result = callBack(ctx->msg, ctx->text, text[0] | (text[1] << 8), index++, &str);
                    if (result == 1) {
                        sprintf(buf, "%d", *(s32 *)str);
                        str = buf;
                    } else if (result != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        printable = func_00568F80(ctx, str, buf, column, &len, NULL);
                        func_005687D0(ctx, str, printable, len, &column, &width);
                        buf += len;
                        str += len;
                        if (ctx->attr & 0x10000000) {
                            register s32 used __asm__("$3") = width;
                            __asm__ ("" : "+r"(used));
                            if (ctx->unk1A8 < used) {
                                return 1;
                            }
                        }
                        if (func_00568C00(str[-len], str[1 - len]) != 0) {
                            return 0;
                        }
                    }
                }
                /* fall through */
            case 0xEC:
            case 0xF8:
            skip_arg:
                text += 2;
                break;
            case 0xEA:
            case 0xF3:
            case 0xF4:
                text += 1;
                break;
            case 0xFD:
            case 0xFE:
                return 0;
            }
        } else {
            printable = func_00568F80(ctx, text, tmp, column, &len, NULL);
            func_005687D0(ctx, text, printable, len, &column, &width);
            text += len;
            buf = tmp + len;
            if (ctx->attr & 0x10000000) {
                register s32 used __asm__("$3") = width;
                __asm__ ("" : "+r"(used));
                if (ctx->unk1A8 < used) {
                    return 1;
                }
            }
            if (func_00568C00(text[-len], text[1 - len]) != 0) {
                return 0;
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/n077/func_00568C00.c */
extern char *D_0059E1BC;
extern char *D_0059E1C0;
/* Kinsoku check: 1 if the one-byte character c0 is in the one-byte table, 2 if the Shift-JIS pair c0,c1 is in the two-byte table, else 0. */
s32 func_00568C00(u8 c0, u8 c1)
{
    s32 found;
    s32 isAnk;
    s32 isKanji;
    s32 i;

    found = 0;
    if (c0 >= 0xE9) {
        return 0;
    }
    isAnk = 0;
    if ((c0 >= 0x20 && c0 < 0x80) || (c0 >= 0xA0 && c0 < 0xE0)) {
        isAnk = 1;
    }
    if (isAnk == 1) {
        for (i = 0; D_0059E1BC[i] != 0; i++) {
            if (c0 == (u8)D_0059E1BC[i]) {
                found = 1;
                break;
            }
        }
    } else {
        isKanji = 0;
        if ((c0 >= 0x81 && c0 < 0xA0) || (c0 >= 0xE0 && c0 < 0xF0)) {
            isKanji = 1;
        }
        if (isKanji == 1) {
            for (i = 0; D_0059E1C0[i] != 0; i += 2) {
                if (c0 == (u8)D_0059E1C0[i] && c1 == (u8)D_0059E1C0[i + 1]) {
                    found = 2;
                    break;
                }
            }
        }
    }
    return found;
}

/* from ovl/sento/work/port/func_00568D00.c */
/* Expands an insert code (text[0..1]) through the insert callback into buf, wrapping lines; returns the end of the written text. */
u8 *func_00568D00(MsfMsgContext *ctx, u8 *text, u8 *buf, s32 limit, s32 index, s32 *count, s32 *blanks, s32 *column, s32 *width, s32 *line, s32 *full)
{
    u8 *str;
    u8 *cursor;
    s32 len;
    s32 result;
    s32 printable;
    s32 charWidth;
    s32 lineWidth;
    MsfInsertCallBack callBack;

    if (full != NULL) {
        *full = 0;
    }
    callBack = (MsfInsertCallBack)ctx->insertCallBack;
    if (callBack == NULL) {
        return buf;
    }
    result = callBack(ctx->msg, ctx->text, text[0] | (text[1] << 8), index, &str);
    text += 2;
    if (result == 1) {
        sprintf(buf, "%d", *(s32 *)str);
        str = buf;
    } else if (result != 0) {
        goto end;
    }
    cursor = str;
    while (*cursor != 0) {
        printable = func_00568F80(ctx, cursor, buf, *column, &len, blanks);
        *count += printable;
        charWidth = func_005687D0(ctx, str, printable, len, column, width);
        buf += len;
        str += len;
        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00568980(ctx, str - len, buf, *column, *width) != 0) {
            *buf++ = '\n';
            goto newline;
        }
        if (ctx->attr & 0x10000000) {
            lineWidth = *width;
            if (ctx->unk8A != 0) {
                lineWidth += 10;
            }
            if (ctx->unk1A8 < lineWidth) {
                *width = charWidth;
                str -= len;
                buf -= len;
        newline:
                *column = 0;
                *width = 0;
                if (func_00568740(ctx, str, line) == 0) {
                    if (*count >= ctx->unk88) {
                        ctx->flags |= 0x10000000;
                        if (func_00569090(ctx, (s32)text, 0xFF, NULL, NULL, NULL, NULL) == 0) {
                            return buf;
                        }
                        ctx->unkA4 = text;
                        ctx->unk18A = 1;
                    }
                    if (full != NULL) {
                set_full:
                        *full = 1;
                    }
                    break;
                }
            }
        }
        cursor = str;
        if (*count >= limit && full != NULL) {
            goto set_full;
        }
    }
end:
    return buf;
}

/* from ovl/sento/work/n077/func_00568F80.c */
/* Copies one character (1 byte ASCII/kana or 2 byte Shift-JIS) from src to dst, stores its length, counts blanks; returns 1 for a printable character. */
s32 func_00568F80(MsfMsgContext *ctx, u8 *src, u8 *dst, s32 x, s32 *len, s32 *blanks)
{
    u8 c = src[0];
    s32 isAnk;
    s32 isKanji;
    s32 printable;

    isAnk = 0;
    if ((c >= 0x20 && c < 0x80) || (c >= 0xA0 && c < 0xE0)) {
        isAnk = 1;
    }
    if (isAnk == 1) {
        if (dst != NULL) {
            dst[0] = c;
        }
        *len = isAnk;
        printable = 1;
        if (dst != NULL && dst[0] == ' ') {
            goto count_blank;
        }
    } else {
        isKanji = 0;
        if ((c >= 0x81 && c < 0xA0) || (c >= 0xE0 && c < 0xF0)) {
            isKanji = 1;
        }
        if (isKanji == 1) {
            if (dst != NULL) {
                dst[0] = c;
                dst[1] = src[1];
            }
            printable = 1;
            *len = 2;
            if (dst != NULL && ((dst[0] << 8) | dst[1]) == 0x8140) {
            count_blank:
                if (blanks != NULL) {
                    *blanks += 1;
                }
            }
        } else {
            if (dst != NULL) {
                dst[0] = c;
            }
            *len = 1;
            printable = 0;
        }
    }
    return printable;
}

/* from ovl/sento/work/n078/func_00569090.c */
/* Lays out message text up to `endCode` (or 0xFF): counts lines and returns the widest line (at most 0x1EA), or the character at letter index `endCode & 0x7FFFFFFF` when the sign bit is set. */
s32 func_00569090(MsfMsgContext *ctx, u8 *text, s32 endCode, s32 *linesOut, void *unused, s32 *indent, u8 **end)
{
    u8 buf[16];
    u8 *str;
    s32 len;
    s32 prev;
    s32 x;
    u8 *out;
    u32 c;
    u32 next;
    s32 n;
    s32 w;
    s32 limit;
    s32 extra;
    s32 lines;
    s32 page;
    s32 prevPage;
    s32 maxLines;
    s32 total;
    s32 insertIdx;
    s32 maxWidth;
    s32 counting;
    s32 count;
    s32 noCursor;
    s32 breakLine;
    s32 r;

    count = 0;
    maxLines = 0;
    prev = 0;
    insertIdx = 0;
    x = 0;
    maxWidth = 0;
    counting = 0;
    noCursor = 0;
    breakLine = 0;
    if (indent != NULL) {
        *indent = 0;
    }
    total = 0;
    page = 0;
    lines = 1;
    while (1) {
        c = *text;
        if (end != NULL) {
            *end = text;
        }
        if (c >= 0xE9) {
            if (c == endCode || c == 0xFF) {
                break;
            }
            text++;
            switch (c) {
            case 0xFC:
                text += 0xC;
                break;
            case 0xFB:
                text += 5;
                break;
            case 0xEE:
            case 0xF0:
            case 0xFA:
                text += 4;
                break;
            case 0xF6:
                if (linesOut != NULL && ctx->insertCallBack != NULL) {
                    r = ((MsfInsertFunc)ctx->insertCallBack)(ctx->msg, ctx->text, text[0] | (text[1] << 8), insertIdx++, &str);
                    out = (u8 *)&D_005ECB30;
                    if (r == 1) {
                        sprintf((char *)out, D_005CCD30, *(s32 *)str);
                        str = out;
                    } else if (r != 0) {
                        goto skip_arg;
                    }
                    while (*str != 0) {
                        n = func_00568F80(ctx, str, out, prev, &len, 0);
                        total += n;
                        if (counting) {
                            count += n;
                        }
                        if (n != 0 && (endCode & 0x80000000) && total - n == (endCode & 0x7FFFFFFF)) {
                            if (len == 1) {
                                return str[0];
                            }
                            return (str[0] << 8) | str[1];
                        }
                        w = func_005687D0(ctx, str, n, len, &prev, &x);
                        out += len;
                        str += len;
                        if ((ctx->attr & 0x10020000) == 0x10020000 && func_00568980(ctx, str - len, out, prev, x)) {
                            *out++ = '\n';
                            goto new_line;
                        }
                        if (ctx->attr & 0x10000000) {
                            limit = x;
                            if (page == 0 && indent != NULL) {
                                limit += *indent;
                            } else if ((ctx->attr & 0x1000) && indent != NULL) {
                                limit += *indent;
                            }
                            if (ctx->unk1A8 < limit) {
                                limit -= w;
                                if (maxWidth < limit) {
                                    maxWidth = limit;
                                    if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                                        *indent = 0;
                                    }
                                }
                                x = w;
                                str -= len;
                                out -= len;
                            new_line:
                                prev = 0;
                                lines++;
                                x = 0;
                            }
                        }
                    }
                }
                goto skip_arg;
            case 0xF3:
            case 0xF4:
                text += 1;
                noCursor = 1;
                break;
            case 0xFE:
                lines++;
                /* fallthrough */
            case 0xFD:
                prev = 0;
                x = 0;
                break;
            case 0xF2:
                if (indent != NULL) {
                    *indent = 10;
                }
                count = 0;
                counting = 1;
                break;
            case 0xF1:
                counting = 0;
                break;
            case 0xEC:
            case 0xF8:
            skip_arg:
                text += 2;
                break;
            case 0xEA:
                text += 1;
                break;
            }
        } else {
            out = buf;
            n = func_00568F80(ctx, text, out, prev, &len, 0);
            total += n;
            if (counting) {
                count += n;
            }
            if (n != 0 && endCode < 0 && total - n == (endCode & 0x7FFFFFFF)) {
                if (len == 1) {
                    return text[0];
                }
                return (text[0] << 8) | text[1];
            }
            w = func_005687D0(ctx, text, n, len, &prev, &x);
            text += len;
            out += len;
            if ((ctx->attr & 0x10020000) == 0x10020000 && func_00568980(ctx, text - len, out, prev, x)) {
                breakLine = 1;
                *out = '\n';
            } else if (ctx->attr & 0x10000000) {
                limit = x;
                if (page == 0 && indent != NULL) {
                    limit += *indent;
                } else if ((ctx->attr & 0x1000) && indent != NULL) {
                    limit += *indent;
                }
                if (ctx->unk1A8 < limit) {
                    limit -= w;
                    if (maxWidth < limit) {
                        maxWidth = limit;
                        if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                            *indent = 0;
                        }
                    }
                    lines++;
                    prev = 0;
                    x = 0;
                    text -= len;
                }
            }
        }
        extra = 0;
        next = *text;
        if (ctx->edcur.type != -1 && !noCursor && (next == 0xFF || next == 0xFD)) {
            x += 0x12;
        }
        if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
            extra = *indent;
        }
        if (maxWidth + extra < x) {
            maxWidth = x;
            if (page != 0 && indent != NULL && !(ctx->attr & 0x1000)) {
                *indent = 0;
            }
        }
        prevPage = page;
        if (ctx->lines < lines) {
            lines = ctx->lines;
            page++;
        }
        maxLines = (maxLines < lines) ? lines : maxLines;
        if (c == 0xFD) {
            lines = 1;
            page++;
        }
        if (ctx->attr & 0x1000) {
            if (count != 0 && page != prevPage) {
                lines = 2;
            }
        }
        if (breakLine) {
            prev = 0;
            breakLine = 0;
            lines++;
            x = 0;
        }
    }
    if (linesOut != NULL) {
        *linesOut = maxLines;
    }
    return (maxWidth < 0x1EB) ? maxWidth : 0x1EA;
}

/* from ovl/sento/work/n078/func_00569710.c */
/* Width in pixels of one character code (ASCII/kana or Shift-JIS) in the message's font, minus its kerning. */
s32 func_00569710(MsfMsgContext *ctx, s32 code)
{
    FsfFontInfo *font = FSF_GetCurrentImage(ctx->font)->info;
    u16 *table;
    u8 *kern;
    s32 width;

    if (!(code & 0xFF00)) {
        if (code < 0x80) {
            code -= 0x20;
        } else {
            code -= 0x40;
        }
        if (ctx->attr & 0x01000000) {
            code = FSA_as2sjtbl[code];
            goto shift_jis;
        }
        width = font->widthAS;
        if (code == 0x20) {
            width = ctx->spaceX;
        } else if (ctx->attr & 0x40000) {
            if (font->kernTableASOfs != 0) {
                kern = (u8 *)font + font->kernTableASOfs + code;
                width -= (*kern & 0xF) + (*kern >> 4);
            }
        }
    } else {
    shift_jis:
        width = font->widthSJ;
        if (code == 0x8140) {
            width = ctx->spaceY;
        } else if (ctx->attr & 0x40000) {
            if (font->kernTableSJOfs != 0) {
                table = (u16 *)((u8 *)font + font->kernTableSJOfs);
                code = FSF_BSearchSJ_asm(code, table + 1, table[0]);
                if (code >= 0) {
                    kern = (u8 *)table + (table[0] * 2 + 2) + code;
                    width -= (*kern & 0xF) + (*kern >> 4);
                }
            }
        }
    }
    return width;
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_00569848);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056A5A0);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056AB90);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056AC28);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056AFF8);

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056B0A8);

/* from ovl/sento/work/q0068/func_0056B160.c */
/* Select cursor animation: pulses the alpha of the cursor form's vertex colors along a cosine wave. */
void func_0056B160(MsfMsgContext *ctx, B3d2DDrawPrim *prim)
{
    MsfPgcurAnim *cur = &ctx->slcur;
    MsfColor *colors;
    s32 alpha;
    s32 i;

    switch (cur->phase) {
    case 0:
        cur->amp = 0x60;
        cur->speed = 0.09817475f;
        cur->frame = 0;
    case 1:
        alpha = (s32)(cur->amp - cur->amp * cosf(cur->speed * cur->frame++)) + 0x3F;
        for (i = 0; i < 4; i++) {
            ((MsfForm *)cur->obj)->elems->colors[i].a = alpha;
        }
        break;
    case 2:
        break;
    }
}

/* from ovl/sento/work/n081/EVPF_PakStart.c */
/* Builds the mouth-shape table of a message (one mouth/open nibble pair per character) and starts it for a character. */
void EVPF_PakStart(s32 charaNo, u8 *text, s32 arg2)
{
    EvpfPakData *pak;
    EvpfPakShape *shape;
    EvpfPakChar *ch;
    s32 len;
    s32 i;

    if (charaNo < 0 || text == NULL) {
        return;
    }
    pak = D_0059E1F8;
    len = (pak->count + 1) >> 1;
    shape = (EvpfPakShape *)&pak->code[pak->count];
    /* skip the speaker name up to its terminator */
    for (i = 0; i < 64 && *text != 0xFF && *text != 0xFE; i++) {
        text++;
    }
    text++;
    for (i = 0; i < len; i++) {
        ch = (EvpfPakChar *)text;
        if (i != 0 && !(((u8 *)shape)[i - 1] & 0xF0)) {
            shape[i].mouth = 1;
        } else {
            shape[i].mouth = ch->mouth;
        }
        if (shape[i].mouth == 0) {
            shape[i].open = 1;
        } else {
            shape[i].open = ch->open;
        }
        text++;
    }
    func_0056BA48(charaNo, pak, 1, arg2);
}

/* from ovl/sento/work/n081/EVPF_PakStartSnd.c */
/* Looks up sound code `code` in a pack table and starts the matching lip-sync pack for a character. */
s32 EVPF_PakStartSnd(s32 charaNo, EvpfPakSndTable *table, s32 code)
{
    s32 index;

    if (charaNo >= 0) {
        index = FSF_BSearchSJ_asm(code, &table->offset[table->count], table->count);
        if (index >= 0) {
            return func_0056BA48(charaNo, (u8 *)table + table->offset[index], 0, -1);
        }
    }
    return 0;
}

/* from ovl/sento/work/n081/EVPF_PakStop.c */
/* Stops the pack player: requests a soft stop (now == 0) or frees it at once. */
void EVPF_PakStop(s32 now)
{
    EvpfPakWork *work;

    if (D_0059E1C8 != NULL) {
        work = (EvpfPakWork *)D_0059E1C8->state;
        if (now == 0) {
            if (!(work->flags & 0x10000000)) {
                work->flags |= 0x20000000;
            }
        } else {
            func_0056BBE8(work->unkC);
            SYS_DelTask(D_0059E1C8);
            D_0059E1C8 = NULL;
        }
    }
}

/* from ovl/sento/work/n081/EVPF_PakPause.c */
/* Pauses (pause != 0) or resumes the running face/lip-sync pack player. */
void EVPF_PakPause(s32 pause)
{
    EvpfPakWork *work;

    if (D_0059E1C8 != NULL) {
        work = (EvpfPakWork *)D_0059E1C8->state;
        if (pause != 0) {
            work->flags |= 0x08000000;
            return;
        }
        work->flags &= ~0x08000000;
    }
}

/* from ovl/sento/work/port/EVPF_PakQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 EVPF_PakQuery(void)
{
    return D_0059E1C8 != NULL;
}

/* from ovl/sento/work/n081/EVPF_PachiStart.c */
/* Creates the character face animation ("pachi") task if it is not running yet. */
void EVPF_PachiStart(void)
{
    Task *task;

    if (D_0059E1CC == NULL) {
        task = SYS_RgstTask(func_0056CC08, 0x6B4, 1);
        memset(task->state, 0, 0x6B4);
        D_0059E1CC = task;
        func_0056C820();
    }
}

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

/* from ovl/sento/work/q0068/EVPF_PachiReset.c */
/* Adds the characters that appeared since the face task started: gives each new one with a face model a free face slot. */
void EVPF_PachiReset(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiFace *slot;
    LFaceAnimBuf *face;
    s16 list[32];
    s32 n;
    s32 charaNo;
    s32 handle;
    s32 found;
    s32 i;
    s32 j;
    s32 k;

    if (D_0059E1CC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    func_0(list);
    found = 0;
    for (n = 0; (charaNo = list[n]) >= 0; n++, found = 0) {
        for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
            if (work->chara[i].charaNo == charaNo) {
                found = 1;
                break;
            }
        }
        if (i == 12) {
            work->chara[12].charaNo = -1;
        }
        if (found || i >= 12) {
            continue;
        }
        handle = func_0(charaNo);
        if (handle < 0 || B3D_ModelGetFrame(handle, 12) == NULL) {
            continue;
        }
        chara = &work->chara[i];
        chara->charaNo = charaNo;
        chara->model = handle;
        chara[1].charaNo = -1;
        slot = &work->face[i];
        slot->faceNo = -1;
        /* find a face handle no other slot uses */
        for (j = 0; j < 12; j++) {
            found = 0;
            for (k = 0; k < 12 && work->chara[k].charaNo >= 0; k++) {
                if (work->face[k].faceNo == j) {
                    found = 1;
                    break;
                }
            }
            if (!found) {
                slot->faceNo = j;
                break;
            }
        }
        if (slot->faceNo < 0) {
            slot->faceNo = 0;
            return;
        }
        slot->state = 0;
        slot->unk6 = 0;
        face = (LFaceAnimBuf *)func_0(slot->faceNo);
        ((void (*)(s32))func_0)(slot->faceNo); /* unresolved import, returns nothing */
        face->handle = work->chara[i].model;
        B3D_GetModel(face->handle)->unk54 = (s32)func_0;
        for (k = 7; k >= 0; k--) {
            face->joint[k + 6].flags = 0xC0000000;
        }
        face->joint[14].rotTo = D_005CD138[0];
        face->joint[15].rotTo = D_005CD138[1];
        face->joint[16].rotTo = D_005CD138[2];
    }
}

/* from ovl/sento/work/n081/EVPF_PachiCharaFaceStart.c */
/* Starts a face animation on a character: wakes it and looks up the animation for the voice code. */
void EVPF_PachiCharaFaceStart(s32 charaNo, s32 wait, s32 face, s32 code)
{
    EvpfPachiWork *work;
    s32 i;
    s32 j;

    if (D_0059E1CC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            EVPF_PachiCharaSleep(charaNo, wait, 1);
            code += 0x1324;
            work->face[i].flags = (work->face[i].flags | 0x2000) & ~0x1000;
            work->face[i].face = face;
            work->face[i].anime = 0;
            for (j = 0; D_0059E208[j].code >= 0; j++) {
                if (D_0059E208[j].code == code) {
                    work->face[i].anime = D_0059E208[j].anime;
                    break;
                }
            }
            work->face[i].unk10 = 0;
            return;
        }
    }
}

/* from ovl/sento/work/q0068/EVPF_PachiCharaSleep.c */
/* Puts a character's blink/face animation to sleep (sleep != 0, for `time`) or wakes it up. */
void EVPF_PachiCharaSleep(s32 charaNo, s32 time, s32 sleep)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_0059E1CC != NULL) {
        work = (EvpfPachiWork *)D_0059E1CC->state;
        for (i = 0; i < 12; i++) {
            if (charaNo == work->chara[i].charaNo) {
                if (sleep != 0) {
                    if (work->face[i].flags & 0x4000) {
                        return;
                    }
                    work->face[i].wait = time;
                    work->face[i].flags |= 0x8000;
                } else {
                    work->face[i].state = 5;
                    work->face[i].flags &= 0x3FFF;
                }
                return;
            }
        }
    }
}

/* from ovl/sento/work/q0068/EVPF_PachiCharaGetStat.c */
/* Returns whether a character's face animation is busy (1 also when the character is not found). */
s32 EVPF_PachiCharaGetStat(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;
    s32 busy;

    if (D_0059E1CC == NULL) {
        return 1;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            busy = work->face[i].flags & 0x4000;
            return busy != 0;
        }
    }
    return 1;
}

/* from ovl/sento/work/q0068/EVPF_PachiGetHandle.c */
/* Returns the face-animation handle of a character, or -1. */
s32 EVPF_PachiGetHandle(s32 charaNo)
{
    EvpfPachiWork *work;
    s32 i;

    if (D_0059E1CC == NULL) {
        return -1;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            return work->face[i].faceNo;
        }
    }
    return -1;
}

/* from ovl/sento/work/q0068/func_0056BA48.c */
/* Starts the lip-sync pack `data` on a character's face model; returns its frame count (0 on failure). */
s32 func_0056BA48(s32 charaNo, void *data, s32 mode, s32 arg3)
{
    EvpfPakData *pak = (EvpfPakData *)data;
    EvpfPachiWork *pachi;
    EvpfPakWork *work;
    EvpfPakModel *model;
    EvpfPakMorph *morph;
    Task *task;
    s32 handle;
    s32 i;
    s32 ch;

    handle = -1;
    if (D_0059E1CC == NULL) {
        return 0;
    }
    pachi = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == pachi->chara[i].charaNo) {
            if ((s16)pachi->face[i].anime == -1) {
                return 0;
            }
            handle = pachi->face[i].faceNo;
            break;
        }
    }
    if (handle < 0) {
        return 0;
    }
    if (D_0059E1C8 == NULL) {
        task = SYS_RgstTask(func_0056BC28, 0x50, 1);
        memset(task->state, 0, 0x50);
        D_0059E1C8 = task;
    }
    work = (EvpfPakWork *)D_0059E1C8->state;
    work->data = pak;
    work->speed = (f32)pak->frames / pak->rate;
    work->unkC = handle;
    work->charaNo = charaNo;
    work->unk4A = arg3;
    work->flags = 0x80000000;
    work->unk8 = 0;
    work->unk4C = 0;
    if (mode != 0) {
        work->flags = 0xC0000000;
    }
    model = (EvpfPakModel *)func_0(work->unkC);
    morph = model->morph;
    for (ch = 0; ch < 4; ch++, morph++) {
        if (ch == 0) {
            morph->flags = 0xA0000000;
        } else {
            morph->flags = 0xC0000000;
        }
    }
    return pak->frames;
}

/* from ovl/sento/work/n082/func_0056BBE8.c */
/* Clears the four lip-sync morph channels of a model. */
void func_0056BBE8(s32 handle)
{
    EvpfPakModel *model;
    s32 i;

    model = (EvpfPakModel *)func_0(handle);
    for (i = 3; i >= 0; i--) {
        model->morph[i].flags = 0;
    }
}

/* from ovl/sento/work/q0069/func_0056BC28.c */
/* Lip-sync pack player task: steps the mouth-shape track and blends the face model's morph channels. */
void func_0056BC28(Task *task)
{
    RtQuatSlerpCache cache;
    EvpfPakWork *work;
    EvpfPakData *data;
    EvpfPakModel *model;
    EvpfPakMorph *morph;
    B3dQuat *quat;
    B3dV3d *vec;
    EvpfPachiWork *pachi;
    u16 *code;
    u8 *shape;
    f32 duration;
    f32 time;
    f32 t;
    s32 hasHead;
    s32 count;
    s32 seg;
    s32 half;
    s32 i;
    s32 fromShape;
    s32 toShape;
    u16 charaNo;
    u16 base;
    f32 rate;

    work = (EvpfPakWork *)task->state;
    data = (EvpfPakData *)work->data;
    if (!(work->flags & 0x80000000)) {
        return;
    }
    hasHead = func_0056CAB8(work->charaNo, 0x10) != NULL;
    charaNo = work->charaNo;
    if (work->flags & 0x08000000) {
        if (!hasHead) {
            morph = ((EvpfPakModel *)func_0(work->unkC))->morph;
            morph->qFrom = D_005CCED8[0];
            morph->qTo = D_005CCED8[0];
            morph->time = morph->duration = 1.0f;
            for (i = 0; i < 3; i++) {
                morph = &((EvpfPakModel *)func_0(work->unkC))->morph[i + 1];
                morph->vFrom = D_005CCF58[0][i];
                morph->vTo = D_005CCF58[0][i];
                morph->time = morph->duration = 1.0f;
            }
        }
        return;
    }
    if (!(work->flags & 0x02000000) && D_0059E1CC != NULL) {
        pachi = (EvpfPachiWork *)D_0059E1CC->state;
        for (i = 0; i < 12; i++) {
            if ((s16)charaNo == pachi->chara[i].charaNo) {
                pachi->face[i].flags |= 0x1000;
                base = pachi->face[i].anime;
                work->unk4C = base;
                if ((s16)base == -1) {
                    work->unk4C = 0;
                }
                work->flags |= 0x02000000;
                break;
            }
        }
    }
    if (!(work->flags & 0x10000000)) {
        rate = data->rate;
        if (work->speed <= work->unk8) {
            code = data->code;
            seg = data->count - 2;
        } else {
            count = data->count;
            seg = 0;
            i = 0;
            code = data->code;
            for (; i < count; i++) {
                time = code[i] / rate;
                if (work->unk8 <= time) {
                    break;
                }
                seg = i;
            }
            if (seg > data->count - 2) {
                seg = data->count - 2;
            }
        }
        duration = (data->code[seg + 1] - data->code[seg]) / rate;
        time = work->unk8 - data->code[seg] / rate;
        shape = (u8 *)&data->code[data->count];
        half = seg / 2;
        if (!(seg & 1)) {
            fromShape = shape[half] & 0xF;
            toShape = shape[half] >> 4;
        } else {
            fromShape = shape[half] >> 4;
            toShape = shape[half + 1] & 0xF;
        }
    } else {
        duration = work->speed;
        time = work->unk8;
    }
    if (!hasHead) {
        work->flags |= 1;
    }

    /* head rotation channel */
    model = (EvpfPakModel *)func_0(work->unkC);
    morph = &model->morph[0];
    if (!(work->flags & 1)) {
        RtQuatSetupSlerpCache(&morph->qFrom, &morph->qTo, &cache);
        RtQuatSlerpMacro(&work->quat, &morph->qFrom, &morph->qTo, morph->time / morph->duration, &cache);
    }
    if (work->flags & 0x10000000) {
        quat = func_0056CAB8(work->charaNo, 0x10);
        morph->qFrom = work->quat;
        if (quat != NULL) {
            morph->qTo = *quat;
        } else {
            morph->qTo = D_005CCED8[0];
        }
    } else {
        if (!(work->flags & 1)) {
            morph->qFrom = work->quat;
        } else {
            morph->qFrom = D_005CCED8[fromShape + work->unk4C];
        }
        morph->qTo = D_005CCED8[toShape + work->unk4C];
    }
    morph->duration = duration;
    morph->time = time;
    t = time / duration;
    if (work->flags & 0x20000000) {
        RtQuatSetupSlerpCache(&morph->qFrom, &morph->qTo, &cache);
        RtQuatSlerpMacro(&work->quat, &morph->qFrom, &morph->qTo, t, &cache);
    }

    /* mouth morph channels */
    for (i = 0; i < 3; i++) {
        morph = &((EvpfPakModel *)func_0(work->unkC))->morph[i + 1];
        if (!(work->flags & 1)) {
            f32 s = morph->time / morph->duration;

            PAK_V3D_LERP(&work->vec[i], &morph->vFrom, &morph->vTo, s);
        }
        if (work->flags & 0x10000000) {
            vec = func_0056CAB8(work->charaNo, i + 0x11);
            morph->vFrom = work->vec[i];
            if (vec != NULL) {
                morph->vTo = *vec;
            } else {
                morph->vTo = D_005CCF58[0][i];
            }
        } else {
            if (!(work->flags & 1)) {
                morph->vFrom = work->vec[i];
            } else {
                morph->vFrom = D_005CCF58[fromShape + work->unk4C][i];
            }
            morph->vTo = D_005CCF58[toShape + work->unk4C][i];
        }
        morph->duration = duration;
        morph->time = time;
        if (work->flags & 0x20000000) {
            PAK_V3D_LERP(&work->vec[i], &morph->vFrom, &morph->vTo, t);
        }
    }

    work->unk8 += (s32)B3D_GetVSyncInterval() / 60.0f;
    if (work->speed < work->unk8) {
        if (work->flags & 0x10000000) {
            if (func_0056CAB8(work->charaNo, 0x10) == NULL) {
                func_0056BBE8(work->unkC);
            }
            SYS_DelTask(D_0059E1C8);
            D_0059E1C8 = NULL;
            return;
        }
        work->unk8 = work->speed;
        if (work->flags & 0x40000000) {
            work->unk8 = 0.0f;
        } else if (!(work->flags & 0x30000000)) {
            EVPF_PakStop(0);
            return;
        }
    }
    if (!(work->flags & 1)) {
        work->flags |= 1;
    }
    if (work->flags & 0x20000000) {
        work->flags = (work->flags & ~0x20000000) | 0x10000000;
        work->speed = 5.0f / data->rate;
        work->unk8 = 0.0f;
    }
}

/* from ovl/sento/work/q0070/func_0056C820.c */
/* Collects the characters that have a face model and sets up their face animation slots. */
void func_0056C820(void)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiFace *slot;
    LFaceAnimBuf *face;
    s16 list[32];
    s32 charaNo;
    s32 handle;
    s32 i;
    s32 j;

    if (D_0059E1CC == NULL) {
        return;
    }
    work = (EvpfPachiWork *)D_0059E1CC->state;
    func_0(list);
    chara = work->chara;
    for (i = 0; i < 12; i++) {
        charaNo = list[i];
        if (charaNo < 0) {
            chara->charaNo = -1;
            break;
        }
        handle = func_0(charaNo);
        if (handle >= 0 && B3D_ModelGetFrame(handle, 12) != NULL) {
            chara->charaNo = charaNo;
            chara->model = handle;
            chara++;
        }
    }
    if (i == 12) {
        work->chara[12].charaNo = -1;
    }
    slot = work->face;
    chara = work->chara;
    for (i = 0; i < 12 && chara->charaNo >= 0; i++, chara++, slot++) {
        slot->faceNo = i;
        slot->state = 0;
        slot->unk6 = 0;
        face = (LFaceAnimBuf *)func_0(i);
        ((void (*)(s32))func_0)(slot->faceNo); /* unresolved import, returns nothing */
        face->handle = chara->model;
        B3D_GetModel(face->handle)->unk54 = (s32)func_0;
        for (j = 7; j >= 0; j--) {
            face->joint[j + 6].flags = 0xC0000000;
        }
        face->joint[14].rotTo = D_005CD138[0];
        face->joint[15].rotTo = D_005CD138[1];
        face->joint[16].rotTo = D_005CD138[2];
    }
}

/* from ovl/sento/work/q0070/func_0056CA10.c */
/* Detaches the face animation callback from every registered character model. */
void func_0056CA10(void)
{
    EvpfPachiWork *work = (EvpfPachiWork *)D_0059E1CC->state;
    s32 i;

    for (i = 0; i < 12 && work->chara[i].charaNo >= 0; i++) {
        LFaceAnimBuf *face = (LFaceAnimBuf *)func_0(work->face[i].faceNo);
        s32 model = face->handle;

        func_0(work->face[i].faceNo);
        face->handle = model;
        B3D_GetModel(model)->unk54 = 0;
    }
}

/* from ovl/sento/work/q0070/func_0056CAB8.c */
/* Decodes key `key` of a character's face animation: a rotation (B3dQuat) or a position (B3dV3d), or NULL. */
void *func_0056CAB8(s32 charaNo, s32 key)
{
    EvpfPachiWork *work;
    EvpfPachiKey *entry;
    u8 *anim;
    s16 *value;
    s32 i;

    work = (EvpfPachiWork *)D_0059E1CC->state;
    for (i = 0; i < 12; i++) {
        if (charaNo == work->chara[i].charaNo) {
            anim = (u8 *)work->face[i].face;
            if (anim == NULL) {
                return NULL;
            }
            entry = (EvpfPachiKey *)(anim + (key * 8 + 0x10));
            value = (s16 *)(anim + entry->offset + entry->index * 2);
            if (entry->isPos == 0) {
                /* the original set the quaternion through a do { } while (0) macro */
                do {
                    D_005ED000.real = value[4] * (1.0f / 16384.0f);
                    D_005ED000.imag.x = value[1] * (1.0f / 16384.0f);
                    D_005ED000.imag.y = value[2] * (1.0f / 16384.0f);
                    D_005ED000.imag.z = value[3] * (1.0f / 16384.0f);
                } while (0);
                return &D_005ED000;
            }
            D_005ED010.x = value[1] * (1.0f / 16384.0f);
            D_005ED010.y = value[2] * (1.0f / 16384.0f);
            D_005ED010.z = value[3] * (1.0f / 16384.0f);
            return &D_005ED010;
        }
    }
    return NULL;
}

/* from ovl/sento/work/q0070/func_0056CC08.c */
/* Face animation task: drives each character's blinking (eye node blend) and drops characters whose model is gone. */
void func_0056CC08(Task *task)
{
    EvpfPachiWork *work;
    EvpfPachiChara *chara;
    EvpfPachiFace *slot;
    LFaceAnimBuf *face;
    LFaceAnimJoint *node;
    LFaceAnimJoint *joint;
    B3dModel *model;
    s32 closeFrom;
    s32 closeTo;
    u16 flags;
    s32 i;
    s32 j;

    work = (EvpfPachiWork *)task->state;
    slot = work->face;
    chara = work->chara;
    for (i = 0; i < 12; i++, slot++, chara++) {
        closeFrom = 0;
        closeTo = 0;
        face = (LFaceAnimBuf *)func_0(slot->faceNo);
        if (chara->charaNo < 0) {
            break;
        }
        model = B3D_GetModel(face->handle);
        if (model->clump != NULL && B3D_ModelGetFrame(face->handle, 12) != NULL) {
            if (model->unk54 == 0) {
                model->unk54 = (s32)func_0;
            }
        } else {
            chara->charaNo = -2;
            slot->state = 0;
            slot->flags = 0;
            continue;
        }
        flags = slot->flags;
        if (flags & 0x4000) {
            if (flags & 0x2000) {
                func_0056D218(chara, slot);
            }
            continue;
        }
        if (flags & 0x8000) {
            if (slot->state == 0 || slot->state == 4) {
                slot->flags = (flags & 0x7FFF) | 0x4000;
                slot->state = 0;
                continue;
            }
        }
        if (slot->state == 0 || slot->state == 4) {
            if ((s16)slot->anime == -1) {
                continue;
            }
        }
        switch (slot->state) {
        case 0:
            slot->unk6 = (RND_Godo0() >> 1) % 150 + 1;
            slot->state = 4;
            /* fallthrough */
        case 4:
            if (--slot->unk6 != 0xFFFF) {
                break;
            }
            for (j = 0; j < 8; j++) {
                face->joint[j + 6].time = 0;
            }
            slot->state = 1;
            /* fallthrough */
        case 1:
            closeFrom = 0;
            closeTo = 1;
            node = &face->joint[6];
            if (!(node->time < node->duration)) {
                slot->state = 2;
            }
            break;
        case 2:
            for (j = 0; j < 8; j++) {
                face->joint[j + 6].time = 0;
            }
            slot->state = 3;
            /* fallthrough */
        case 3:
            closeFrom = 1;
            closeTo = 0;
            node = &face->joint[6];
            if (!(node->time < node->duration)) {
                slot->state = 0;
            }
            break;
        case 5:
            for (j = 0; j < 8; j++) {
                joint = &face->joint[j + 6];
                chara->pos[j] = joint->posTo;
                joint->time = 0;
            }
            slot->state = 0;
            break;
        }
        for (j = 0; j < 8; j++) {
            node = &face->joint[j + 6];
            if (closeFrom == 0) {
                node->posFrom = chara->pos[j];
            } else {
                node->posFrom = D_005CD078[1][j];
            }
            if (closeTo == 0) {
                node->posTo = chara->pos[j];
            } else {
                node->posTo = D_005CD078[1][j];
            }
            if (func_0056D518(face, node, j + 12, closeFrom, closeTo) == 0) {
                chara->charaNo = -2;
                slot->state = 0;
                slot->flags = 0;
                break;
            }
            node->duration = 0.1f;
            node->time += 1.0f / 30.0f;
            if (node->time > 0.1f) {
                node->time = 0.1f;
            }
        }
    }
    for (i = 0; i < 12 && work->chara[i].charaNo != -1; i++) {
        if (work->chara[i].charaNo == -2) {
            for (j = i; j < 12; j++) {
                *(work->chara + j) = *(work->chara + j + 1);
                *(work->face + j) = *(work->face + j + 1);
            }
            i--;
        }
    }
}

INCLUDE_ASM("ovl/sento/asm/nonmatchings/sento", func_0056D218);

/* from ovl/sento/work/port/func_0056D518.c */
s32 func_0056D518(LFaceAnimBuf *face, LFaceAnimJoint *joint, s32 node, s32 scaleFrom, s32 scaleTo)
{
    B3dRwFrame *frame = B3D_ModelGetFrame(face->handle, node);
    s32 count;
    s32 i;
    if (frame == NULL) return 0;
    count = RwFrameGetUserDataArrayCount(frame);
    for (i = 0; i < count; i++) {
        void *data = RwFrameGetUserDataArray(frame, i);
        if (strcmp(RpUserDataArrayGetName(data), "eyescale") == 0) {
            f32 x = RpUserDataArrayGetReal(data, 0);
            f32 y = RpUserDataArrayGetReal(data, 1);
            f32 z = RpUserDataArrayGetReal(data, 2);
            if (scaleFrom && joint->posFrom.x < 0.0f) {
                joint->posFrom.x *= x;
                joint->posFrom.y *= y;
                joint->posFrom.z *= z;
            }
            if (scaleTo && joint->posTo.x < 0.0f) {
                joint->posTo.x *= x;
                joint->posTo.y *= y;
                joint->posTo.z *= z;
            }
        }
    }
    return 1;
}

/* from ovl/sento/work/n085/SEB_InitBg.c */
/* Selects the battle background whose light colours SEB_DrawBg uses. */
void SEB_InitBg(s16 bgNo)
{
    D_005ED020 = bgNo;
}

/* from ovl/sento/work/n085/SEB_DrawBg.c */
/* Sets up the battle background's three lights (ambient, directional, fill) for the current background. */
void SEB_DrawBg(void)
{
    B3dLightSlot *light;
    B3dV3d *pos;

    B3D_MakeLight(0, 0);
    light = B3D_GetLight(0);
    light->unk8 = 0;
    light->unkA |= 5;
    light->unk18 = D_0059E218[D_005ED020].r;
    light->unk19 = D_0059E218[D_005ED020].g;
    light->unk1A = D_0059E218[D_005ED020].b;
    light->unk1B = D_0059E218[D_005ED020].a;
    light->unkC = 0.0f;
    *(f32 *)light->pad10 = 0.0f;

    B3D_MakeLight(1, 1);
    light = B3D_GetLight(1);
    light->unk8 = 0;
    light->unkA |= 3;
    B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, D_0059E2F8[D_005ED020].quat[0], D_0059E2F8[D_005ED020].quat[1],
                            D_0059E2F8[D_005ED020].quat[2], D_0059E2F8[D_005ED020].quat[3]);
    pos = &((B3dMatrix *)light->unk14)->pos;
    pos->x = D_0059E2F8[D_005ED020].pos[0];
    pos->y = D_0059E2F8[D_005ED020].pos[1];
    pos->z = D_0059E2F8[D_005ED020].pos[2];
    light->unk18 = D_0059E2F8[D_005ED020].lightColor.r;
    light->unk19 = D_0059E2F8[D_005ED020].lightColor.g;
    light->unk1A = D_0059E2F8[D_005ED020].lightColor.b;
    light->unk1B = D_0059E2F8[D_005ED020].lightColor.a;
    light->unkC = 0.0f;
    *(f32 *)light->pad10 = 0.0f;

    B3D_MakeLight(0, 2);
    light = B3D_GetLight(2);
    light->unk8 = 0;
    light->unkA |= 3;
    light->unk18 = D_0059E2F8[D_005ED020].fillColor.r;
    light->unk19 = D_0059E2F8[D_005ED020].fillColor.g;
    light->unk1A = D_0059E2F8[D_005ED020].fillColor.b;
    light->unk1B = D_0059E2F8[D_005ED020].fillColor.a;
    light->unkC = 0.0f;
    *(f32 *)light->pad10 = 0.0f;
}

/* from ovl/sento/work/n085/SEB_EndBg.c */
/* Deletes the battle background scene, its texture dictionary and its three lights. */
void SEB_EndBg(void)
{
    B3D_DelScene(0);
    B3D_DelTextureDictionary(0x42);
    B3D_DelLight(0);
    B3D_DelLight(1);
    B3D_DelLight(2);
}

/* from ovl/sento/work/q0071/SEB_KyoseiEndBg.c */
/* Forced shutdown of the battle background: deletes its scene, texture dictionary and the three lights. */
void SEB_KyoseiEndBg(void)
{
    B3D_DelScene(0);
    B3D_DelTextureDictionary(0x42);
    B3D_DelLight(0);
    B3D_DelLight(1);
    B3D_DelLight(2);
}

/* from ovl/sento/work/n085/SEB_SetBgLightColor.c */
/* Sets the colour of the background's ambient light (light 0). */
void SEB_SetBgLightColor(u8 r, u8 g, u8 b, u8 a)
{
    B3dLightSlot *light;

    light = B3D_GetLight(0);
    light->unk18 = r;
    light->unk19 = g;
    light->unk1A = b;
    light->unk1B = a;
}

/* from ovl/sento/work/n085/SEB_ResetBgLightColor.c */
/* Restores the background's ambient light (light 0) to the current background's default colour. */
void SEB_ResetBgLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(0);
    light->unk18 = D_0059E218[D_005ED020].r;
    light->unk19 = D_0059E218[D_005ED020].g;
    light->unk1A = D_0059E218[D_005ED020].b;
    light->unk1B = D_0059E218[D_005ED020].a;
}

/* from ovl/sento/work/n085/SEB_GetBgLightColor.c */
/* Returns the current colour of the background's ambient light (light 0). */
B3dRGBA SEB_GetBgLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(0);
    return *(B3dRGBA *)&light->unk18;
}

/* from ovl/sento/work/n086/SEB_SetModelLightColor.c */
/* Sets the color of the battle models' light (light 2). */
void SEB_SetModelLightColor(u8 r, u8 g, u8 b, u8 a)
{
    B3dLightSlot *light;

    light = B3D_GetLight(2);
    light->unk18 = r;
    light->unk19 = g;
    light->unk1A = b;
    light->unk1B = a;
}

/* from ovl/sento/work/n086/SEB_ResetModelLightColor.c */
/* Restores the battle models' light (light 2) to the current background's fill color. */
void SEB_ResetModelLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(2);
    light->unk18 = D_0059E2F8[D_005ED020].fillColor.r;
    light->unk19 = D_0059E2F8[D_005ED020].fillColor.g;
    light->unk1A = D_0059E2F8[D_005ED020].fillColor.b;
    light->unk1B = D_0059E2F8[D_005ED020].fillColor.a;
}

/* from ovl/sento/work/q0071/SEB_GetModelLightColor.c */
/* Returns the current color of the battle models' light (light 2). */
B3dRGBA SEB_GetModelLightColor(void)
{
    B3dLightSlot *light;

    light = B3D_GetLight(2);
    return *(B3dRGBA *)&light->unk18;
}

/* from ovl/sento/work/q0071/SEC_InitCamera.c */
/* Creates the battle camera (camera 3) with default placement and lens, and clears the camera work and the registered-camera table. */
void SEC_InitCamera(void)
{
    SecCamera *camera;
    B3dV3d *pos;
    s32 i;
    s64 none; /* "no entry" marker; 64-bit so the 32-bit -1 stores do not share its register */

    none = -1;
    B3D_CreateCamera(3);
    camera = B3D_GetCamera(3);
    camera->unk11 = 0;
    camera->unk12 = none;
    camera->unk20 = 0xE;
    B3D_QuatConvertToMatrix(camera->matrix, 0.0f, 0.0f, 0.0f, 0.0f);
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    camera->unk22 = none;
    *(f32 *)&camera->animFrame = 0.0f;
    camera->animDuration = 0.0f;
    *(f32 *)&camera->unk2C = 0.0f;
    camera->animSpeed = 0.0f;
    camera->unk34 = 1.0f;
    camera->unk38 = 1000.0f;
    camera->unk3C = tan(54.432 * 3.1415927f / 180.0 * 0.5);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
    D_005ED02C = NULL;
    D_005ED038 = 0;
    D_005ED034 = 0;
    D_005ED130 = -1;
    D_005ED138 = -1;
    D_005ED13C = -1;
    D_005ED140 = -1;
    D_005ED144 = -1;
    D_005ED148 = -1;
    D_005ED14C = -1;
    D_005ED150 = -1;
    D_005ED154 = 0;
    for (i = 0; i < 20; i++) {
        D_005ED040[i].dataNo = -1;
        D_005ED040[i].cameraNo = -1;
        D_005ED040[i].unk7 = none;
        D_005ED040[i].loaded = none;
        D_005ED040[i].kind = none;
        D_005ED040[i].unk9 = none;
    }
}

/* from ovl/sento/work/n086/SEC_EndCamera.c */
/* Releases the battle camera (camera 3), its animation and its camera task. */
void SEC_EndCamera(void)
{
    B3dCamera *camera;

    camera = B3D_GetCamera(3);
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
    }
    if (D_005ED02C != NULL) {
        SYS_DelTask(D_005ED02C);
        D_005ED02C = NULL;
    }
    B3D_DelCamera(3);
}

/* from ovl/sento/work/port/SEC_KyoseiEndCamera.c */
/* Removes the fade task and its resources. */
void SEC_KyoseiEndCamera(void)
{
    SEC_SetCameraNoScene();
}

/* from ovl/sento/work/q0072/SEC_RgstCameraData.c */
/* Picks the battle camera for an action of the given kind and registers it in a free camera slot. */
void SEC_RgstCameraData(u16 kind, u16 atk, u16 def, s16 unit, s8 mode)
{
    s32 idx;
    s32 rnd;
    s32 cam;
    s32 atkType;
    s32 defType;
    s8 unitCam;
    s8 unitCamEx;

    idx = func_00570998(-1);
    D_005ED040[idx].kind = kind;
    D_005ED040[idx].loaded = 0;
    D_005ED040[idx].unk9 = 0;
    D_005ED040[idx].unk7 = -1;
    switch (kind) {
    case 21:
        mode = 1;
    case 0:
        if (func_00570F58(1, atk) == 1 || func_00570F58(1, def) == 1) {
            rnd = RND_Godo0() >> 30;
            cam = func_00570A70(kind, atk, unit);
            if (cam == -1) {
                if (atk < 6) {
                    D_005ED040[idx].cameraNo = rnd + 0x51;
                } else {
                    D_005ED040[idx].cameraNo = rnd + 0x6F;
                }
            } else {
                D_005ED040[idx].cameraNo = cam;
            }
            D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        } else {
            if (mode == 1 || mode == 3) {
                rnd = 10;
            } else if (mode == 2) {
                rnd = ((RND_Godo0() >> 8) * 10) >> 24;
            } else {
                rnd = 0;
            }
            if (rnd < 7) {
                D_005ED040[idx].cameraNo = -1;
                D_005ED040[idx].dataNo = -1;
            } else {
                rnd = RND_Godo0() >> 30;
                if (atk < 6) {
                    D_005ED040[idx].cameraNo = rnd + 0x51;
                    D_005ED040[idx].dataNo = D_0059EAB8[rnd + 0x51].dataNo;
                } else {
                    cam = func_00570A70(kind, atk, unit);
                    if (cam == -1) {
                        D_005ED040[idx].cameraNo = rnd + 0x6F;
                    } else {
                        D_005ED040[idx].cameraNo = cam;
                    }
                    D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
                }
            }
        }
        break;
    case 22:
        mode = 1;
    case 1:
        if (func_00570F58(1, atk) == 1 || func_00570F58(1, def) == 1) {
            rnd = RND_Godo0() >> 31;
            switch (atk) {
            case 0: atkType = 2; break;
            case 1: atkType = 0; break;
            case 2: atkType = 1; break;
            case 6: atkType = 9; break;
            case 7: atkType = 7; break;
            case 8: atkType = 6; break;
            case 9: atkType = 8; break;
            case 10: atkType = 10; break;
            }
            switch (def) {
            case 0: defType = 2; break;
            case 1: defType = 0; break;
            case 2: defType = 1; break;
            case 6: defType = 9; break;
            case 7: defType = 7; break;
            case 8: defType = 6; break;
            case 9: defType = 8; break;
            case 10: defType = 10; break;
            }
            switch (atkType) {
            case 0:
                D_005ED040[idx].cameraNo = (s16)(defType + 0xF) + rnd * 5;
                break;
            case 1:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x19) + rnd * 5;
                break;
            case 2:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x23) + rnd * 5;
                break;
            case 6:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x33) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 7:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x39) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 8:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x3F) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 9:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x45) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 10:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x4B) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            }
            D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        } else {
            if (mode == 1 || mode == 3) {
                rnd = 10;
            } else if (mode == 2) {
                rnd = ((RND_Godo0() >> 8) * 10) >> 24;
            } else {
                rnd = 0;
            }
            if (rnd < 7) {
                D_005ED040[idx].cameraNo = -1;
                D_005ED040[idx].dataNo = -1;
                break;
            }
            rnd = RND_Godo0() >> 31;
            switch (atk) {
            case 0: atkType = 2; break;
            case 1: atkType = 0; break;
            case 2: atkType = 1; break;
            case 6: atkType = 9; break;
            case 7: atkType = 7; break;
            case 8: atkType = 6; break;
            case 9: atkType = 8; break;
            case 10: atkType = 10; break;
            }
            switch (def) {
            case 0: defType = 2; break;
            case 1: defType = 0; break;
            case 2: defType = 1; break;
            case 6: defType = 9; break;
            case 7: defType = 7; break;
            case 8: defType = 6; break;
            case 9: defType = 8; break;
            case 10: defType = 10; break;
            }
            switch (atkType) {
            case 0:
                D_005ED040[idx].cameraNo = (s16)(defType + 0xF) + rnd * 5;
                break;
            case 1:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x19) + rnd * 5;
                break;
            case 2:
                D_005ED040[idx].cameraNo = (s16)(defType + 0x23) + rnd * 5;
                break;
            case 6:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x33) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 7:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x39) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 8:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x3F) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 9:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x45) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            case 10:
                cam = func_00570A70(kind, atk, unit);
                if (cam == -1) {
                    D_005ED040[idx].cameraNo = (s16)(defType + 0x4B) + rnd * 3;
                } else {
                    D_005ED040[idx].cameraNo = cam;
                }
                break;
            }
            D_005ED040[idx].dataNo = D_0059EAB8[D_005ED040[idx].cameraNo].dataNo;
        }
        break;
    case 13:
        if (atk >= 6 && (cam = func_00570A70(kind, atk, unit)) != -1) {
            D_005ED040[idx].cameraNo = cam;
            D_005ED040[idx].dataNo = D_0059EAB8[(s16)cam].dataNo;
        } else if (atk < 6) {
            unitCam = D_005A2950[unit];
            if (unitCam != -1) {
                D_005ED040[idx].cameraNo = D_005A2870[unitCam].cameraNo;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)D_005A2870[unitCam].cameraNo].dataNo;
            } else {
                D_005ED040[idx].dataNo = unitCam;
                D_005ED040[idx].cameraNo = unitCam;
            }
        } else {
            unitCamEx = D_005A2950[unit];
            if (unitCamEx != -1) {
                D_005ED040[idx].cameraNo = D_005A2870[unitCamEx].cameraNoEx;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)D_005A2870[unitCamEx].cameraNoEx].dataNo;
            } else {
                D_005ED040[idx].dataNo = unitCamEx;
                D_005ED040[idx].cameraNo = unitCamEx;
            }
        }
        break;
    case 36:
        rnd = RND_Godo0() >> 31;
        if (atk < 6) {
            D_005ED040[idx].cameraNo = rnd * 5 + 0x15;
            D_005ED040[idx].dataNo = D_0059EAB8[rnd * 5 + 0x15].dataNo;
        } else {
            D_005ED040[idx].cameraNo = rnd * 3 + 0x33;
            D_005ED040[idx].dataNo = D_0059EAB8[rnd * 3 + 0x33].dataNo;
        }
        break;
    case 11:
        if (def >= 6) {
            cam = func_00570A70(kind, atk, unit);
            if (cam != -1) {
                D_005ED040[idx].cameraNo = cam;
                D_005ED040[idx].dataNo = D_0059EAB8[(s16)cam].dataNo;
                break;
            }
        }
        D_005ED040[idx].cameraNo = 0x97;
        D_005ED040[idx].dataNo = 0x35E;
        break;
    default:
        D_005ED040[idx].dataNo = -1;
        D_005ED040[idx].cameraNo = -1;
        D_005ED040[idx].kind = -1;
        D_005ED040[idx].unk7 = -1;
        D_005ED040[idx].loaded = -1;
        D_005ED040[idx].unk9 = -1;
        break;
    }
}

/* from ovl/sento/work/n087/SEC_ClearRgstCamera.c */
/* Marks all 20 registered battle-camera slots as free. */
void SEC_ClearRgstCamera(void)
{
    s32 i;
    s32 none = -1;

    for (i = 0; i < 20; i++) {
        D_005ED040[i].dataNo = none;
        D_005ED040[i].cameraNo = none;
        D_005ED040[i].unk7 = -1;
        D_005ED040[i].loaded = -1;
        D_005ED040[i].kind = -1;
        D_005ED040[i].unk9 = -1;
    }
}

/* from ovl/sento/work/n087/SEC_StartLoadCameraData.c */
/* Starts the camera-data loader task if any registered slot has camera data to load. */
void SEC_StartLoadCameraData(void)
{
    s32 i;
    s32 found;
    Task *task;

    found = 0;
    for (i = 0; i < 20; i++) {
        if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1) {
            found = 1;
            break;
        }
    }
    if (found == 1) {
        task = SYS_RgstTask(func_005701F0, 1, 0xFF);
        D_005ED028 = task;
        *task->state = 0;
    }
}

/* from ovl/sento/work/n087/SEC_LoadIsEndCameraData.c */
/* Returns 1 once every registered slot with camera data has finished loading. */
s32 SEC_LoadIsEndCameraData(void)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].loaded == 0) {
            return 0;
        }
    }
    return 1;
}

/* from ovl/sento/work/n088/SEC_StartOpeningCamera.c */
/* Starts the battle opening camera: picks the camera of the opening (or the one following the unit it focuses on), sets camera 3 up and registers the camera task. */
void SEC_StartOpeningCamera(void)
{
    s32 opCamera;
    s32 cameraNo;
    SecCamera *camera;
    B3dV3d *pos;
    s32 i;
    s32 slot;
    B3dV3d modelPos;
    Task *task;
    SecCameraTaskWork *work;
    f32 speed;

    opCamera = SLC_GetOPCamera();
    if (opCamera >= 10) {
        cameraNo = D_005A29C0[opCamera - 10].cameraNo;
        D_005ED130 = D_005A29C0[opCamera - 10].nextCamera;
    } else {
        D_005ED130 = 0x9B;
        cameraNo = opCamera + 5;
    }
    camera = B3D_GetCamera(3);
    camera->unk20 |= 1;
    B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                            D_0059EAB8[cameraNo].quatZ, D_0059EAB8[cameraNo].quatW);
    pos = &camera->matrix->pos;
    pos->x = D_0059EAB8[cameraNo].pos.x;
    pos->y = D_0059EAB8[cameraNo].pos.y;
    pos->z = D_0059EAB8[cameraNo].pos.z;
    if (D_0059EAB8[cameraNo].kind == 1) {
        for (i = 0; i < 6; i++) {
            if (((u16 *)0x01FEFF60)[i * 8] != 0xFFFF) {
                slot = i + 6;
                if (cameraNo == func_00570A70(0x14, slot, 0)) {
                    SES_GetModelPosition(slot, &modelPos);
                    pos->x = D_0059EAB8[cameraNo].pos.x + modelPos.x;
                    pos->y = D_0059EAB8[cameraNo].pos.y;
                    pos->z = D_0059EAB8[cameraNo].pos.z + modelPos.z;
                    break;
                }
            }
        }
    }
    camera->animFrame = 0;
    camera->unk22 = 2;
    camera->animDuration = B3D_GetAnimationDuration(2);
    camera->animSpeed = 1.0f;
    camera->unk2C = 0;
    camera->unk34 = D_0059EAB8[cameraNo].nearClip;
    camera->unk38 = D_0059EAB8[cameraNo].farClip;
    camera->unk3C = tan(D_0059EAB8[cameraNo].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
    task = SYS_RgstTask(func_00570878, 0x10, 0xFF);
    work = (SecCameraTaskWork *)task->state;
    D_005ED02C = task;
    D_005ED034 = 0;
    speed = camera->animDuration / D_0059EAB8[cameraNo].frames;
    work->cameraNo = cameraNo;
    work->step = 0;
    work->speed = speed;
    camera->animSpeed = speed;
}

/* from ovl/sento/work/port/SEC_JikkoIsEndOpeningCamera.c */
/* Returns nonzero while the config window is open. */
s32 SEC_JikkoIsEndOpeningCamera(void)
{
    return D_005ED034;
}

/* from ovl/sento/work/n088/SEC_SetCommandCamera.c */
/* Switches camera 3 to the fixed command camera (stops its animation) and resets the command selection state. */
void SEC_SetCommandCamera(void)
{
    s32 cameraNo;
    SecCamera *camera;
    B3dV3d *pos;
    f32 fovTan;

    cameraNo = D_005ED130;
    camera = B3D_GetCamera(3);
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    B3D_CameraResetAnimPos(3);
    camera->unk20 = (camera->unk20 | 1) & ~0x80;
    B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                            D_0059EAB8[cameraNo].quatZ, D_0059EAB8[cameraNo].quatW);
    pos = &camera->matrix->pos;
    pos->x = D_0059EAB8[cameraNo].pos.x;
    pos->y = D_0059EAB8[cameraNo].pos.y;
    pos->z = D_0059EAB8[cameraNo].pos.z;
    camera->animSpeed = 1.0f;
    camera->unk22 = -1;
    camera->animFrame = 0;
    camera->animDuration = 0.0f;
    camera->unk2C = 0;
    camera->unk34 = D_0059EAB8[cameraNo].nearClip;
    camera->unk38 = D_0059EAB8[cameraNo].farClip;
    fovTan = tan(D_0059EAB8[cameraNo].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk48 = 0.0f;
    camera->unk3C = fovTan;
    camera->unk44 = 0.0f;
    camera->unk40 = fovTan / 1.3333334f;
    D_005ED138 = -1;
    D_005ED13C = -1;
    D_005ED140 = -1;
    D_005ED148 = -1;
    D_005ED14C = -1;
    D_005ED150 = -1;
    if (D_005ED154 == 1) {
        SES_SetModelStatusPosition(0xFF);
        D_005ED154 = 0;
    }
}

/* from ovl/sento/work/q0073/SEC_SetChangeCamera.c */
/* Switches camera 3 to the fixed unit-change camera (camera data 2) and stops its animation. */
void SEC_SetChangeCamera(void)
{
    SecCamera *camera;
    B3dV3d *pos;
    SecCameraData *data;
    f32 fovTan;

    camera = B3D_GetCamera(3);
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    camera->unk20 = (camera->unk20 | 1) & ~0x80;
    B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[2].quatX, D_0059EAB8[2].quatY,
                            D_0059EAB8[2].quatZ, D_0059EAB8[2].quatW);
    data = &D_0059EAB8[2];
    pos = &camera->matrix->pos;
    pos->x = D_0059EAB8[2].pos.x;
    pos->y = D_0059EAB8[2].pos.y;
    pos->z = D_0059EAB8[2].pos.z;
    camera->animSpeed = 1.0f;
    camera->unk22 = -1;
    camera->animFrame = 0;
    camera->animDuration = 0.0f;
    camera->unk2C = 0;
    camera->unk34 = data->nearClip;
    camera->unk38 = data->farClip;
    fovTan = tan(D_0059EAB8[2].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk48 = 0.0f;
    camera->unk3C = fovTan;
    camera->unk44 = 0.0f;
    camera->unk40 = fovTan / 1.3333334f;
}

/* from ovl/sento/work/q0074/esc_alloc/SEC_StartEnshutsuCamera.c */
/* Starts the staging (enshutsu) camera for a battle action of the given kind; returns 1 when a random idle camera was chosen. */
s32 SEC_StartEnshutsuCamera(u16 kind, u16 unit, u16 target, s16 tech)
{
    s32 ret;
    s8 rnd;
    s32 val;
    s32 cam;
    s32 prev;
    s32 sel;
    s32 msNo;

    if (D_005ED154 == 1) {
        SES_SetModelStatusPosition(0xFF);
        D_005ED154 = 0;
    }
    ret = 0;
    switch (kind) {
    case 0:
    case 21:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        rnd = func_00570998(kind);
        if (D_005ED040[rnd].cameraNo != -1) {
            D_005ED13C = -1;
            func_005703E8(D_005ED040[rnd].cameraNo, D_005ED040[rnd].dataNo, unit);
            D_005ED134 = D_005ED040[rnd].cameraNo;
            func_005709F8(rnd);
            break;
        }
        func_005709F8(rnd);
        goto idle_camera;
    case 1:
    case 22:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        rnd = func_00570998(kind);
        if (D_005ED040[rnd].cameraNo != -1) {
            D_005ED13C = -1;
            func_005703E8(D_005ED040[rnd].cameraNo, D_005ED040[rnd].dataNo, 13);
            func_005709F8(rnd);
            break;
        }
        func_005709F8(rnd);
        goto idle_camera;
    case 13:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        rnd = func_00570998(kind);
        if (D_005ED040[rnd].cameraNo != -1) {
            D_005ED13C = -1;
            func_005703E8(D_005ED040[rnd].cameraNo, D_005ED040[rnd].dataNo, 13);
            func_005709F8(rnd);
            break;
        }
        func_005709F8(rnd);
        goto idle_camera;
    case 36:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        rnd = func_00570998(kind);
        if (D_005ED040[rnd].cameraNo == -1) {
            func_005709F8(rnd);
            goto idle_camera;
        }
        D_005ED13C = -1;
        func_005703E8(D_005ED040[rnd].cameraNo, D_005ED040[rnd].dataNo, 13);
        func_005709F8(rnd);
        break;
    case 10:
        D_005ED138 = -1;
        D_005ED13C = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        if (func_005710F0() == 0) {
            func_005703E8(0x9E, -1, 13);
        } else {
            func_005703E8(2, -1, 13);
        }
        break;
    case 19:
        if (unit >= 6) {
            cam = func_005711F0();
            if (cam != -1) {
                func_005703E8(cam, -1, unit);
                return 1;
            }
            goto idle_camera;
        }
        goto own_camera;
    case 26:
    case 27:
        rnd = 1;
        goto side_camera;
    case 4:
    case 5:
        rnd = RND_Godo0() >> 31;
    side_camera:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        if (rnd > 0) {
            D_005ED13C = -1;
            if (unit < 6) {
                rnd = ((RND_Godo0() >> 8) * 3) >> 24;
                func_005703E8(rnd + 10, -1, 13);
                break;
            }
            cam = func_00570A70(17, unit, tech);
            if (cam != -1) {
                func_005703E8(cam, -1, 13);
                break;
            }
            rnd = ((RND_Godo0() >> 8) * 3) >> 24;
            func_005703E8(rnd + 13, -1, 13);
            break;
        }
        goto idle_camera;
    case 2:
    case 3:
        RND_Godo0();
    case 23:
    case 25:
        if (unit == target) {
            D_005ED138 = -1;
            D_005ED13C = -1;
            D_005ED140 = -1;
            D_005ED144 = -1;
            if (target < 6) {
                val = RND_Godo0() >> 31;
                val <<= 1;
                val += 16;
                func_005703E8(val, -1, target);
                D_005ED138 = val;
                break;
            }
            cam = func_00570A70(18, target, tech);
            if (cam != -1) {
                func_005703E8(cam, -1, target);
                D_005ED138 = cam;
                break;
            }
            msNo = (s16)GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk2;
            if (GLB_DATA->unk1BAE8[msNo].unk20 >= 10) {
                D_005ED138 = 16;
            } else {
                D_005ED138 = 18;
            }
            func_005703E8(D_005ED138, -1, unit);
            break;
        }
        rnd = ((RND_Godo0() >> 8) * 10) >> 24;
        if (rnd < 2) {
            goto idle_camera;
        }
    case 42:
    own_camera:
        target = unit;
        goto unit_camera;
    case 24:
    case 28:
        rnd = 10;
        goto reuse_camera;
    case 7:
    case 12:
        rnd = ((RND_Godo0() >> 8) * 10) >> 24;
    reuse_camera:
        if (target < 11 && D_005ED138 != -1) {
            func_005703E8(D_005ED138, -1, target);
            D_005ED138 = -1;
            break;
        }
        if (rnd < 2) {
            D_005ED148 = D_005ED13C;
            goto idle_camera;
        }
    unit_camera:
        if (target < 6 || target == 11) {
            if (D_005ED140 != -1) {
                func_005703E8(D_005ED140, -1, target);
                D_005ED140 = -1;
                break;
            }
        } else {
            if (D_005ED144 != -1) {
                func_005703E8(D_005ED144, -1, target);
                D_005ED144 = -1;
                break;
            }
        }
        D_005ED138 = -1;
        D_005ED13C = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        if (target < 6 || target == 11) {
            rnd = ((RND_Godo0() >> 8) * 3) >> 24;
            rnd += 10;
            func_005703E8(rnd, -1, 13);
            D_005ED140 = rnd;
            break;
        }
        cam = func_00570A70(18, unit, tech);
        if (cam != -1) {
            func_005703E8(cam, -1, unit);
            break;
        }
        rnd = ((RND_Godo0() >> 8) * 3) >> 24;
        rnd += 13;
        func_005703E8(rnd, -1, 13);
        D_005ED144 = rnd;
        break;
    case 6:
    idle_camera:
        prev = D_005ED148;
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        if (prev != -1) {
            func_005703E8(D_005ED148, -1, 13);
            D_005ED148 = -1;
            return 1;
        }
        cam = func_00571128();
        if (cam != prev) {
            func_005703E8(cam, -1, 13);
            D_005ED13C = cam;
            return 1;
        }
        val = RND_Godo0() >> 30;
        if (val >= 2) {
            val++;
        }
        if (func_005710F0() == 0) {
            if (D_005ED13C == val + 0x9C) {
                val = (val + 1) % 5;
                if (val == 2) {
                    val++;
                }
            }
            D_005ED13C = val + 0x9C;
        } else {
            if (D_005ED13C == val) {
                val = (val + 1) % 5;
                if (val == 2) {
                    val++;
                }
            }
            D_005ED13C = val;
        }
        func_005703E8(D_005ED13C, -1, 13);
        ret = 1;
        break;
    case 11:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        rnd = func_00570998(kind);
        /* func_00570998 returns -1 (after a system error) when no camera of this kind is registered;
         * both paths start the same camera, so the compiler merges them into one. */
        if (rnd >= 0) {
            func_005703E8(D_005ED040[rnd].cameraNo, D_005ED040[rnd].dataNo, 13);
            func_005709F8(rnd);
        } else {
            func_005703E8(D_005ED040[rnd].cameraNo, D_005ED040[rnd].dataNo, 13);
            func_005709F8(rnd);
        }
        break;
    case 15:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        cam = func_00570A70(15, target, tech);
        if (cam != -1) {
            func_005703E8(cam, -1, 13);
        } else {
            func_005703E8(0x98, -1, 13);
        }
        D_005ED154 = 1;
        break;
    case 14:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        cam = func_00570A70(14, target, tech);
        if (cam != -1) {
            func_005703E8(cam, -1, target);
        } else {
            func_005703E8(0x73, -1, target);
        }
        break;
    case 16:
        D_005ED138 = -1;
        D_005ED140 = -1;
        D_005ED144 = -1;
        if (unit < 6) {
            rnd = (s8)(D_005ED134 - 0x51);
        } else {
            rnd = (s8)(D_005ED134 - 0x6F);
        }
        func_005703E8(rnd + 16, -1, unit);
        break;
    case 29:
        func_005703E8(16, -1, unit);
        break;
    case 30:
        func_005703E8(0x10A, -1, unit);
        break;
    case 31:
        func_005703E8(12, -1, 11);
        break;
    case 32:
        if (target == 11) {
            func_005703E8(0x9A, -1, 11);
        } else {
            func_005703E8(0x99, -1, 12);
        }
        break;
    case 33:
        if (target < 6) {
            func_005703E8(3, -1, 13);
        } else if (target != 11) {
            func_005703E8(15, -1, 13);
        } else {
            func_005703E8(3, -1, 13);
        }
        break;
    case 34:
        func_005703E8(3, -1, 13);
        break;
    case 35:
        if (target < 6) {
            func_005703E8(11, -1, 13);
        } else if (target != 11) {
            func_005703E8(13, -1, 13);
        } else {
            func_005703E8(11, -1, 13);
        }
        break;
    case 37:
        val = ((RND_Godo0() >> 8) * 3) >> 24;
        val += 0xA1;
        cam = val;
        if (cam == D_005ED14C) {
            cam++;
            if (cam >= 0xA4) {
                cam = 0xA1;
            }
        }
        func_005703E8(cam, -1, 13);
        D_005ED14C = cam;
        break;
    case 38:
        if (target < 3) {
            func_005703E8(17, -1, target);
        } else {
            func_005703E8(0x166, -1, target);
        }
        break;
    case 39:
        if (func_00570F58(0, target) == 1) {
            cam = 15;
            if (D_005ED150 == 15) {
                cam = func_00570A70(18, target, tech);
                func_005703E8(cam, -1, target);
                D_005ED150 = cam;
            } else {
                func_005703E8(cam, -1, 12);
                D_005ED150 = cam;
            }
            break;
        } else {
            if (target < 6) {
                sel = func_00571340(0, target, tech);
            } else {
                sel = func_00571340(1, target, tech);
            }
            switch (sel) {
            case 1:
                func_005703E8(16, -1, target);
                break;
            case 5:
                func_005703E8(18, -1, target);
                break;
            case 3:
                func_005703E8(17, -1, target);
                break;
            case 4:
                func_005703E8(19, -1, target);
                break;
            case 2:
                func_005703E8(20, -1, target);
                break;
            }
        }
        break;
    case 40:
        func_005703E8(16, -1, target);
        break;
    case 41:
        if (target < 6) {
            val = RND_Godo0() >> 31;
            val *= 2;
            func_005703E8(val | 16, -1, target);
        } else {
            cam = func_00570A70(18, target, tech);
            if (cam != -1) {
                func_005703E8(cam, -1, target);
            } else {
                msNo = (s16)GLB_DATA->unk12FB0[GLB_DATA->unk12F60[target - 6].unk0].unk2;
                cam = 16;
                if (GLB_DATA->unk1BAE8[msNo].unk20 <= 9) {
                    cam = 18;
                }
                func_005703E8(cam, -1, target);
            }
        }
        break;
    }
    return ret;
}

/* from ovl/sento/work/q0075/SEC_LoadSentoEndCamera.c */
/* Registers a random battle-end camera of the given kind (8 or 9) in slot 0 and starts the camera-data loader task. */
void SEC_LoadSentoEndCamera(u8 kind)
{
    s32 cameraNo;
    u32 rnd;
    Task *task;

    switch (kind) {
    case 8:
        rnd = (RND_Godo0() >> 8) * 3 >> 24;
        cameraNo = rnd + 0x55;
        D_005ED040[0].kind = kind;
        D_005ED040[0].unk7 = -1;
        D_005ED040[0].dataNo = D_0059EAB8[cameraNo].dataNo;
        D_005ED040[0].cameraNo = cameraNo;
        D_005ED040[0].unk9 = 0;
        D_005ED040[0].loaded = 0;
        break;
    case 9:
        rnd = (RND_Godo0() >> 8) * 2 >> 24;
        cameraNo = rnd + 0x58;
        D_005ED040[0].kind = kind;
        D_005ED040[0].unk7 = -1;
        D_005ED040[0].dataNo = D_0059EAB8[cameraNo].dataNo;
        D_005ED040[0].cameraNo = cameraNo;
        D_005ED040[0].unk9 = 0;
        D_005ED040[0].loaded = 0;
        break;
    }
    if (D_005ED040[0].cameraNo != -1) {
        task = SYS_RgstTask(func_005701F0, 1, 0xFF);
        D_005ED028 = task;
        *task->state = 0;
    }
}

/* from ovl/sento/work/n090/SEC_SetSentoEndCamera.c */
/* Starts the battle-end camera of the given kind (8/9: the registered random camera, 10: a fixed one chosen by enemy deaths). */
void SEC_SetSentoEndCamera(u8 kind, u8 mode)
{
    switch (kind) {
    case 8:
    case 9:
        func_005703E8(D_005ED040[0].cameraNo, D_005ED040[0].dataNo, mode + 0xE);
        break;
    case 10:
        if (func_005710F0() == 0) {
            func_005703E8(0x9E, -1, 0xD);
        } else {
            func_005703E8(2, -1, 0xD);
        }
        break;
    }
}

/* from ovl/sento/work/q0075/SEC_SetCameraNoScene.c */
/* Stops the camera task and animation of the battle camera (camera 3) and resets it to the default view at the origin. */
void SEC_SetCameraNoScene(void)
{
    SecCamera *camera;
    B3dV3d *pos;

    camera = B3D_GetCamera(3);
    if (D_005ED02C != NULL) {
        SYS_DelTask(D_005ED02C);
        D_005ED02C = NULL;
    }
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    camera->unk11 = -1;
    B3D_QuatConvertToMatrix(camera->matrix, 0.0f, 0.0f, 0.0f, 0.0f);
    pos = &camera->matrix->pos;
    pos->x = 0.0f;
    pos->y = 0.0f;
    pos->z = 0.0f;
    camera->unk22 = -1;
    camera->animFrame = 0.0f;
    camera->animDuration = 0.0f;
    camera->unk2C = 0.0f;
    camera->animSpeed = 0.0f;
    camera->unk34 = 1.0f;
    camera->unk38 = 1000.0f;
    camera->unk3C = tan(54.432 * 3.1415927f / 180.0f * 0.5f);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
}

/* from ovl/sento/work/port/SEC_JikkoIsEndCamera.c */
/* Returns nonzero while the config window is open. */
s32 SEC_JikkoIsEndCamera(void)
{
    return D_005ED034;
}

/* from ovl/sento/work/n090/SEC_GetCameraTarget.c */
/* Returns the target kind of a camera table entry. */
s8 SEC_GetCameraTarget(u16 cameraNo)
{
    return D_0059EAB8[cameraNo].kind;
}

/* from ovl/sento/work/q0075/SEC_SetCameraAnimSpeed.c */
/* Sets the battle camera's animation speed to the given rate, scaled by the running camera task's base speed. */
void SEC_SetCameraAnimSpeed(f32 rate)
{
    SecCamera *camera;

    camera = B3D_GetCamera(3);
    if (D_005ED02C != NULL) {
        camera->animSpeed = ((SecCameraTaskWork *)D_005ED02C->state)->speed * rate;
    } else {
        camera->animSpeed = rate;
    }
}

/* from ovl/sento/work/q0075/SEC_CameraPauseOnOff.c */
/* Pauses the battle camera animation (run == 0) or resumes it at the camera task's base speed. */
void SEC_CameraPauseOnOff(s8 run)
{
    SecCamera *camera;
    f32 speed;

    camera = B3D_GetCamera(3);
    if (run == 0) {
        camera->animSpeed = 0.0f;
    } else {
        if (D_005ED02C != NULL) {
            speed = ((SecCameraTaskWork *)D_005ED02C->state)->speed;
        } else {
            speed = 1.0f;
        }
        camera->animSpeed = speed;
    }
}

/* from ovl/sento/work/port/SEC_SetStatusCameraFlag.c */
void SEC_SetStatusCameraFlag(s32 arg0) {
    D_005ED154 = arg0;
}

/* from ovl/sento/work/q0075/SEC_StartCameraVibration.c */
/* Starts (or restarts) the camera shake task: remembers the camera position and picks random amplitudes that decay over the given number of frames. */
void SEC_StartCameraVibration(s32 frames)
{
    B3dMatrix *matrix;
    B3dV3d *pos;
    SecVibrationWork *work;

    matrix = ((SecCamera *)B3D_GetCamera(3))->matrix;
    pos = &matrix->pos;
    if (D_005ED030 == NULL) {
        D_005ED030 = SYS_RgstTask(func_00571448, sizeof(SecVibrationWork), 0xFF);
    }
    work = (SecVibrationWork *)D_005ED030->state;
    work->frames = frames;
    work->count = 0;
    work->basePos.x = pos->x;
    work->basePos.y = pos->y;
    work->basePos.z = pos->z;
    work->amplitude.x = ((RND_Godo0() >> 8) * 3 >> 24) * 0.2 + 1.0;
    work->amplitude.y = ((RND_Godo0() >> 8) * 3 >> 24) * 0.2 + 1.0;
    work->amplitude.z = ((RND_Godo0() >> 8) * 3 >> 24) * 0.2 + 1.0;
    work->decay.x = work->amplitude.x / frames;
    work->decay.y = work->amplitude.y / frames;
    work->decay.z = work->amplitude.z / frames;
    work->signX = RND_Godo0() >> 31;
    work->signY = RND_Godo0() >> 31;
    work->signZ = RND_Godo0() >> 31;
}

/* from ovl/sento/work/q0075/func_005701F0.c */
/* Camera-data loader task: queues the data file of every registered camera, waits until all of them are read, then removes itself. */
void func_005701F0(Task *task)
{
    u8 *state;
    s32 i;
    s32 found;

    state = task->state;
    switch (*state) {
    case 0:
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].unk7 == -1) {
                D_005ED040[i].unk7 = _DISC_RegistReadFile(D_005ED040[i].dataNo, 4, 0xFFFFFFFF);
            }
        }
        *state = 1;
        break;
    case 1:
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].unk7 != -1 &&
                D_005ED040[i].loaded == 0) {
                if (DISC_ReadEndChk(D_005ED040[i].unk7) == 1) {
                    D_005ED040[i].loaded = 1;
                }
            }
        }
        found = 0;
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].loaded == 0) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            break;
        }
        found = 0;
        for (i = 0; i < 20; i++) {
            if (D_005ED040[i].cameraNo != -1 && D_005ED040[i].dataNo != -1 && D_005ED040[i].unk7 == -1) {
                found = 1;
                break;
            }
        }
        if (found == 1) {
            *state = 0;
        } else {
            SYS_DelTask(task);
            D_005ED028 = NULL;
            D_005ED038 = 1;
        }
        break;
    }
}

/* from ovl/sento/work/q0075/func_005703E8.c */
/* Starts a battle camera: places camera 3 from the camera table relative to the unit selected by mode (mirrored or turned around where needed), loads its animation and registers the camera task. */
void func_005703E8(u16 cameraNo, s32 dataNo, u16 mode)
{
    B3dV3d basePos;
    B3dV3d axis = { 0.0f, 1.0f, 0.0f };
    SecCamera *camera;
    s32 turn;
    s32 anim;
    s32 handle;
    B3dV3d *pos;
    Task *task;
    SecCameraTaskWork *work;
    f32 speed;

    camera = B3D_GetCamera(3);
    if (D_005ED02C != NULL) {
        SYS_DelTask(D_005ED02C);
        D_005ED02C = NULL;
    }
    if (camera->unk22 != -1) {
        B3D_DelAnimation(camera->unk22);
        B3D_CameraResetAnimPos(3);
    }
    turn = 0;
    if (D_0059EAB8[cameraNo].kind == 0) {
        basePos.x = 0.0f;
        basePos.y = 0.0f;
        basePos.z = 0.0f;
    } else {
        switch (mode) {
        case 0:
        case 1:
        case 2:
            turn = 1;
            SES_GetModelPosition(mode, &basePos);
            break;
        case 6:
        case 7:
        case 8:
        case 9:
        case 10:
            if ((cameraNo >= 0x10 && cameraNo < 0x15) || cameraNo == 0x73) {
                turn = 2;
            }
            if (cameraNo == 0x166) {
                SES_GetModelTagPosition(mode, 2, &basePos);
            } else {
                SES_GetModelPosition(mode, &basePos);
            }
            break;
        case 11:
        case 12:
        case 13:
            basePos.x = 0.0f;
            basePos.y = 0.0f;
            basePos.z = 0.0f;
            break;
        case 14:
        case 15:
        case 16:
            turn = 1;
            SES_GetModelStandPosition(mode - 0xE, &basePos);
            break;
        }
    }
    if (D_0059EAB8[cameraNo].dataNo != -1) {
        handle = FIFO_GetHandle(DISC_GetFifoId(dataNo));
        FIFO_LockMemory(handle);
        anim = B3D_SetAnimation(FIFO_GetAddress(handle), 2);
        FIFO_UnLockMemory(handle);
        FIFO_OpenMemory(handle);
    } else {
        anim = -1;
    }
    if (D_0059EAB8[cameraNo].unk3 == 0) {
        camera->unk20 &= ~0x80;
    } else {
        camera->unk20 |= 0x80;
    }
    if (turn == 2) {
        B3D_QuatConvertToMatrix(camera->matrix, -D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                                D_0059EAB8[cameraNo].quatZ, -D_0059EAB8[cameraNo].quatW);
        pos = &camera->matrix->pos;
        pos->x = -D_0059EAB8[cameraNo].pos.x + basePos.x;
        pos->y = D_0059EAB8[cameraNo].pos.y + basePos.y;
        pos->z = D_0059EAB8[cameraNo].pos.z + basePos.z;
    } else {
        B3D_QuatConvertToMatrix(camera->matrix, D_0059EAB8[cameraNo].quatX, D_0059EAB8[cameraNo].quatY,
                                D_0059EAB8[cameraNo].quatZ, D_0059EAB8[cameraNo].quatW);
        pos = &camera->matrix->pos;
        pos->x = D_0059EAB8[cameraNo].pos.x + basePos.x;
        pos->y = D_0059EAB8[cameraNo].pos.y + basePos.y;
        pos->z = D_0059EAB8[cameraNo].pos.z + basePos.z;
        if (turn == 1) {
            B3D_RotateObject((B3dRwMatrix *)camera->matrix, &basePos, &axis, 0.5f, 1);
        }
    }
    camera->unk22 = anim;
    camera->animFrame = 0.0f;
    if (camera->unk22 == -1) {
        camera->animDuration = 0.0f;
    } else {
        camera->animDuration = B3D_GetAnimationDuration(camera->unk22);
    }
    camera->animSpeed = 1.0f;
    camera->unk2C = 0.0f;
    camera->unk34 = D_0059EAB8[cameraNo].nearClip;
    camera->unk38 = D_0059EAB8[cameraNo].farClip;
    camera->unk3C = tan(D_0059EAB8[cameraNo].fov * 3.1415927f / 180.0f * 0.5f);
    camera->unk44 = 0.0f;
    camera->unk48 = 0.0f;
    camera->unk40 = camera->unk3C / 1.3333334f;
    if (camera->unk22 != -1) {
        task = SYS_RgstTask(func_00570878, 0x10, 0xFF);
        work = (SecCameraTaskWork *)task->state;
        D_005ED02C = task;
        D_005ED034 = 0;
        speed = camera->animDuration / D_0059EAB8[cameraNo].frames;
        work->cameraNo = cameraNo;
        work->step = 0;
        work->speed = speed;
        camera->animSpeed = speed;
    } else {
        D_005ED034 = 1;
        D_005ED02C = NULL;
    }
}

/* from ovl/sento/work/q0076/func_00570878.c */
/* Camera task: advances the battle camera animation, switches the field of view on two frames of camera 0x107 and ends at the last frame. */
void func_00570878(Task *task)
{
    SecCameraTaskWork *work;
    SecCamera *camera;

    work = (SecCameraTaskWork *)task->state;
    camera = B3D_GetCamera(3);
    *(f32 *)&camera->unk2C += camera->animSpeed;
    if (work->cameraNo == 0x107) {
        work->step++;
        if (work->step == 61) {
            camera->unk3C = tan(0.13254903373122215);
            camera->unk40 = camera->unk3C / 1.3333334f;
        } else if (work->step == 131) {
            camera->unk3C = tan(0.4750088224411011);
            camera->unk40 = camera->unk3C / 1.3333334f;
        }
    }
    if (*(f32 *)&camera->unk2C >= camera->animDuration) {
        *(f32 *)&camera->unk2C = camera->animDuration;
        D_005ED034 = 1;
        SYS_DelTask(task);
        D_005ED02C = NULL;
    }
}

/* from ovl/sento/work/q0076/func_00570998.c */
/* Returns the index of the registered camera entry of the given kind (-1 with an error when there is none). */
s8 func_00570998(s8 kind)
{
    s32 i;

    for (i = 0; i < 20; i++) {
        if (D_005ED040[i].kind == kind) {
            return i;
        }
    }
    PS2_SysError2("RGST CAMERA TYPE NASHI\n");
    return -1;
}

/* from ovl/sento/work/q0076/func_005709F8.c */
/* Removes a registered camera entry: moves the following entries down and clears the last one. */
void func_005709F8(s8 index)
{
    s32 i;

    for (i = index; i < 19; i++) {
        D_005ED040[i] = D_005ED040[i + 1];
    }
    D_005ED040[19].dataNo = -1;
    D_005ED040[19].unk7 = -1;
    D_005ED040[19].loaded = -1;
    D_005ED040[19].cameraNo = -1;
    D_005ED040[19].kind = -1;
    D_005ED040[19].unk9 = -1;
}

/* from ovl/sento/work/q0076/func_00570A70.c */
/* Returns the camera number of one kind from the opening-camera table of an enemy slot's mobile suit (-1 when there is none). */
s32 func_00570A70(u16 kind, u16 slot, s16 partNo)
{
    s32 index;
    s32 i;
    s8 pos;
    u16 kindNo;
    u16 msNo;

    if ((u16)(slot - 6) >= 5) {
        return -1;
    }
    if (GLB_DATA->unk12F60[slot - 6].unk0 == 0xFFFF) {
        return -1;
    }
    msNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2;
    kindNo = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk4;
    switch (kind) {
    case 0:
    case 21:
        index = func_00570DA0(msNo);
        if (index != -1) {
            pos = func_00570E80(msNo, partNo);
            return (s16)D_005A29C0[index].no[pos + 3];
        }
        break;
    case 1:
    case 22:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[8];
        }
        break;
    case 13:
        index = func_00570DA0(msNo);
        if (index != -1) {
            pos = 0;
            for (i = 0; i < 14; i++) {
                if (GLB_DATA->unk144C8[kindNo].unk54[i] == 0xFFFF) {
                    continue;
                }
                if (GLB_DATA->unk144C8[kindNo].unk54[i] == partNo) {
                    break;
                }
                pos++;
            }
            if (i < 14) {
                return (s16)D_005A29C0[index].no[pos + 9];
            }
        }
        break;
    case 11:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[14];
        }
        break;
    case 15:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[15];
        }
        break;
    case 17:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].nextCamera;
        }
        break;
    case 18:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].unk8;
        }
        break;
    case 19:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[16];
        }
        break;
    case 20:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[0];
        }
        break;
    case 14:
        index = func_00570DA0(msNo);
        if (index != -1) {
            return (s16)D_005A29C0[index].no[17];
        }
        break;
    }
    return -1;
}

/* from ovl/sento/work/q0076/func_00570DA0.c */
/* Returns the opening-camera table index of a mobile suit from its model number (-1 when it has none). */
s32 func_00570DA0(u16 msNo)
{
    s32 index = -1;

    switch (GLB_DATA->unk1BAE8[msNo].unk3A[0]) {
    case 0x12C:
    case 0x12D:
    case 0x12E:
        index = 0;
        break;
    case 0x14E:
    case 0x14F:
        index = 1;
        break;
    case 0x14D:
        index = 2;
        break;
    case 0x158:
        index = 4;
        break;
    case 0x15B:
    case 0x15C:
        index = 3;
        break;
    case 0x150:
    case 0x151:
        index = 5;
        break;
    case 0x154:
    case 0x155:
        index = 6;
        break;
    case 0x152:
    case 0x153:
        index = 7;
        break;
    case 0x15D:
        index = 8;
        break;
    case 0x15E:
        index = 9;
        break;
    case 0x13B:
    case 0x13C:
        index = 10;
        break;
    case 0x13F:
    case 0x140:
        index = 12;
        break;
    case 0x141:
    case 0x142:
        index = 11;
        break;
    case 0x159:
    case 0x15A:
        index = 13;
        break;
    case 0x13D:
    case 0x13E:
        index = 14;
        break;
    case 0x129:
    case 0x12A:
    case 0x12B:
        index = 15;
        break;
    case 0x125:
    case 0x126:
    case 0x127:
    case 0x128:
        index = 16;
        break;
    }
    return index;
}

/* from ovl/sento/work/q0076/func_00570E80.c */
/* Returns the position of a weapon among the weapons of a mobile suit that have their own camera (-1 with an error when it is not equipped). */
s16 func_00570E80(u16 msNo, s16 weaponNo)
{
    s32 count;
    s32 i;
    u16 partNo;

    count = 0;
    for (i = 0; i < 6; i++) {
        partNo = GLB_DATA->unk1BAE8[msNo].unk22[i].part;
        if (partNo == weaponNo) {
            return count;
        }
        switch (GLB_DATA->unk1BAE8[msNo].unk22[i].type) {
        case 1:
        case 5:
            count++;
            break;
        default:
            if ((u8)(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[partNo].unk20].unkF - 0x1F) < 4) {
                count++;
            }
            break;
        }
    }
    PS2_SysError2("ENEMY UNIT NOT SOBI = %d\n", weaponNo);
    return -1;
}

/* from ovl/sento/work/q0076/func_00570F58.c */
/* Returns 1 when an opening camera applies: mode 0 checks the enemy in a slot, mode 1 any enemy (or a boss-class unit in the slot). */
s32 func_00570F58(s8 mode, s8 slot)
{
    s32 i;
    u16 id; /* unit number, then mobile-suit number */

    if (mode == 0 && (u8)(slot - 6) < 5) {
        id = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[slot - 6].unk0].unk2;
        switch (GLB_DATA->unk1BAE8[id].unk3A[0]) {
        case 0x129:
        case 0x12A:
        case 0x12B:
        case 0x12C:
        case 0x12D:
        case 0x12E:
        case 0x13B:
        case 0x13C:
        case 0x13D:
        case 0x13E:
        case 0x13F:
        case 0x140:
        case 0x141:
        case 0x142:
        case 0x14D:
        case 0x14E:
        case 0x14F:
        case 0x150:
        case 0x151:
        case 0x152:
        case 0x153:
        case 0x154:
        case 0x155:
        case 0x158:
        case 0x159:
        case 0x15A:
        case 0x15B:
        case 0x15C:
        case 0x15D:
        case 0x15E:
            return 1;
        }
    }
    if (mode == 1) {
        if ((u8)(slot - 6) < 5) {
            id = GLB_DATA->unk12F60[slot - 6].unk0;
            if (GLB_DATA->unk12FB0[id].unk0 >= 8) {
                return 1;
            }
        }
        for (i = 0; i < 5; i++) {
            if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
                id = GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2;
                switch (GLB_DATA->unk1BAE8[id].unk3A[0]) {
                case 0x129:
                case 0x12A:
                case 0x12B:
                case 0x12C:
                case 0x12D:
                case 0x12E:
                case 0x13B:
                case 0x13C:
                case 0x13D:
                case 0x13E:
                case 0x13F:
                case 0x140:
                case 0x141:
                case 0x142:
                case 0x14D:
                case 0x14E:
                case 0x14F:
                case 0x150:
                case 0x151:
                case 0x152:
                case 0x153:
                case 0x154:
                case 0x155:
                case 0x158:
                case 0x159:
                case 0x15A:
                case 0x15B:
                case 0x15C:
                case 0x15D:
                case 0x15E:
                    return 1;
                }
            }
        }
    }
    return 0;
}

/* from ovl/sento/work/q0076/func_005710F0.c */
/* Returns 1 when the first or the fifth enemy is dead. */
s32 func_005710F0(void)
{
    u8 dead[8];

    SES_GetEnemyDeadInfo(dead);
    if (dead[0] == 0 && dead[4] == 0) {
        return 0;
    }
    return 1;
}

/* from ovl/sento/work/q0077/func_00571128.c */
/* Returns the follow-up camera of the first enemy on the field that has an opening camera (-1 when none has). */
s16 func_00571128(void)
{
    s32 i;
    s32 opCamera;

    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
            opCamera = func_00570DA0(GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2);
            if (opCamera != -1) {
                return D_005A29C0[opCamera].nextCamera;
            }
        }
    }
    return -1;
}

/* from ovl/sento/work/q0077/func_005711F0.c */
/* Looks up the opening camera of the first enemy on the field by its body part and returns that camera's third value (-1 when none has one). */
s16 func_005711F0(void)
{
    s32 i;
    s32 opCamera;

    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F60[i].unk0 != 0xFFFF) {
            switch (GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk3A[0]) {
            case 0x12C:
            case 0x12D:
            case 0x12E:
                opCamera = 0;
                break;
            case 0x14E:
            case 0x14F:
                opCamera = 1;
                break;
            case 0x14D:
                opCamera = 2;
                break;
            case 0x158:
                opCamera = 4;
                break;
            case 0x15B:
            case 0x15C:
                opCamera = 3;
                break;
            case 0x150:
            case 0x151:
                opCamera = 5;
                break;
            case 0x154:
            case 0x155:
                opCamera = 6;
                break;
            case 0x152:
            case 0x153:
                opCamera = 7;
                break;
            case 0x15D:
                opCamera = 8;
                break;
            case 0x15E:
                opCamera = 9;
                break;
            case 0x13B:
            case 0x13C:
                opCamera = 10;
                break;
            case 0x13F:
            case 0x140:
                opCamera = 12;
                break;
            case 0x141:
            case 0x142:
                opCamera = 11;
                break;
            case 0x159:
            case 0x15A:
                opCamera = 13;
                break;
            case 0x13D:
            case 0x13E:
                opCamera = 14;
                break;
            case 0x129:
            case 0x12A:
            case 0x12B:
                opCamera = 15;
                break;
            case 0x125:
            case 0x127:
                opCamera = 16;
                break;
            default:
                opCamera = -1;
                break;
            }
            if (opCamera != -1) {
                return D_005A29C0[opCamera].unk8;
            }
        }
    }
    return -1;
}

/* from ovl/sento/work/q0077/func_00571340.c */
/* Returns the part number of the unit's body part of the given type (5 when it has none); enemy selects the enemy table. */
u16 func_00571340(s8 enemy, s8 no, u16 type)
{
    s32 i;

    if (!enemy) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0];

        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == type) {
                return ms->unk22[i].type;
            }
        }
    } else {
        GlbRec1BAE8 *ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[no - 6].unk0].unk2];

        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == type) {
                return ms->unk22[i].type;
            }
        }
    }
    return 5;
}

/* from ovl/sento/work/q0077/func_00571448.c */
/* Camera shake task: moves the camera around its remembered position with a decaying amplitude that flips every frame, then restores it and ends. */
void func_00571448(Task *task)
{
    SecVibrationWork *work = (SecVibrationWork *)task->state;
    SecCamera *camera;
    B3dV3d *pos;

    work->amplitude.x -= work->decay.x;
    work->amplitude.y -= work->decay.y;
    work->amplitude.z -= work->decay.z;
    camera = B3D_GetCamera(3);
    pos = &camera->matrix->pos;
    if (!(work->count & 1)) {
        if (work->signX == 0) {
            pos->x = work->basePos.x + work->amplitude.x;
        } else {
            pos->x = work->basePos.x - work->amplitude.x;
        }
        if (work->signY == 0) {
            pos->y = work->basePos.y + work->amplitude.y;
        } else {
            pos->y = work->basePos.y - work->amplitude.y;
        }
        if (work->signZ == 0) {
            pos->z = work->basePos.z + work->amplitude.z;
        } else {
            pos->z = work->basePos.z - work->amplitude.z;
        }
    } else {
        if (work->signX == 0) {
            pos->x = work->basePos.x - work->amplitude.x;
        } else {
            pos->x = work->basePos.x + work->amplitude.x;
        }
        if (work->signY == 0) {
            pos->y = work->basePos.y - work->amplitude.y;
        } else {
            pos->y = work->basePos.y + work->amplitude.y;
        }
        if (work->signZ == 0) {
            pos->z = work->basePos.z - work->amplitude.z;
        } else {
            pos->z = work->basePos.z + work->amplitude.z;
        }
    }
    work->count++;
    if (work->count >= work->frames) {
        pos = &camera->matrix->pos;
        pos->x = work->basePos.x;
        pos->y = work->basePos.y;
        pos->z = work->basePos.z;
        SYS_DelTask(task);
        D_005ED030 = NULL;
    }
}

/* from ovl/sento/work/q0077/SEM_InitSentoEnshutsu.c */
/* Sets up the battle presentation: background of the current battle field, cameras, no presentation tasks yet. */
void SEM_InitSentoEnshutsu(void)
{
    SEB_InitBg(GLB_DATA->unk12F52);
    SEC_InitCamera();
    D_005ED160 = NULL;
    D_005ED164 = NULL;
}

/* from ovl/sento/work/q0077/SEM_LoadSentoData.c */
/* Starts the task that loads the battle data and clears the "load finished" flag. */
void SEM_LoadSentoData(void)
{
    D_005ED15C = SYS_RgstTask(func_005718B0, 8, 1);
    D_005ED15C->state[0] = 0;
    D_005ED158 = 0;
}

/* from ovl/sento/work/q0077/SEM_CheckEndLoadSentoData.c */
/* Returns nonzero once the battle data load task has finished. */
s32 SEM_CheckEndLoadSentoData(void)
{
    return D_005ED158;
}

/* from ovl/sento/work/q0077/SEM_LoadTurnKodo1Data.c */
/* Converts the presentation data of the first action of the turn and starts loading its files when it needs any. */
void SEM_LoadTurnKodo1Data(void)
{
    s32 result;

    D_005ED170.loading = 0;
    SEC_ClearRgstCamera();
    D_005ED170.dataNum = SES_EnshutsuSaiseDataCnv();
    result = SES_EnshutsuDataAnalysis(0);
    if (result == 1) {
        SES_EnshutsuSaiseDataLoadTaskStart(0);
        D_005ED170.loading = result;
    }
}

/* from ovl/sento/work/q0078/SEM_StartSentoEnshutsu.c */
/* Registers the battle cut-in (enshutsu) control task and clears its state. */
void SEM_StartSentoEnshutsu(void)
{
    SemEnshutsuWork *work;

    D_005ED160 = SYS_RgstTask(func_00571940, 8, 1);
    work = (SemEnshutsuWork *)D_005ED160->state;
    work->unk4 = 0;
    work->step = 0;
    work->kind = 0;
    work->playStat = 0;
    D_005ED16B = 0;
    D_005ED164 = NULL;
}

/* from ovl/sento/work/q0078/SEM_EndSentoEnshutsu.c */
/* Asks the battle cut-in control task to stop and marks the end as requested. */
void SEM_EndSentoEnshutsu(void)
{
    ((SemEnshutsuWork *)D_005ED160->state)->playStat = 5;
    D_005ED16B = 1;
}

/* from ovl/sento/work/q0078/SEM_KyoseiEndSentoEnshutsu.c */
/* Forcibly ends the battle cut-in: background, camera, control task and its child task. */
void SEM_KyoseiEndSentoEnshutsu(void)
{
    SEB_KyoseiEndBg();
    SEC_KyoseiEndCamera();
    SYS_DelTask(D_005ED160);
    D_005ED160 = NULL;
    if (D_005ED164 != NULL) {
        SYS_DelTask(D_005ED164);
        D_005ED164 = NULL;
    }
}

/* from ovl/sento/work/q0078/SEM_CheckEndSentoEnshutsu.c */
/* Returns 1 once the battle cut-in control task has finished ending. */
s32 SEM_CheckEndSentoEnshutsu(void)
{
    return D_005ED16B == 2;
}

/* from ovl/sento/work/port/SEM_EndSentoEnshutsuCamera.c */
/* Removes the fade task and its resources. */
void SEM_EndSentoEnshutsuCamera(void)
{
    SEC_EndCamera();
}

/* from ovl/sento/work/q0078/SEM_PlaySentoEnshutsu.c */
/* Starts playing the given kind of battle cut-in. */
void SEM_PlaySentoEnshutsu(s32 kind)
{
    SemEnshutsuWork *work = (SemEnshutsuWork *)D_005ED160->state;

    work->kind = kind;
    work->playStat = 1;
}

/* from ovl/sento/work/q0078/SEM_RestartPlaySentoEnshutsu.c */
/* Lets a waiting battle cut-in continue playing. */
void SEM_RestartPlaySentoEnshutsu(void)
{
    ((SemEnshutsuWork *)D_005ED160->state)->playStat = 2;
}

/* from ovl/sento/work/q0078/SEM_StopSentoEnshutsu.c */
/* Asks the battle cut-in that is playing to stop. */
void SEM_StopSentoEnshutsu(void)
{
    ((SemEnshutsuWork *)D_005ED160->state)->playStat = 5;
}

/* from ovl/sento/work/q0078/SEM_GetSentoEnshutsuPlayStat.c */
/* Returns the play status of the battle cut-in (0 = idle). */
s32 SEM_GetSentoEnshutsuPlayStat(void)
{
    return ((SemEnshutsuWork *)D_005ED160->state)->playStat;
}

/* from ovl/sento/work/q0079/SEM_GetSentoEnshutsuPlayKomoku.c */
/* Returns the kind of battle cut-in the control task was asked to play. */
s32 SEM_GetSentoEnshutsuPlayKomoku(void)
{
    return ((SemEnshutsuWork *)D_005ED160->state)->kind;
}

/* from ovl/sento/work/q0079/SEM_StartCharaChange.c */
/* Requests the unit swap cut-in for the given unit and its rear-guard slot. */
void SEM_StartCharaChange(u8 id, u8 koeiNo)
{
    D_005ED168.state = 1;
    D_005ED168.id = id;
    D_005ED168.koeiNo = koeiNo;
}

/* from ovl/sento/work/q0079/SEM_CheckEndCharaChange.c */
/* Returns 1 (and resets the request) once the unit swap cut-in has finished. */
s32 SEM_CheckEndCharaChange(void)
{
    if (D_005ED168.state == 3) {
        D_005ED168.state = 0;
        return 1;
    }
    return 0;
}

/* from ovl/sento/work/q0079/func_005718B0.c */
/* Task: loads the battle start data, then sets the "load finished" flag and removes itself. */
void func_005718B0(Task *task)
{
    u8 *state = task->state;
    s32 result;

    switch (state[0]) {
    case 0:
        SES_BattleStartDataLoadTaskStart(0);
        state[0] = 1;
    case 1:
        result = SES_BattleStartDataLoadEndCheck();
        if (result == 1) {
            SES_BattleStartDataLoadTaskEnd();
            SYS_DelTask(task);
            D_005ED15C = NULL;
            D_005ED158 = result;
        }
        break;
    }
}

/* from ovl/sento/work/q0079/func_00571940.c */
/* Battle cut-in control task: starts the child task of the requested cut-in kind and waits for it to end. */
void func_00571940(Task *task)
{
    SemEnshutsuWork *work = (SemEnshutsuWork *)task->state;
    SemChildState *child;

    switch (work->step) {
    case 0:
        SEB_DrawBg();
        SES_MainTaskStart();
        work->step = 1;
        break;
    case 1:
        if (D_005ED16B == 1) {
            work->step = 6;
            break;
        }
        if (work->playStat == 1) {
            switch (work->kind) {
            case 1:
                D_005ED164 = SYS_RgstTask(func_00571B90, 4, 2);
                child = (SemChildState *)D_005ED164->state;
                child->opening.step = 0;
                child->opening.end = 0;
                child->opening.timer = 0;
                work->playStat = 3;
                work->step = 2;
                break;
            case 2:
                D_005ED164 = SYS_RgstTask(func_00571C38, 2, 2);
                child = (SemChildState *)D_005ED164->state;
                child->base.step = 0;
                child->base.end = 0;
                work->playStat = 3;
                work->step = 3;
                break;
            case 3:
                D_005ED164 = SYS_RgstTask(func_00571DB0, 6, 2);
                child = (SemChildState *)D_005ED164->state;
                child->turn.step = 0;
                child->turn.end = 0;
                child->turn.index = 0;
                child->turn.dataNum = 0;
                child->turn.unk4 = 0;
                child->turn.loaded = 0;
                work->playStat = 3;
                work->step = 4;
                break;
            case 4:
                D_005ED164 = SYS_RgstTask(func_00571F68, 4, 2);
                child = (SemChildState *)D_005ED164->state;
                child->base.step = 0;
                child->base.end = 0;
                work->playStat = 3;
                work->step = 5;
                break;
            }
        }
        break;
    case 2:
    case 3:
    case 4:
    case 5:
        child = (SemChildState *)D_005ED164->state;
        if (child->base.end == 1) {
            SYS_DelTask(D_005ED164);
            D_005ED164 = NULL;
            work->step = 1;
            work->playStat = 0;
            work->kind = 0;
        }
        break;
    case 6:
        SES_MainTaskEnd();
        work->step = 7;
        break;
    case 7:
        if (SES_MainTaskEndCheck() == 1) {
            SEB_EndBg();
            SEC_SetCameraNoScene();
            SYS_DelTask(task);
            D_005ED160 = NULL;
            D_005ED16B = 2;
        }
        break;
    }
}

/* from ovl/sento/work/q0079/func_00571B90.c */
/* Child task: plays the battle opening cut-in and reports its end when the opening camera is done. */
void func_00571B90(Task *task)
{
    SemOpeningWork *work = (SemOpeningWork *)task->state;
    s32 result;

    switch (work->step) {
    case 0:
        SES_OpeningEnshutsuDataMake();
        SES_PlayStart();
        SEC_StartOpeningCamera();
        work->step = 1;
        break;
    case 1:
        result = SEC_JikkoIsEndCamera();
        if (result == 1) {
            ((SemEnshutsuWork *)D_005ED160->state)->playStat = 6;
            work->end = result;
            work->step = 2;
        }
        work->timer++;
        break;
    }
}

/* from ovl/sento/work/q0079/func_00571C38.c */
/* Child task: plays the command selection cut-in and, on request, the unit swap cut-in in between. */
void func_00571C38(Task *task)
{
    SemChildWork *work = (SemChildWork *)task->state;

    switch (work->step) {
    case 0:
        SES_CommandEnshutsuDataMake();
        SES_PlayStart();
        D_005ED168.state = 0;
        D_005ED168.id = 0xFF;
        D_005ED168.koeiNo = 0xFF;
        work->step = 1;
        break;
    case 1:
        {
            SemEnshutsuWork *main = (SemEnshutsuWork *)D_005ED160->state;

            if (main->playStat == 5) {
                SES_PlayStop();
                main->playStat = 6;
                work->end = 1;
                work->step = 4;
            } else if (D_005ED168.state == 1) {
                SES_KotaiEnshutsuDataCnv(D_005ED168.id, D_005ED168.koeiNo);
                SES_KotaiDataLoadTaskStart(0);
                work->step = 2;
            }
        }
        break;
    case 2:
        if (SES_KotaiDataLoadEndCheck() == 1) {
            SES_KotaiDataLoadTaskEnd();
            SES_PlayStart();
            SEC_SetChangeCamera();
            D_005ED168.state = 2;
            work->step = 3;
        }
        break;
    case 3:
        if (SES_TaskStatGet() == 3) {
            D_005ED168.state = 3;
            SES_CommandEnshutsuDataMake();
            SES_PlayStart();
            SEC_SetCommandCamera();
            work->step = 1;
        }
        break;
    }
}

/* from ovl/sento/work/q0079/func_00571DB0.c */
/* Child task: plays the cut-ins of the actions of the turn one after another, loading the files of the next one meanwhile. */
void func_00571DB0(Task *task)
{
    SemTurnPlayWork *work = (SemTurnPlayWork *)task->state;
    s32 result;
    SemEnshutsuWork *parent;

    switch (work->step) {
    case 0:
        work->dataNum = D_005ED170.dataNum;
        work->index = 0;
        if (D_005ED170.loading == 1) {
            work->step = 1;
            break;
        }
        SES_PlayStartBattle(0);
        work->step = 3;
        break;
    case 1:
    case 2:
        if (SES_EnshutsuSaiseDataLoadEndCheck() == 1) {
            SES_EnshutsuSaiseDataLoadTaskEnd();
            SES_PlayStartBattle(work->index);
            work->step = 3;
        }
        break;
    case 3:
        work->loaded = 0;
        if (work->index + 1 < work->dataNum) {
            result = SES_EnshutsuDataAnalysis(work->index + 1);
            if (result == 1) {
                SES_EnshutsuSaiseDataLoadTaskStart(0);
                work->loaded = result;
            }
        }
        work->step = 4;
    case 4:
        if (SES_TaskStatGet() == 3) {
            SES_PlayStop();
            work->index++;
            if (work->index >= work->dataNum) {
                work->step = 6;
                break;
            }
            parent = (SemEnshutsuWork *)D_005ED160->state;
            parent->playStat = 4;
            work->step = 5;
        }
        break;
    case 5:
        parent = (SemEnshutsuWork *)D_005ED160->state;
        if (parent->playStat == 2) {
            if (work->loaded == 1) {
                work->step = 2;
                break;
            }
            SES_PlayStartBattle(work->index);
            work->step = 3;
        }
        break;
    case 6:
        parent = (SemEnshutsuWork *)D_005ED160->state;
        parent->playStat = 6;
        work->end = 1;
        work->step = 7;
        break;
    }
}

/* from ovl/sento/work/q0080/func_00571F68.c */
/* Battle end task: picks the unit to show, loads and plays the end camera for the battle result. */
void func_00571F68(Task *task)
{
    SefEndWork *work = (SefEndWork *)task->state;
    SemEnshutsuWork *enshutsu;
    s32 kekka;
    s32 err;
    s32 i;

    switch (work->step) {
    case 0:
        work->unit = SES_GetLastTurnActionPlayer();
        if (work->unit == -1) {
            for (i = 0; i < 3; i++) {
                if ((s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk4 > 0) {
                    work->unit = i;
                    break;
                }
            }
        }
        SEC_ClearRgstCamera();
        work->kekka = Sento_GetSentoKekka();
        kekka = work->kekka;
        switch (kekka) {
        case 1:
            SES_WinningEnshutsuDataMake();
            SEC_LoadSentoEndCamera(8);
            work->step = kekka;
            break;
        case 2:
            SEC_LoadSentoEndCamera(9);
            work->step = kekka;
            break;
        case 3:
            SEC_LoadSentoEndCamera(10);
            work->step = kekka;
            work->unit = 13;
            break;
        default:
            PS2_SysError3("SENTO KEKKA FUKA ATAI\n", err, 0, 0, 0);
            break;
        }
        break;
    case 1:
        if (SEC_LoadIsEndCameraData() == 1) {
            SES_PlayStart();
            SEC_SetSentoEndCamera(8, work->unit);
            work->step = 4;
        }
        break;
    case 2:
        if (SEC_LoadIsEndCameraData() == 1) {
            if (work->unit == -1) {
                if (GLB_DATA->unkB89[1] != 0xFF) {
                    work->unit = 1;
                } else {
                    work->unit = 0;
                }
            }
            SEC_SetSentoEndCamera(9, work->unit);
            SES_SetModelStatusPosition(0xFF);
            work->step = 4;
        }
        break;
    case 3:
        if (SEC_LoadIsEndCameraData() == 1) {
            SEC_SetSentoEndCamera(10, work->unit);
            work->step = 4;
        }
        break;
    case 4:
        enshutsu = (SemEnshutsuWork *)D_005ED160->state;
        if (enshutsu->playStat == 5) {
            enshutsu->playStat = 6;
            work->done = 1;
            work->step = 5;
        }
        break;
    }
}

/* from ovl/sento/work/q0080/SEF_Main.c */
/* Runs every registered battle effect each frame and frees the ones that finished. */
void SEF_Main(void)
{
    s32 i;

    if (D_005ED240 != 0) {
        for (i = 0; i < 100; i++) {
            if (D_005ED178[i] != 0xFFFF) {
                if (D_005ED4A0[i].delay == 0) {
                    if (sef_effectMain(i) == 1) {
                        D_005ED178[i] = 0xFFFF;
                        if (--D_005ED240 == 0) {
                            break;
                        }
                    }
                } else {
                    D_005ED4A0[i].delay--;
                }
            }
        }
    }
    func_005739C0();
    func_00574128();
}

/* from ovl/sento/work/q0080/SEF_Init.c */
/* Clears all battle effect slots, model tables, resource pools and in-use bitmaps. */
void SEF_Init(void)
{
    s32 i;

    D_005ED240 = 0;
    for (i = 0; i < 100; i++) {
        D_005ED178[i] = 0xFFFF;
    }
    memset(D_005F9F18, 0, 0x1518);
    memset(D_005FB430, 0, 0x1068);
    memset(D_005FC498, 0, 0x960);
    memset(D_005FCDF8, 0, 0x640);
    memset(D_005FD438, 0, 0x1068);
    memset(D_005FE4A0, 0, 0xFA0);
    memset(D_005FF440, 0, 0xBB8);
    memset(D_005FFFF8, 0, 0x578);
    memset(D_00600570, 0, 0x1068);
    for (i = 0; i < 11; i++) {
        D_005F01F0[i].unk0 = 0;
        D_005F01F0[i].unk4 = 0xFFFF;
    }
    for (i = 0; i < 44; i++) {
        D_005F02D0[i].unk0 = 0;
    }
    for (i = 0; i < 100; i++) {
        D_005F1090[i].state = 0;
    }
    for (i = 0; i < 4; i++) {
        D_005F9EC0[i] = 0;
        D_005F9ED0[i] = 0;
        D_005F9EE0[i] = 0;
        D_005F9EF0[i] = 0;
        D_005F9F00[i] = 0;
    }
    for (i = 0; i < 30; i++) {
        D_005ED248[i].used = 0;
    }
}

/* from ovl/sento/work/q0080/SEF_FuncRgst.c */
/* Registers a battle effect of the given kind in a free slot (default scale and colour); returns the slot or 0xFF. */
s32 SEF_FuncRgst(u16 kind, u8 unit, u8 target, u16 arg3, u16 arg4, u16 delay, s16 arg6)
{
    u8 i = 0;
    s32 j;
    SefWork *work;
    s32 freeHandle = 0xFFFF;

    for (; i < 100; i++) {
        if (D_005ED178[i] == freeHandle) {
            D_005ED240++;
            work = &D_005ED4A0[i];
            D_005ED178[i] = kind;
            work->kind = kind;
            work->unit = unit;
            work->target = target;
            work->unkC = D_005C6420[kind].unk2;
            work->type = D_005C6420[kind].type;
            work->arg3 = arg3;
            work->arg4 = arg4;
            work->delay = delay;
            work->arg6 = arg6;
            work->unk4 = 0;
            work->unk10 = 0;
            for (j = 0; j < 30; j++) {
                work->model[j] = -1;
            }
            work->scale[0] = 1.0f;
            work->scale[1] = 1.0f;
            work->scale[2] = 1.0f;
            work->color[0] = 0;
            work->color[1] = 0;
            work->color[2] = 0;
            work->color[3] = 0;
            return i;
        }
    }
    return 0xFF;
}

/* from ovl/sento/work/q0080/SEF_FuncRgst2.c */
/* Registers a battle effect of the given kind in a free slot with its own scale and colour; returns the slot or 0xFF. */
s32 SEF_FuncRgst2(u16 kind, u8 unit, u8 target, u16 arg3, f32 *scale, u8 *color, u16 pattern, u16 delay, s16 arg8)
{
    u8 i = 0;
    s32 j;
    SefWork *work;
    s32 freeHandle = 0xFFFF;

    for (; i < 100; i++) {
        if (D_005ED178[i] == freeHandle) {
            D_005ED240++;
            work = &D_005ED4A0[i];
            D_005ED178[i] = kind;
            work->kind = kind;
            work->unit = unit;
            work->target = target;
            work->unkC = D_005C6420[kind].unk2;
            work->type = D_005C6420[kind].type;
            work->arg3 = arg3;
            work->arg4 = pattern;
            work->delay = delay;
            work->arg6 = arg8;
            work->unk4 = 0;
            work->unk10 = 0;
            for (j = 0; j < 30; j++) {
                work->model[j] = -1;
            }
            work->scale[0] = scale[0];
            work->scale[1] = scale[1];
            work->scale[2] = scale[2];
            work->color[0] = color[0];
            work->color[1] = color[1];
            work->color[2] = color[2];
            work->color[3] = color[3];
            return i;
        }
    }
    return 0xFF;
}

/* from ovl/sento/work/q0080/SEF_FuncDelete.c */
/* Frees a battle effect slot: deletes its models, particles, textures and animations and their callbacks. */
void SEF_FuncDelete(u8 no)
{
    SefWork *work = &D_005ED4A0[no];
    SefKindInfo *info = &D_005C5228[work->kind];
    SefModel *model;
    SefCallback *callback;
    s32 i;
    s32 noModel = -1;

    for (i = 0; i < info->modelNum; i++) {
        if (work->model[i] != -1) {
            model = &D_005F1090[work->model[i]];
            if (model->state == 1) {
                B3D_DelModel(model->handle);
                func_00576C90(model->handle);
                if (model->txd != -1) {
                    B3D_DelTextureDictionary(model->txd);
                    func_00576F30(model->txd);
                }
                if (model->anim != -1) {
                    B3D_DelAnimation(model->anim);
                    func_00576DE0(model->anim);
                }
                if (model->flags & 8) {
                    callback = &D_005ED248[model->callback];
                    callback->used = 0;
                    SES_ClearModelCallback(work->unit, callback->slot);
                }
                model->state = 0;
                work->model[i] = -1;
            } else if (model->state == 3) {
                B3D_DelParticle(model->handle);
                func_00577078(model->handle);
                B3D_DelTextureDictionary(model->txd);
                func_00576F30(model->txd);
                if (model->flags & 8) {
                    callback = &D_005ED248[model->callback];
                    callback->used = 0;
                    if (work->type == 9) {
                        SES_ClearFunnelCallback(callback->slot);
                    } else {
                        SES_ClearModelCallback(work->unit, callback->slot);
                    }
                }
                noModel = -1;
                model->state = 0;
                work->model[i] = noModel;
            }
        }
    }
    D_005ED178[no] = 0xFFFF;
}

/* from ovl/sento/work/q0080/SEF_GetStat.c */
/* Returns the status byte of a battle effect handle (3 when the handle is free). */
s32 SEF_GetStat(u8 no)
{
    if (D_005ED178[no] == 0xFFFF) {
        return 3;
    }
    return *(u8 *)FIFO_GetAddress(no + 1);
}

/* from ovl/sento/work/q0080/SEF_GetWorkPtr.c */
/* Returns the work area of a registered battle effect handle. */
void *SEF_GetWorkPtr(u8 no)
{
    if (D_005ED178[no] == 0xFFFF) {
        PS2_SysError3("SEF_GETWORKPTR: NOT REGIST HANDLE ERROR", no, 0, 0, 0);
    }
    return FIFO_GetAddress(no + 1);
}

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

/* from ovl/sento/work/port/func_005780C0.c */
u8 *func_005780C0(u8 *base, s32 index)
{
    return base + ((s32 *)base)[index + 3];
}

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

/* from ovl/sento/work/port/SNTEND_LoadStart.c */
void SNTEND_LoadStart(void)
{
    Task *task = SYS_RgstTask(func_00581FA8, 12, 255);
    u8 *state = task->state;
    D_005C80DC = task;
    ((s32 *)state)[2] = -1;
    state[0] = 0;
}

/* from ovl/sento/work/port/SNTEND_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SNTEND_IsEndLoad(void)
{
    return D_005C80DC == 0;
}

/* from ovl/sento/work/port/SNTEND_LoadReset.c */
void SNTEND_LoadReset(void)
{
    if (win_texHList[70] != -1) {
        B3D_DelTexture(win_texHList[70]);
        win_texHList[70] = -1;
        if (D_005C80DC != NULL) {
            s32 *state = (s32 *)D_005C80DC->state;
            if (state[2] != -1) {
                DISC_ReadCancel(state[2]);
                state[2] = -1;
            }
            SYS_DelTask(D_005C80DC);
            D_005C80DC = NULL;
        }
    }
}

/* from ovl/sento/work/port/func_00581FA8.c */
void func_00581FA8(Task *task)
{
    MenuTextureLoad *load = (MenuTextureLoad *)task->state;
    s32 fifo;
    switch (load->state) {
    case 0:
        load->readId = _DISC_RegistReadFile(0x1C2, 4, 0xFFFFFFFF);
        if (load->readId != -1) load->state = 1;
        break;
    case 1:
        if (DISC_ReadEndChk(load->readId) != 1) break;
        fifo = FIFO_GetHandle(DISC_GetFifoId(0x1C2));
        FIFO_LockMemory(fifo);
        win_texHList[70] = B3D_SetImageTexture(FIFO_GetAddress(fifo), 1, 0, -1, win_texHTop + 70);
        FIFO_UnLockMemory(fifo);
        FIFO_OpenMemory(fifo);
        SYS_DelTask(task);
        D_005C80DC = NULL;
        break;
    }
}

/* from ovl/sento/work/port/SMENU_LoadInit.c */
/* Clears the info window task pointer. */
void SMENU_LoadInit(void)
{
    D_005C80DC = NULL;
}

/* from ovl/sento/work/port/SMENU_LoadStart.c */
void SMENU_LoadStart(s32 mode)
{
    Task *task;
    MenuTextureLoad *load;
    s32 texture = win_texHList[D_005C7FF8[0]];
    if (texture != -1) return;
    if (D_005C80DC != NULL) {
        load = (MenuTextureLoad *)D_005C80DC->state;
        load->mode = mode;
    } else {
        task = SYS_RgstTask(func_00582158, 12, 255);
        load = (MenuTextureLoad *)task->state;
        D_005C80DC = task;
        load->readId = texture;
        load->mode = mode;
        load->state = 0;
    }
}

/* from ovl/sento/work/port/SMENU_IsEndLoad.c */
/* Returns 1 once the staff-roll task is gone. */
s32 SMENU_IsEndLoad(void)
{
    return D_005C80DC == 0;
}

/* from ovl/sento/work/port/func_00582158.c */
/* Load the menu texture archive and process the six party portrait slots. */
void func_00582158(Task *task)
{
    MenuTextureLoad *work = (MenuTextureLoad *)task->state;
    s32 handle;
    void *file;
    s32 i;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(0x2A2, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->readId = -1;
            handle = FIFO_GetHandle(DISC_GetFifoId(0x2A2));
            if (work->mode == 0) {
                FIFO_OpenMemory(handle);
            } else {
                handle = FIFO_GetHandle(DISC_GetFifoId(0x2A2));
                FIFO_LockMemory(handle);
                file = FIFO_GetAddress(handle);
                for (i = 0; i < 57; i++) {
                    win_texHList[D_005C7FF8[i]] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(file, i), 1, 0, -1, win_texHTop + D_005C7FF8[i]);
                }
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            work->state = 2;
            work->index = 0;
        }
        break;
    case 2:
        slot = work->index;
        if (slot == 6) {
            SYS_DelTask(task);
            D_005C80DC = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            work->fileId = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->fileId, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 3;
                work->index++;
            }
        } else {
            work->index++;
        }
        break;
    case 3:
        if (DISC_ReadEndChk(work->readId) == 1) {
            work->readId = -1;
            handle = FIFO_GetHandle(DISC_GetFifoId(work->fileId));
            if (work->mode == 0) {
                FIFO_OpenMemory(handle);
            } else {
                FIFO_LockMemory(handle);
                file = FIFO_GetAddress(handle);
                face_charaNo[work->index - 1] = GLB_DATA->unkB90[work->index - 1].unk0;
                win_texHList[work->index - 1] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(file, 0), 1, 0, -1, win_texHTop + (work->index - 1));
                win_texHList[work->index + 5] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(file, 1), 1, 0, -1, win_texHTop + 5 + work->index);
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
            }
            if (work->index == 6) {
                SYS_DelTask(task);
                D_005C80DC = NULL;
            } else {
                work->state = 2;
            }
        }
        break;
    }
}

/* from ovl/sento/work/port/SMENU_LoadReset.c */
void SMENU_LoadReset(void)
{
    if (D_005C80DC != NULL) {
        s32 *state = (s32 *)D_005C80DC->state;
        if (state[2] != -1) {
            DISC_ReadCancel(state[2]);
            state[2] = -1;
        }
        SYS_DelTask(D_005C80DC);
        D_005C80DC = NULL;
    }
}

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
