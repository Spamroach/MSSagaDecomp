#include "common.h"
#include "sub_decls.h"

/* from ovl/sub/work/n000/TekiMikataHantei.c */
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

/* from ovl/sub/work/n000/Naibu_GetNowHp.c */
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

/* from ovl/sub/work/n000/Naibu_GetMaxHp.c */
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

/* from ovl/sub/work/n000/Naibu_HpZogen.c */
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

/* from ovl/sub/work/n000/Naibu_GetNowTp.c */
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

/* from ovl/sub/work/n000/Naibu_GetMaxTp.c */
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

/* from ovl/sub/work/n000/Naibu_TpZogen.c */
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

/* from ovl/sub/work/n000/Naibu_GetItemKosu.c */
/* Returns how many of an item the party owns. */
s32 Naibu_GetItemKosu(u16 item)
{
    return NAIBU_DATA->itemKosu[item];
}

/* from ovl/sub/work/recovered/Naibu_ItemZogen.c */
/* Adjust the owned count and compact the inventory when the last copy is removed. */
void Naibu_ItemZogen(u16 itemNo, s32 num)
{
    s32 i;
    s32 j;
#ifdef __mips__
    register u16 *ids __asm__("t0");
    s32 total;
    register u32 high __asm__("t2");
    u16 *next;
    s32 limit;
    register u16 none __asm__("t3");
#else
    u16 *ids;
    s32 total;
    u16 *next;
    s32 limit;
    u16 none;
#endif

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
#ifdef __mips__
            high = (u32)&GLB_ITEM_BOX->id[1] & 0xffff0000;
#endif
            GLB_ITEM_BOX->count[itemNo] = 0;
            i = 0;
            ids = GLB_ITEM_BOX->id;
#ifdef __mips__
            /* SN uses separate empty-slot constants for the comparison and the final store. */
            __asm__("ori %0,$0,0xffff\n\tori %1,$0,0xffff"
                    : "=r"(limit), "=r"(none), "+r"(high)
                    : "r"(ids), "r"(i), "m"(GLB_ITEM_BOX->count[itemNo]));
            next = (u16 *)(high | ((u32)&GLB_ITEM_BOX->id[1] & 0xffff));
#else
            limit = none = 0xffff;
            next = ids + 1;
#endif
            for (; i < 983; i++) {
                if (ids[i] == itemNo) {
                    j = i;
                    if (j < 982 && itemNo != limit) {
                        do {
                            next[j - 1] = next[j];
                            j++;
                        } while (j < 982 && next[j - 1] != 0xffff);
                    }
                    ids[j] = none;
                }
            }
        } else {
            GLB_ITEM_BOX->count[itemNo] = total;
        }
    }
}

/* from ovl/sub/work/n001/Naibu_SetStockUnitParts.c */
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

/* from ovl/sub/work/n002/Naibu_ItemUse.c */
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
        SubWinNaibu_ItemUse(itemNo, unitNo);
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
            func_0067D4A0(unitNo, 3);
            break;
        case 0x369:
            func_0067D4A0(unitNo, 10);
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
                    func_0067D4A0(unitNo, 10);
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

/* from ovl/sub/work/n003/Naibu_TechUse.c */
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

/* from ovl/sub/work/n003/Naibu_GetMsJyotaiIjyo.c */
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

/* from ovl/sub/work/n003/Naibu_MsJyotaiChk.c */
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

/* from ovl/sub/work/n003/Naibu_GetCharJyotaiIjyo.c */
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

/* from ovl/sub/work/recovered/Naibu_CharJyotaiChk.c */
s32 Naibu_CharJyotaiChk(u8 no, s8 jyotai)
{
    s8 list[4];
    s32 count;
    s32 i;

    count = Naibu_GetCharJyotaiIjyo(no, list);
    if (count == -1) {
        return -1;
    }
    if (jyotai == 0xA) {
        return count > 0;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == jyotai) {
            return 1;
        }
    }
    return 0;
}

/* from ovl/sub/work/n003/Naibu_SetMsJyotaiIjyo.c */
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
            return func_0(no, jyotai);
        }
        return -1;
    }
}

/* from ovl/sub/work/n003/Naibu_SetMsJyotaiFukusu.c */
/* Gives the unit's MS every status ailment of a -1 terminated list (at most 6). */
void Naibu_SetMsJyotaiFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiIjyo(no, list[i]);
    }
}

/* from ovl/sub/work/n003/Naibu_SetCharJyotaiIjyo.c */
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
            return func_0(no, jyotai);
        }
        return -1;
    }
}

/* from ovl/sub/work/recovered/Naibu_SetCharJyotaiFukusu.c */
void Naibu_SetCharJyotaiFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 4 && list[i] != -1; i++) {
        Naibu_SetCharJyotaiIjyo(no, list[i]);
    }
}

/* from ovl/sub/work/n004/Naibu_SetMsJyotaiKaijyo.c */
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
                func_0(id, jyotai);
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
            return func_0(id, jyotai);
        }
        return -1;
    }
    return -1;
}

/* from ovl/sub/work/recovered/Naibu_SetMsKaijyoFukusu.c */
void Naibu_SetMsKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 6 && list[i] != -1; i++) {
        Naibu_SetMsJyotaiKaijyo(no, list[i]);
    }
}

/* from ovl/sub/work/n004/Naibu_SetCharJyotaiKaijyo.c */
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
                func_0(id, 10);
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
        return func_0(id, jyotai);
    }
    return 0;
}

/* from ovl/sub/work/recovered/Naibu_SetCharKaijyoFukusu.c */
void Naibu_SetCharKaijyoFukusu(u8 no, s8 *list)
{
    s32 i;

    for (i = 0; i < 4 && list[i] != -1; i++) {
        Naibu_SetCharJyotaiKaijyo(no, list[i]);
    }
}

/* from ovl/sub/work/n004/Naibu_GetMsKakuto.c */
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

/* from ovl/sub/work/recovered/Naibu_GetMsShageki.c */
s32 Naibu_GetMsShageki(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 value;

    if (side == 1) {
        value = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[2];
    } else if (side == 2) {
        value = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[1];
    } else {
        return -1;
    }
    return value;
}

/* from ovl/sub/work/n004/Naibu_GetMsSoko.c */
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

/* from ovl/sub/work/recovered/Naibu_GetMsSpeed.c */
s32 Naibu_GetMsSpeed(u8 id)
{
    s32 side = TekiMikataHantei(id);
    s32 value;

    if (side == 1) {
        value = (s16)GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk16[4];
    } else if (side == 2) {
        value = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk2].unk18[3];
    } else {
        return -1;
    }
    return value;
}

/* from ovl/sub/work/n004/Naibu_GetCharKakuto.c */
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

/* from ovl/sub/work/recovered/Naibu_GetCharShageki.c */
s32 Naibu_GetCharShageki(u8 id)
{
    s8 list[16];
    s8 side;
    s16 value;
    s32 count;
    s32 i;

    side = TekiMikataHantei(id);
    if (side == 1) {
        value = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[id]].unk0].unk14[2];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else if (side == 2) {
        value = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[id - 6].unk0].unk4].unk10[2];
        count = Naibu_GetCharJyotaiIjyo(id, list);
    } else {
        return -1;
    }
    for (i = 0; i < count; i++) {
        if (list[i] == 5) {
            value -= value / 2;
            break;
        }
        if (list[i] == 4) {
            value -= value * 30 / 100;
            break;
        }
    }
    return value;
}

/* from ovl/sub/work/n004/Naibu_GetCharHanno.c */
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

/* from ovl/sub/work/n004/Naibu_GetCharChiryoku.c */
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

/* from ovl/sub/work/n005/Naibu_GetCharSeishin.c */
/* Lists the status ailments (bits 0-8 of the pilot status word) of a party member or enemy into dst (up to 4, -1 terminated) and returns their count, or -1 for an invalid unit. */
extern s32 TekiMikataHantei(u8 id);
extern s32 Naibu_GetCharJyotaiIjyo(u8 no, s8 *dst);
/* code */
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

/* from ovl/sub/work/n005/ComonNaibu_GetSobiPos.c */
/* Lists the status ailments (bits 0-8 of the pilot status word) of a party member or enemy into dst (up to 4, -1 terminated) and returns their count, or -1 for an invalid unit. */
extern s32 TekiMikataHantei(u8 id);
/* code */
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

/* from ovl/sub/work/recovered/ComonNaibu_SetKakutokuExp.c */
/* Lists the status ailments (bits 0-8 of the pilot status word) of a party member or enemy into dst (up to 4, -1 terminated) and returns their count, or -1 for an invalid unit. */
extern s32 GetPartyMemberIdx(u16 charNo);
extern s32 func_0067D740(s32 rate, s32 level);
extern u32 glb_nextLvlExp[];
extern s8 glb_lvUpStatus[][6];
extern const s16 glb_lvSkTbl[][49];
/* code */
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
            chara->unk14[0] += func_0067D740(glb_lvUpStatus[chara->unk74][0], chara->unkE);
            chara->unk14[1] += func_0067D740(glb_lvUpStatus[chara->unk74][1], chara->unkE);
            chara->unk14[2] += func_0067D740(glb_lvUpStatus[chara->unk74][2], chara->unkE);
            chara->unk14[3] += func_0067D740(glb_lvUpStatus[chara->unk74][3], chara->unkE);
            chara->unk14[4] += func_0067D740(glb_lvUpStatus[chara->unk74][4], chara->unkE);
            chara->unk14[5] += func_0067D740(glb_lvUpStatus[chara->unk74][5], chara->unkE);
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

/* from ovl/sub/work/n006/ComonNaibu_PutOnNaizoParts.c */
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
            if (func_0067D398(ms->unk22[i].part)) {
                if (ms->unk22[i].part == part[kind]) {
                    slot[kind] = i;
                    have[kind - 1] = 1;
                }
            } else {
                have[kind - 1] = 1;
            }
        } else if (ms->unk22[i].type == 5) {
            func_0067D3D8(&ms, i);
            i--;
        }
    }
    if (pos >= 0) {
        type = ms->unk22[pos].type;
        if (type == 0) {
            ret = ComonNaibu_NackleSobiChk(ms);
            if (part[1] != 0xFFFF && slot[1] < 0) {
                if (func_0067D330(info[1]->unkF) == 0) {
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
                if (func_0067D330(info[1]->unkF) == 1) {
                    ms->unk22[pos].part = part[1];
                    slot[1] = pos;
                } else {
                    func_0067D3D8(&ms, pos);
                    have[0] = 0;
                }
            } else {
                func_0067D3D8(&ms, pos);
                have[0] = 0;
            }
        } else if (type == 4) {
            if (part[2] != 0xFFFF && slot[2] < 0) {
                if (func_0067D330(info[2]->unkF) == 1) {
                    ms->unk22[pos].part = part[2];
                    slot[2] = pos;
                } else {
                    func_0067D3D8(&ms, pos);
                    have[1] = 0;
                }
            } else {
                func_0067D3D8(&ms, pos);
                have[1] = 0;
            }
        } else {
            func_0067D3D8(&ms, pos);
        }
    }
    if (state == 0) {
        ret = ComonNaibu_NackleSobiChk(ms);
        empty = func_0067D2F8(ms);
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
        ret = func_0067D330(info[1]->unkF);
        if (ret == 0) {
            if (state == 0) {
                empty = func_0067D2F8(ms);
                if (empty >= 0) {
                    state = 1;
                    ms->unk22[empty].type = 0;
                    ms->unk22[empty].part = part[1];
                }
            } else if (state == 1) {
                for (i = 0; i < 6; i++) {
                    if (ms->unk22[i].type != 0xFFFF) {
                        if (func_0067D330(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF) == 0) {
                            ms->unk22[i].part = part[1];
                        }
                    }
                }
            }
        } else if (ret == 1) {
            if (have[0] == 0) {
                empty = func_0067D2F8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 3;
                    ms->unk22[empty].part = part[1];
                }
            }
        }
    }
    if (part[2] != 0xFFFF && slot[2] < 0) {
        ret = func_0067D330(info[2]->unkF);
        if (ret == 0) {
            if (state == 0) {
                empty = func_0067D2F8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 0;
                    ms->unk22[empty].part = part[2];
                }
            }
        } else if (ret == 1) {
            if (have[1] == 0) {
                empty = func_0067D2F8(ms);
                if (empty >= 0) {
                    ms->unk22[empty].type = 4;
                    ms->unk22[empty].part = part[2];
                }
            }
        }
    }
    if (part[0] != 0xFFFF) {
        empty = func_0067D2F8(ms);
        if (empty >= 0) {
            ms->unk22[empty].type = 5;
            ms->unk22[empty].part = part[0];
        }
    }
}

/* from ovl/sub/work/n006/ComonNaibu_GetMsTokushu.c */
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

/* from ovl/sub/work/n007/ComonNaibu_AddPartyMember.c */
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

/* from ovl/sub/work/n007/ComonNaibu_DelPartyMember.c */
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
        func_0067D7B8(charNo);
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

/* from ovl/sub/work/n007/ComonNaibu_GetMsParam.c */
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

/* from ovl/sub/work/n007/ComonNaibu_GetCharaParam.c */
/* Fills out[0..4] with the five pilot parameters of a character, clamped for display. */
void ComonNaibu_GetCharaParam(u16 charNo, s32 *out)
{
    out[0] = ComonNaibu_MakeParam(func_0067DAC8(charNo), 0);
    out[1] = ComonNaibu_MakeParam(func_0067DB78(charNo), 0);
    out[2] = ComonNaibu_MakeParam(func_0067D9D0(charNo), 0);
    out[3] = ComonNaibu_MakeParam(func_0067DD20(charNo), 0);
    out[4] = ComonNaibu_MakeParam(func_0067DC28(charNo), 0);
}

/* from ovl/sub/work/n007/ComonNaibu_MakeParam.c */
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

/* from ovl/sub/work/n007/ComonNaibu_GetTairetsuNo.c */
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

/* from ovl/sub/work/n007/ComonNaibu_GetTechKaihukuryo.c */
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

/* from ovl/sub/work/n007/ComonNaibu_NaizoKakutoChk.c */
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

/* from ovl/sub/work/n008/ComonNaibu_DelPartyMemberSobi.c */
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

/* from ovl/sub/work/n008/ComonNaibu_DelPartyMemberMs.c */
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

/* from ovl/sub/work/n008/ComonNaibu_CulcKaizoParam.c */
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

/* from ovl/sub/work/n008/ComonNaibu_CulcHpUp.c */
/* Returns hp raised by rate/10000 of its share of maxHp (hp * 10000 / maxHp). */
s32 ComonNaibu_CulcHpUp(s32 hp, s32 maxHp, s16 rate)
{
    return hp + rate * (hp * 10000 / maxHp) / 10000;
}

/* from ovl/sub/work/n008/ComonNaibu_NackleSobiChk.c */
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

/* from ovl/sub/work/n008/ComonNaibu_GetNackle.c */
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

/* from ovl/sub/work/n008/GetPartyMemberIdx.c */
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

/* from ovl/sub/work/n008/ComonNaibu_SetStockUnitParam.c */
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

/* from ovl/sub/work/n009/func_0067D2F8.c */
/* Returns the first free slot (0-5) of an MS's first equipment list, or -1 when it is full. */
s32 func_0067D2F8(GlbRec1DA8 *ms)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].type == 0xFFFF) {
            return i;
        }
    }
    return -1;
}

/* from ovl/sub/work/n009/func_0067D330.c */
/* Classifies a part/weapon kind (1-36) into group 0, 1 or 2; -1 when out of range. */
s32 func_0067D330(s16 kind)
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

/* from ovl/sub/work/n009/func_0067D398.c */
/* Tells whether the given item's detail record is of kind 5. */
s32 func_0067D398(u16 itemNo)
{
    return GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20].unkE == 5;
}

/* from ovl/sub/work/n009/func_0067D3D8.c */
/* Removes entry idx from both equipment lists of an MS: moves the following entries up and marks the freed last one empty. */
void func_0067D3D8(GlbRec1DA8 **ms, s32 idx)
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

/* from ovl/sub/work/n009/func_0067D4A0.c */
/* Adds to a unit's boost counter (party member or enemy), clamps it to 0..max (3 while status bit 2 is set) and returns the new value; -1 for an invalid unit. */
s32 func_0067D4A0(u8 id, s32 add)
{
    s32 max;
    s32 side;
    u8 *counter;

    max = func_0(id);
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

/* from ovl/sub/work/n009/Naibu_GetMsTokushu.c */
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

/* from ovl/sub/work/n009/func_0067D6E8.c */
/* Returns the battle order position (0-5) of the given character, or -1. */
s32 func_0067D6E8(u16 charNo)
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

/* from ovl/sub/work/recovered/func_0067D740.c */
/* Level-up gain of one status: base + (base + 1) * level / 60 plus a random -1..+1, never negative. */
s32 func_0067D740(s32 base, s32 level)
{
    s32 random;
    s32 gain;

    random = ((RND_Godo0() >> 8) * 3 >> 24) - 1;
    gain = base + (base + 1) * level / 60 + random;
    return (gain >= 0) ? gain : 0;
}

/* from ovl/sub/work/n010/func_0067D7B8.c */
/* Moves a party MS into a new stock-unit slot: name, parts, tuning levels and option data, then recomputes its parameters. */
void func_0067D7B8(u16 msNo)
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

/* from ovl/sub/work/n010/func_0067D9D0.c */
/* Returns a character's parameter 3 adjusted by the party member's status (bit 5: -50%, bit 4: -30%) and the MS bonus flags (+1/5 or +1/10). */
s32 func_0067D9D0(u16 charNo)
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

/* from ovl/sub/work/n010/func_0067DAC8.c */
/* Returns a character's parameter 1 adjusted by the party member's status (bit 5: -50%, bit 4: -30%). */
s32 func_0067DAC8(u16 charNo)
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

/* from ovl/sub/work/recovered/func_0067DB78.c */
s32 func_0067DB78(u16 charNo)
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

/* from ovl/sub/work/n010/func_0067DC28.c */
/* Returns a character's parameter 5 adjusted by the party member's status (bit 5: -50%, bit 4: -30%) and the MS bonus flags (+1/5 or +1/10). */
s32 func_0067DC28(u16 charNo)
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

/* from ovl/sub/work/recovered/func_0067DD20.c */
s32 func_0067DD20(u16 charNo)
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

/* from ovl/sub/work/n010/SubWinNaibu_ItemUse.c */
/* Uses a tuning item (888-890) on a party member's MS: raises HP, attack or armour by one tuning step and counts the level. */
void SubWinNaibu_ItemUse(s16 itemNo, u8 id)
{
    GlbRecB90 *member;
    GlbRec1DA8 *ms;
    u8 *level;
    s16 up;
    u16 base;
    u16 base2;
    u16 bodyNo;

    switch (itemNo) {
    case 885:
    case 886:
    case 887:
        break;
    case 888:
        if (TekiMikataHantei(id) == 1) {
            member = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]];
            ms = &GLB_DATA->unk1DA8[member->unk0];
            level = &GLB_DATA->unk1DA8[member->unk0].unk12;
            bodyNo = ms->unk52[0];
            up = ComonNaibu_CulcKaizoParam(GLB_DATA->unkF6A8[GLB_DATA->unk22FC[bodyNo].unk20].unk2, *level, 0);
            member->unk4 = ComonNaibu_CulcHpUp((s16)member->unk4, (s16)ms->unk16[0], up);
            ms->unk16[0] = (s16)ms->unk16[0] + up;
            (*level)++;
        } else {
            for (;;) {
                /* not a party member: hangs */
            }
        }
        break;
    case 889:
        if (TekiMikataHantei(id) == 1) {
            member = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]];
            ms = &GLB_DATA->unk1DA8[member->unk0];
            level = &GLB_DATA->unk1DA8[member->unk0].unk13;
            bodyNo = ms->unk52[0];
            base = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[bodyNo].unk20].unk6;
            base2 = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[bodyNo].unk20].unk8;
            ms->unk16[1] += ComonNaibu_CulcKaizoParam(base, *level, 1);
            ms->unk16[2] += ComonNaibu_CulcKaizoParam(base2, *level, 1);
            (*level)++;
        } else {
            for (;;) {
                /* not a party member: hangs */
            }
        }
        break;
    case 890:
        if (TekiMikataHantei(id) == 1) {
            member = &GLB_DATA->unkB90[GLB_DATA->unkB89[id]];
            ms = &GLB_DATA->unk1DA8[member->unk0];
            level = &GLB_DATA->unk1DA8[member->unk0].unk14;
            bodyNo = ms->unk52[0];
            ms->unk16[4] += ComonNaibu_CulcKaizoParam(GLB_DATA->unkF6A8[GLB_DATA->unk22FC[bodyNo].unk20].unkC, *level, 2);
            (*level)++;
        } else {
            for (;;) {
                /* not a party member: hangs */
            }
        }
        break;
    }
}

/* from ovl/sub/work/n010/SubWinNaibu_ItemCmdChk.c */
/* Item command check: 0 when the item list holds at least one item, -1 when it is empty. */
s32 SubWinNaibu_ItemCmdChk(void)
{
    s32 i;

    for (i = 0; i < 983; i++) {
        if (GLB_DATA->unk4[i] != 0xFFFF) {
            return 0;
        }
    }
    return -1;
}

/* from ovl/sub/work/n010/SubWinNaibu_TechCmdChk.c */
/* Tech command check: 0 when some party member has enough TP for their first tech (and it is not of kind 14), -1 otherwise or in mode 5. */
s32 SubWinNaibu_TechCmdChk(void)
{
    s32 i;
    s32 j;
    s16 tp;
    u16 *tech;

    if (GLB_DATA->unk225AD >= 2 && GLB_DATA->unk225AD <= 4) {
    } else if (GLB_DATA->unk225AD == 5) {
        return -1;
    }
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            tech = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk20;
            tp = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk2;
            /* only the first tech slot is ever looked at: the pointer is never advanced */
            for (j = 0; *tech != 0xFFFF && j < 28; j++) {
                if (tp >= GLB_DATA->unk116D8[*tech].unk18 && GLB_DATA->unk116D8[*tech].unk1A != 14) {
                    return 0;
                }
            }
        }
    }
    return -1;
}

/* from ovl/sub/work/n010/SubWinNaibu_SobiCmdChk.c */
/* Equip command check: 0 when the item list holds at least one item of kind 1 (equipment), -1 otherwise. */
s32 SubWinNaibu_SobiCmdChk(void)
{
    s32 i;

    for (i = 0; i < 983; i++) {
        if (GLB_DATA->unk4[i] != 0xFFFF) {
            if (GLB_DATA->unk22FC[GLB_DATA->unk4[i]].unk1F == 1) {
                return 0;
            }
        }
    }
    return -1;
}

/* from ovl/sub/work/n011/SubWinNaibu_ChangeCmdChk.c */
/* Returns 0 when the party has at least two members (so the order can be changed), else -1. */
s32 SubWinNaibu_ChangeCmdChk(void)
{
    s32 count = 0;
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            count++;
        }
    }
    if (count > 1) {
        return 0;
    }
    return -1;
}

/* from ovl/sub/work/n011/SubWinNaibu_ItemUseChk.c */
/* Returns 0 when the item can be used from the menu in the current scene (a usable target exists), else -1. */
s32 SubWinNaibu_ItemUseChk(u16 itemNo)
{
    s32 i;
    u8 kind;
    u8 group;
    u16 dataNo;

    group = GLB_DATA->unk22FC[itemNo].unk1F;
    dataNo = GLB_DATA->unk22FC[itemNo].unk20;
    if (group != 0) {
        return -1;
    }
    kind = GLB_DATA->unkBC94[dataNo].unk0;
    switch (GLB_DATA->unk225AD) {
    case 2:
    case 3:
    case 4:
        if (kind < 2) {
            for (i = 0; i < 6; i++) {
                if (GLB_DATA->unkB89[i] != 0xFF) {
                    if (SubWinNaibu_SelectItemTaishoChk(itemNo, i) == 0) {
                        return 0;
                    }
                }
            }
            return -1;
        }
        break;
    case 5:
        if (kind == 2 || kind == 0) {
            return 0;
        }
        break;
    default:
        return -1;
    }
    return -1;
}

/* from ovl/sub/work/n011/SubWinNaibu_TechUseChk.c */
/* Returns 0 when the technique can be used from the menu on at least one party member, else -1. */
s32 SubWinNaibu_TechUseChk(u8 userNo, u16 techNo)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            if (SubWinNaibu_SelectTechTaishoChk(userNo, techNo, i) == 0) {
                return 0;
            }
        }
    }
    return -1;
}

/* from ovl/sub/work/n011/SubWinNaibu_SelectItemTaishoChk.c */
/* Returns 0 when the party owns the item and it would have an effect on party member targetNo in the current scene, else -1. */
s32 SubWinNaibu_SelectItemTaishoChk(u16 itemNo, u8 targetNo)
{
    s32 i;
    s32 msJyotai;
    u16 charJyotai;
    s16 hp;
    s16 tp;
    s16 maxHp;
    s16 maxTp;
    u8 member;
    u8 msNo;

    if ((s8)GLB_DATA->unk7B2[itemNo] == 0) {
        return -1;
    }
    if (GLB_DATA->unkB89[targetNo] == 0xFF) {
        return -1;
    }
    member = GLB_DATA->unkB89[targetNo];
    charJyotai = GLB_DATA->unkB90[member].unk6;
    hp = GLB_DATA->unkB90[member].unk4;
    tp = GLB_DATA->unkB90[member].unk2;
    msJyotai = GLB_DATA->unkB90[member].unk8;
    maxHp = GLB_DATA->unk1DA8[GLB_DATA->unkB90[member].unk0].unk16[0];
    maxTp = GLB_DATA->unk1880[GLB_DATA->unkB90[member].unk0].unk14[0];
    switch (itemNo) {
    case 0x354:
    case 0x355:
    case 0x356:
    case 0x357:
    case 0x358:
    case 0x359:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (maxHp - hp > 0) {
            return 0;
        }
        break;
    case 0x35A:
        if (msJyotai & 0x40) {
            return 0;
        }
        break;
    case 0x35D:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (msJyotai & 1) {
            return 0;
        }
        break;
    case 0x360:
        if (msJyotai != 0) {
            return 0;
        }
        break;
    case 0x361:
        for (i = 0; i < 6; i++) {
            if (member != 0xFF) {
                if (GLB_DATA->unkB90[member].unk8 != 0) {
                    return 0;
                }
            }
        }
        return -1;
    case 0x36D:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (charJyotai & 0x10) {
            return 0;
        }
        if (charJyotai & 0x20) {
            return 0;
        }
        break;
    case 0x36E:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (charJyotai != 0) {
            return 0;
        }
        break;
    case 0x36F:
        for (i = 0; i < 6; i++) {
            if (member != 0xFF) {
                if (GLB_DATA->unkB90[member].unk6 != 0) {
                    return 0;
                }
            }
        }
        return -1;
    case 0x370:
    case 0x371:
    case 0x372:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (maxTp - tp > 0) {
            return 0;
        }
        break;
    case 0x375:
        if (GLB_DATA->unk225AD == 4) {
            if (EvtGetHensu(0x4D) == 0) {
                return 0;
            }
            return -1;
        }
        break;
    case 0x376:
        if (GLB_DATA->unk22B2C != 0 && GLB_DATA->unk225AD == 2) {
            if (EvtGetHensu(0x4E) == 0) {
                return 0;
            }
            return -1;
        }
        break;
    case 0x377:
        if (GLB_DATA->unk225AD != 4 && GLB_DATA->unk225AD != 2) {
            return -1;
        }
        return 0;
    case 0x378:
        if (msJyotai & 0x40) {
            return -1;
        }
        msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[targetNo]].unk0;
        if (GLB_DATA->unk1DA8[msNo].unk12 < 8) {
            return 0;
        }
        break;
    case 0x379:
        if (msJyotai & 0x40) {
            return -1;
        }
        msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[targetNo]].unk0;
        if (GLB_DATA->unk1DA8[msNo].unk13 < 8) {
            return 0;
        }
        break;
    case 0x37A:
        if (msJyotai & 0x40) {
            return -1;
        }
        msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[targetNo]].unk0;
        if (GLB_DATA->unk1DA8[msNo].unk14 < 8) {
            return 0;
        }
        break;
    }
    return -1;
}

/* from ovl/sub/work/n011/SubWinNaibu_SelectTechTaishoChk.c */
/* Returns 0 when userNo has the TP for the technique and it would have an effect on party member targetNo in the current scene, else -1. */
s32 SubWinNaibu_SelectTechTaishoChk(u8 userNo, u16 techNo, u8 targetNo)
{
    s32 i;
    s32 msJyotai;
    u16 charJyotai;
    s16 hp;
    s16 maxHp;
    u8 member;

    if (GLB_DATA->unk116D8[techNo].unk18 > (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[userNo]].unk2) {
        return -1;
    }
    if (GLB_DATA->unkB89[targetNo] == 0xFF) {
        return -1;
    }
    member = GLB_DATA->unkB89[targetNo];
    hp = GLB_DATA->unkB90[member].unk4;
    maxHp = GLB_DATA->unk1DA8[GLB_DATA->unkB90[member].unk0].unk16[0];
    charJyotai = GLB_DATA->unkB90[member].unk6;
    msJyotai = GLB_DATA->unkB90[member].unk8;
    switch (techNo) {
    case 0x12:
    case 0x13:
    case 0x14:
    case 0x15:
    case 0x34:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (hp < maxHp) {
            return 0;
        }
        return -1;
    case 0x16:
    case 0x17:
        if (msJyotai & 0x40) {
            return 0;
        }
        return -1;
    case 0x18:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (msJyotai & 1) {
            return 0;
        }
        return -1;
    case 0x1E:
    case 0x1F:
        if (msJyotai != 0) {
            return 0;
        }
        return -1;
    case 0x36:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (charJyotai & 0x10) {
            return 0;
        }
        if (charJyotai & 0x20) {
            return 0;
        }
        return -1;
    case 0x37:
        if (msJyotai & 0x40) {
            return -1;
        }
        if (charJyotai != 0) {
            return 0;
        }
        return -1;
    case 0x38:
        for (i = 0; i < 6; i++) {
            member = GLB_DATA->unkB89[i];
            if (member != 0xFF) {
                msJyotai = GLB_DATA->unkB90[member].unk8;
                charJyotai = GLB_DATA->unkB90[member].unk6;
                if (!(msJyotai & 0x40) && charJyotai != 0) {
                    return 0;
                }
            }
        }
        return -1;
    case 0x3B:
        if (GLB_DATA->unk225AD == 4) {
            if (EvtGetHensu(0x4D) == 0) {
                return 0;
            }
            return -1;
        }
        return -1;
    case 0x3C:
        if (GLB_DATA->unk22B2C != 0 && GLB_DATA->unk225AD == 2) {
            if (EvtGetHensu(0x4E) == 0) {
                return 0;
            }
            return -1;
        }
        return -1;
    case 0x3D:
    case 0x3E:
        if (GLB_DATA->unk225AD != 4 && GLB_DATA->unk225AD != 2) {
            return -1;
        }
        return 0;
    default:
        return -1;
    }
}

/* from ovl/sub/work/n011/SubWinNaibu_SobiHenkoKanoChk.c */
/* Returns 1 when the equipment of the party member's MS may be changed. */
s32 SubWinNaibu_SobiHenkoKanoChk(u8 memberNo)
{
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0].unk76 & 2) {
        return 0;
    }
    return 1;
}

/* from ovl/sub/work/n011/SubWinNaibu_GetSobiHenkaryo.c */
/* Computes the four MS parameters the member's MS would have after putting the new weapon into the slot (clamped for display). */
void SubWinNaibu_GetSobiHenkaryo(SubWinSobiHenko *henko, s32 *out)
{
    s32 now[4];
    s32 old[4];
    GlbRec1DA8 *ms;
    GlbRecBFA8 *info;
    u16 oldPart;
    u16 i;

    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[henko->memberNo]].unk0];
    oldPart = ms->unk22[henko->slot].part;
    if (oldPart != 0xFFFF) {
        old[0] = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[oldPart].unk20].unk8;
        old[2] = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[oldPart].unk20].unkA;
        old[3] = (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[oldPart].unk20].unkC;
    } else {
        old[0] = 0;
        old[1] = 0;
        old[2] = 0;
        old[3] = 0;
    }
    info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[henko->part].unk20];
    now[0] = (s16)ms->unk16[1] + (s16)info->unk8 - old[0];
    now[1] = (s16)ms->unk16[2];
    now[2] = (s16)ms->unk16[3] + (s16)info->unkA - old[2];
    now[3] = (s16)ms->unk16[4] + (s16)info->unkC - old[3];
    for (i = 0; i < 4; i++) {
        out[i] = ComonNaibu_MakeParam(now[i], 0);
    }
}

/* from ovl/sub/work/n011/SubWinNaibu_SetMsSobi.c */
/* Puts the chosen weapon into the slot of the member's MS, adds its parameter bonuses and rebuilds the built-in weapons and special flags. */
void SubWinNaibu_SetMsSobi(SubWinSobiHenko *henko)
{
    GlbRec1DA8 *ms;

    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[henko->memberNo]].unk0];
    ms->unk3A[henko->slot].type = henko->oldType;
    ms->unk3A[henko->slot].part = henko->oldPart;
    if (henko->part != 0xFFFF) {
        ms->unk22[henko->slot].type = henko->type;
        ms->unk22[henko->slot].part = henko->part;
        ms->unk16[1] += GLB_DATA->unkBFA8[GLB_DATA->unk22FC[henko->part].unk20].unk8;
        ms->unk16[3] += GLB_DATA->unkBFA8[GLB_DATA->unk22FC[henko->part].unk20].unkA;
        ms->unk16[4] += GLB_DATA->unkBFA8[GLB_DATA->unk22FC[henko->part].unk20].unkC;
        ComonNaibu_PutOnNaizoParts(GLB_DATA->unkB90[GLB_DATA->unkB89[henko->memberNo]].unk0, -1);
        ComonNaibu_GetMsTokushu(henko->memberNo, &ms->unk74);
    }
}

/* from ovl/sub/work/n012/SubWinNaibu_DelMsSobi.c */
/* Takes the weapon in slot pos off party member no's MS: subtracts its three stat bonuses, rebuilds the built-in weapon slots and the special-ability flags. */
void SubWinNaibu_DelMsSobi(u8 no, s8 pos)
{
    GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0];
    u16 part = ms->unk22[pos].part;

    ms->unk16[1] -= GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part].unk20].unk8;
    ms->unk16[3] -= GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part].unk20].unkA;
    ms->unk16[4] -= GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part].unk20].unkC;
    ComonNaibu_PutOnNaizoParts(GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0, pos);
    ComonNaibu_GetMsTokushu(no, &ms->unk74);
}

/* from ovl/sub/work/n012/SBMF_SubMainBoot.c */
/* Starts the sub-screen (camp menu) main task unless it is already running, and clears the map-item request. */
void SBMF_SubMainBoot(void)
{
    Task *task;

    if (D_006A6610 == NULL) {
        task = SYS_RgstTask(func_0067F010, 0x5C, 0x64);
        memset(task->state, 0, 0x5C);
        D_006A6610 = task;
        SBMV_mapitem.unk0 = 0;
        SBMV_mapitem.unk7 = 0;
    }
}

/* from ovl/sub/work/n012/SBMF_SubMainQuery.c */
/* Returns 1 while the sub-screen main task exists. */
s32 SBMF_SubMainQuery(void)
{
    return D_006A6610 != NULL;
}

/* from ovl/sub/work/n012/SBMF_GlbSaveMapItem.c */
/* Stores the pending map-item request (kind in the low nibble, target in the high one) in the save data. */
void SBMF_GlbSaveMapItem(void)
{
    if (SBMV_mapitem.unk0 != 0) {
        GLB_DATA->unk22D23 = (GLB_DATA->unk22D23 & 0xF0) | (SBMV_mapitem.unk0 & 0xF);
        GLB_DATA->unk22D23 = (GLB_DATA->unk22D23 & 0xF) | (SBMV_mapitem.unk6 << 4);
    }
}

/* from ovl/sub/work/n012/SBMF_GlbLoadMapItem.c */
/* Reads the map-item request back from the save data: stores the item number in *itemNo and returns the request kind (0 = none). */
s32 SBMF_GlbLoadMapItem(s32 *itemNo)
{
    SbmMapItemEntry *table;
    s32 num;
    s32 kind;
    s32 target;
    s32 i;

    *itemNo = 0xFFFF;
    kind = GLB_DATA->unk22D23 & 0xF;
    if (kind == 0) {
        return 0;
    }
    if (kind == 1) {
        num = 3;
        table = D_006A6628;
    } else {
        num = 4;
        table = D_006A6640;
    }
    target = ((GLB_DATA->unk22D23 & 0xF0) == 0x30) ? 3 : 4;
    for (i = 0; i < num; i++) {
        if (table[i].unk4 == target) {
            *itemNo = table[i].unk2;
            return (s32)(GLB_DATA->unk22D23 << 28) >> 28;
        }
    }
    return 0;
}

/* from ovl/sub/work/n012/func_0067F010.c */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0067F010(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_006A6658[work->unk0](work) != 1);
}

/* from ovl/sub/work/n012/func_0067F070.c */
/* Sub-screen state 0: initialises every panel and window, opens the background and the info window and goes on to the command state. */
s32 func_0067F070(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        SUBGAMEN_CmdPanelInit();
        SUBGAMEN_CharaPanelInit();
        SUBGAMEN_TimePanelInit();
        SUBGAMEN_SelectItemWinInit();
        SUBGAMEN_SelectTechWinInit();
        SUBGAMEN_SelectCharaWinInit();
        SUBGAMEN_ItemSortWinInit();
        SUBGAMEN_StatusWinInit();
        SUBGAMEN_SobiSetUpWinInit();
        SUBGAMEN_MSInfoWinInit();
        SUBGAMEN_SobiInfoWinInit();
        SUBGAMEN_TokushuInfoWinInit();
        SUBGAMEN_SelectBusoWinInit();
        SUBGAMEN_SelectArmWinInit();
        SUBGAMEN_WarningWinInit();
        SUBGAMEN_SelectTownWinInit();
        SUBGAMEN_BGInit();
        INFOW_Init();
        work->unk2++;
    case 1:
        SUBGAMEN_BGOpen();
        INFOW_Open(-1, NULL);
        work->unk6 = 0;
        work->unk4 = func_00680E10();
        func_00682B50(work);
        work->unk0 = 2;
        work->unk8 = work->unk14;
        work->unk2 = 0;
        return 0;
    }
}

/* from ovl/sub/work/n012/func_0067F188.c */
/* Sub-screen state 1 (leaving): closes the open windows, then waits until every window reports its close animation finished and deletes the main task. */
s32 func_0067F188(SubMainWork *work)
{
    s32 busy;
    s32 i;

    switch (work->unk2) {
    case 0:
        switch (work->unk58) {
        case 0:
            break;
        case 2:
            SUBGAMEN_SelectTownWinClose();
        case 1:
            SUBGAMEN_SelectItemWinClose();
            break;
        case 4:
            SUBGAMEN_SelectTownWinClose();
        case 3:
            SUBGAMEN_SelectTechWinClose();
            break;
        }
        func_00680D30(work);
        SUBGAMEN_BGClose();
        INFOW_Close();
        func_00682C18(work);
        SBMV_mapitem.unk7 = work->unk26;
        work->unk2++;
        break;
    case 1:
        busy = 0;
        for (i = 0; D_006A6680[i] != NULL; i++) {
            if (D_006A6680[i]() == 0) {
                busy = 1;
            }
        }
        if (!busy) {
            SYS_DelTask(D_006A6610);
            D_006A6610 = NULL;
        }
        break;
    }
    return 1;
}

/* from ovl/sub/work/n013/func_0067F2B0.c */
/* Sub-screen state 2 (command panel): re-activates the command panel, shows the help text of the highlighted command and starts the chosen command or leaves on cancel. */
s32 func_0067F2B0(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        if (work->unk6 == 0) {
            func_00680D00(work);
        } else if (work->unk6 == 2) {
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            SUBGAMEN_CmdPanelSuspendOFF();
        }
        work->unk6 = 1;
        work->unk2++;
        break;
    case 1:
        SUBGAMEN_CmdPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[work->unk2C], NULL);
        if (work->unk25 != 0) {
            work->unk14 = work->unk2C;
        }
        if (work->unk28 == 1) {
            func_0067F3B8(work, work->unk2C);
        } else if (work->unk28 == 2) {
            work->unk0 = 1;
            work->unk58 = 0;
            work->unk2 = 0;
        }
        break;
    }
    return 1;
}

/* from ovl/sub/work/n013/func_0067F3B8.c */
/* Starts the command chosen on the command panel: opens its window (or activates the character panel) and switches the sub-screen to the command's state. */
void func_0067F3B8(SubMainWork *work, s32 cmd)
{
    s16 state;

    switch (cmd) {
    case 0:
        SUBGAMEN_SelectItemWinOpen();
        state = 3;
        func_00680D30(work);
        break;
    case 1:
        work->unkA = work->unk16;
        state = 4;
        goto chara_panel;
    case 2:
        work->unkA = work->unk18;
        state = 5;
        goto chara_panel;
    case 3:
        work->unkA = work->unk1A;
        state = 6;
        goto chara_panel;
    case 4:
        work->unkA = work->unk1C;
        SUBGAMEN_CharaPanelSetChangeMode();
        state = 7;
    chara_panel:
        /* shared tail (written as a goto: separate calls per case compile to different tail merging) */
        func_00680D78(work);
        break;
    case 5:
        ConfigWindowOpen(3);
        state = 8;
        func_00680D30(work);
        break;
    case 6:
        ZUKAN_Init();
        ZUKAN_Main();
        state = 9;
        func_00680D30(work);
        break;
    }
    work->unk8 = cmd;
    work->unk0 = state;
    work->unk2 = 0;
}

/* from ovl/sub/work/n013/func_0067F4B0.c */
/* Sub-screen state 3 (item command): runs the item list and its target (character / town) and sort windows; returns 0 when the item list is cancelled. */
s32 func_0067F4B0(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        SUBGAMEN_SelectItemWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(func_0067F6C8(work->unk2C), NULL);
        if (work->unk28 == 1) {
            work->unk24 = work->unk30[0] ^ 1;
            func_0067F750(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectItemWinClose();
            work->unk0 = 2;
            work->unk2 = 0;
            return 0;
        } else if (work->unk28 == 3) {
            SUBGAMEN_SelectItemWinSuspendON();
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOff();
            SUBGAMEN_ItemSortWinOpen();
            work->unk2 = 3;
        }
        break;
    case 1:
        SUBGAMEN_SelectItemWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(func_0067F6C8(work->unk2C), NULL);
        SUBGAMEN_SelectCharaWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067F838(work, &work->unk2C);
            SUBGAMEN_SelectCharaWinSuspendOFF();
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectCharaWinClose();
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOn();
            work->unk2 = 0;
        }
        break;
    case 2:
        SUBGAMEN_SelectTownWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067F858(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectTownWinClose();
            SUBGAMEN_SelectItemWinSuspendOFF();
            work->unk2 = 0;
        }
        break;
    case 3:
        SUBGAMEN_ItemSortWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(0x58, &work->unk2C);
        if (work->unk28 == 1) {
            SUBGAMEN_SelectItemWinRefreshForSort();
            SUBGAMEN_ItemSortWinSuspendOFF();
        } else if (work->unk28 == 2) {
            SUBGAMEN_ItemSortWinClose();
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOn();
            work->unk2 = 0;
        }
        break;
    }
    return 1;
}

/* from ovl/sub/work/n013/func_0067F6C8.c */
/* Returns the help-message number of an item (by item kind: consumable, key item or MS part), or -1 for no item. */
s32 func_0067F6C8(s32 itemNo)
{
    if (itemNo == 0xFFFF) {
        return -1;
    }
    if (GLB_DATA->unk22FC[itemNo].unk1F == 0) {
        return GLB_DATA->unk22FC[itemNo].unk20 + 0x71;
    }
    if (GLB_DATA->unk22FC[itemNo].unk1F == 1) {
        return GLB_DATA->unk22FC[itemNo].unk20 + 0xCD;
    }
    if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20].unk0 < 6) {
        return GLB_DATA->unk22FC[itemNo].unk20 + 0x19C;
    }
    return GLB_DATA->unk22FC[itemNo].unk20 + 0x149;
}

/* from ovl/sub/work/n013/func_0067F750.c */
/* An item was chosen in the item list: map items are used at once (request to the map and leave), other items open the character or town target window. */
void func_0067F750(SubMainWork *work, s32 itemNo)
{
    s32 kind;
    s32 msgNo;
    s32 target;

    target = func_00680E48(itemNo, &kind, &msgNo);
    if (target == 2) {
        func_00680F20(itemNo, NULL);
        SBMV_mapitem.unk0 = 1;
        SBMV_mapitem.unk2 = itemNo;
        SBMV_mapitem.unk4 = 0xFFFF;
        SBMV_mapitem.unk6 = kind;
        SBMV_mapitem.unk8 = msgNo;
        SBMV_mapitem.unkA = -1;
        work->unk58 = 1;
        work->unk0 = 1;
        work->unk2 = 0;
    } else {
        if (target == 0) {
            SUBGAMEN_SelectCharaWinOpen(0, work->unkA, itemNo);
            SUBGAMEN_SelectItemWinSuspendOFF();
            SUBGAMEN_SelectItemWinDispOff();
            work->unk2 = 1;
        } else {
            SUBGAMEN_SelectTownWinOpen();
            work->unk2 = 2;
        }
        SUBGAMEN_SelectItemWinSuspendON();
        work->unkC = itemNo;
    }
}

/* from ovl/sub/work/n013/func_0067F838.c */
/* Uses the pending item on the character chosen in the target window. */
void func_0067F838(SubMainWork *work, s32 *chara)
{
    func_00680F20(work->unkC, chara);
}

/* from ovl/sub/work/n013/func_0067F858.c */
/* A town was chosen for the pending item: for a town-target item, uses it, files the request for the map and leaves the sub-screen. */
void func_0067F858(SubMainWork *work, s32 town)
{
    s32 kind;
    s32 msgNo;
    s32 target;

    target = func_00680E48(work->unkC, &kind, &msgNo);
    if (target == 1) {
        func_00680F20(work->unkC, NULL);
        SBMV_mapitem.unk0 = 1;
        SBMV_mapitem.unk2 = work->unkC;
        SBMV_mapitem.unk4 = town;
        SBMV_mapitem.unk6 = kind;
        SBMV_mapitem.unk8 = msgNo;
        SBMV_mapitem.unkA = -1;
        work->unk58 = 2;
        work->unk0 = 1;
        work->unk2 = 0;
    }
}

/* from ovl/sub/work/n013/func_0067F8F8.c */
/* Sub-screen state 4 (technique command): picks a character on the character panel, then runs the technique list and its target (character / town) windows. */
s32 func_0067F8F8(SubMainWork *work)
{
    switch (work->unk2) {
    case 0:
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[(s16)work->unk8], NULL);
        if (work->unk25 != 0) {
            work->unk16 = work->unk2C;
        }
        if (work->unk28 == 1) {
            work->unkA = work->unk2C;
            func_00680D30(work);
            SUBGAMEN_SelectTechWinOpen(work->unkA);
            work->unk2 = 1;
        } else if (work->unk28 == 2) {
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = 2;
            work->unk2 = 0;
        }
        break;
    case 1:
        SUBGAMEN_SelectTechWinGetInfo(&work->unk28);
        INFOW_ChangeMessage((work->unk2C == 0xFFFF) ? -1 : work->unk2C + 0x2E5, NULL);
        if (work->unk28 == 1) {
            work->unk24 = (work->unk30[0] + 2) ^ 1;
            func_0067FB60(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectTechWinClose();
            func_00680D00(work);
            func_00680D78(work);
            work->unk2 = 0;
        } else if (work->unk28 == 5 || work->unk28 == 6) {
            if (work->unk28 == 5) {
                work->unkA += work->unk4 - 1;
            } else {
                work->unkA++;
            }
            work->unkA %= work->unk4;
            SUBGAMEN_SelectTechWinChangeChara(work->unkA);
            SUBGAMEN_SelectTechWinSuspendOFF();
        }
        break;
    case 2:
        SUBGAMEN_SelectCharaWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067FC40(work, (s32)&work->unk2C);
            SUBGAMEN_SelectCharaWinSuspendOFF();
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectCharaWinClose();
            SUBGAMEN_SelectTechWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    case 3:
        SUBGAMEN_SelectTownWinGetInfo(&work->unk28);
        if (work->unk28 == 1) {
            func_0067FC68(work, work->unk2C);
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectTownWinClose();
            SUBGAMEN_SelectTechWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    }
    return 1;
}

/* from ovl/sub/work/n014/func_0067FB60.c */
/* Starts using the selected technique/item: map-use kinds are handed to the map through SBMV_mapitem, the others open the character or town target window. */
void func_0067FB60(SubMainWork *work, s32 itemNo)
{
    s32 target;
    s32 param;
    s32 kind;

    kind = func_00680FD8(itemNo, &target, &param);
    if (kind == 2) {
        func_006810B0(work->unkA, itemNo, NULL);
        SBMV_mapitem.unk0 = 2;
        SBMV_mapitem.unk2 = itemNo;
        SBMV_mapitem.unk4 = 0xFFFF;
        SBMV_mapitem.unk6 = target;
        SBMV_mapitem.unk8 = param;
        SBMV_mapitem.unkA = work->unkA;
        work->unk58 = 3;
        work->unk0 = 1;
        work->unk2 = 0;
        return;
    }
    if (kind == 0) {
        SUBGAMEN_SelectCharaWinOpen(work->unk24, work->unkA, itemNo);
        work->unk2 = 2;
    } else {
        SUBGAMEN_SelectTownWinOpen();
        work->unk2 = 3;
    }
    SUBGAMEN_SelectTechWinSuspendON();
    work->unkE = itemNo;
}

/* from ovl/sub/work/n014/func_0067FC40.c */
/* Applies the pending technique/item (work->unkE) of the current character to the given target. */
void func_0067FC40(SubMainWork *work, s32 *target)
{
    func_006810B0(work->unkA, work->unkE, target);
}

/* from ovl/sub/work/n014/func_0067FC68.c */
/* Confirms a town-target technique/item: consumes it and hands the request (with the chosen town) to the map through SBMV_mapitem. */
void func_0067FC68(SubMainWork *work, s32 townNo)
{
    s32 target;
    s32 param;

    func_00680FD8(work->unkE, &target, &param);
    func_006810B0(work->unkA, work->unkE, NULL);
    SBMV_mapitem.unk0 = 2;
    SBMV_mapitem.unk2 = work->unkE;
    SBMV_mapitem.unk4 = townNo;
    SBMV_mapitem.unk6 = target;
    SBMV_mapitem.unk8 = param;
    SBMV_mapitem.unkA = work->unkA;
    work->unk58 = 4;
    work->unk0 = 1;
    work->unk2 = 0;
}

/* from ovl/sub/work/n014/func_0067FD00.c */
/* Equipment menu state machine of the sub screen: character select, slot select, part select, arm select, warning and removal confirmations, auto-equip. */
s32 func_0067FD00(SubMainWork *work)
{
    u16 parts[8];
    s32 slots[4];
    s32 result;
    s32 panelResult;
    s32 code;
    s32 msgNo;
    s32 i;
    u16 partType;
    GlbRec1DA8 *ms;

    switch (work->unk2) {
    case 0:
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[(s16)work->unk8], NULL);
        if (work->unk25 != 0) {
            work->unk18 = work->unk2C;
        }
        panelResult = work->unk28;
        if (panelResult == 1) {
            work->unkA = work->unk2C;
            func_00680D30(work);
            SUBGAMEN_SobiSetUpWinOpen(work->unkA);
            SUBGAMEN_MSInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0, 0x101, 0x38, 0);
            SUBGAMEN_SobiInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0);
            SUBGAMEN_TokushuInfoWinOpen(work->unkA);
            func_00680678(work, -1);
            work->unk2 = 1;
        } else if (panelResult == 2) {
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = 2;
            work->unk2 = 0;
        }
        break;
    case 1:
        func_00680678(work, -1);
        SUBGAMEN_SobiSetUpWinGetInfo(&work->unk28);
        SUBGAMEN_SobiInfoWinSetCursor(0xFF);
        SUBGAMEN_TokushuInfoWinChangeItem(-1);
        result = work->unk28;
        if (result == -1) {
            if (work->unk2C == -4) {
                msgNo = 5;
            } else if (work->unk2C == -3) {
                msgNo = 3;
            } else if (work->unk2C == -2) {
                msgNo = 6;
            } else if (work->unk2C == -1) {
                msgNo = -1;
            } else {
                if (work->unk30[0] == 0xFFFF) {
                    msgNo = 4;
                } else {
                    msgNo = func_0067F6C8(work->unk30[0]);
                }
                SUBGAMEN_SobiInfoWinSetCursor(work->unk2C);
                SUBGAMEN_TokushuInfoWinChangeItem(work->unk2C);
            }
            INFOW_ChangeMessage(msgNo, NULL);
        } else if (result == 3) {
            SUBGAMEN_SelectBusoWinOpen();
            work->unk2 = 2;
        } else if (result == 2) {
            SUBGAMEN_SobiSetUpWinClose();
            SUBGAMEN_MSInfoWinClose();
            SUBGAMEN_SobiInfoWinClose();
            SUBGAMEN_TokushuInfoWinClose();
            func_00680D00(work);
            func_00680D78(work);
            work->unk2 = 0;
        } else if (result == 10) {
            func_00680DB0(1);
            AUTOSOBI_WinOpen();
            work->unk2 = 10;
        } else if (result == 1) {
            func_00681160(work->unkA, work->unk30[0], work->unk30[1], work->unk30[2], work->unk2C);
            SUBGAMEN_SobiSetUpWinSuspendOFF();
        } else if (result == 4) {
            func_00681160(work->unkA, -1, -1, -1, work->unk2C);
            SUBGAMEN_SobiSetUpWinSuspendOFF();
            func_00680678(work, -1);
            work->unk26 = 1;
        } else if (result == 5 || result == 6) {
            if (result == 5) {
                work->unkA--;
                work->unkA = work->unk4 + work->unkA;
            } else {
                work->unkA++;
            }
            work->unkA %= work->unk4;
            SUBGAMEN_SobiSetUpWinChangeChara(work->unkA);
            SUBGAMEN_MSInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0);
            SUBGAMEN_SobiInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0);
            SUBGAMEN_TokushuInfoWinChangeChara(work->unkA);
            func_00680678(work, -1);
        }
        break;
    case 2:
        SUBGAMEN_SelectBusoWinGetInfo(&work->unk28);
        func_00680678(work, work->unk2C);
        INFOW_ChangeMessage(func_0067F6C8(work->unk2C), NULL);
        if (work->unk28 == 1) {
            work->unkC = work->unk2C;
            code = SBMF_GlbQueryEquipment(work->unkA, work->unkC, parts, slots);
            if (code == -1) {
                SUBGAMEN_SelectBusoWinClose();
                SUBGAMEN_SobiSetUpWinSuspendOFF();
                work->unk12 = -1;
                work->unk2 = 3;
            } else {
                func_00680DB0(1);
                SUBGAMEN_SelectBusoWinSuspendON();
                if (code < 7) {
                    SUBGAMEN_DelSobiSelectWinOpen(code, work->unkA, slots[0], slots[1]);
                    SUBGAMEN_SelectBusoWinSuspendOFF();
                    SUBGAMEN_SelectBusoWinDispOFF();
                    work->unk2 = 8;
                } else {
                    SUBGAMEN_WarningWinOpen(code, parts);
                    SUBGAMEN_SelectBusoWinSuspendOFF();
                    SUBGAMEN_SelectBusoWinDispOFF();
                    work->unk2 = 5;
                }
            }
        } else if (work->unk28 == 2) {
            SUBGAMEN_SelectBusoWinClose();
            SUBGAMEN_SobiSetUpWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    case 3:
        func_00680678(work, work->unkC);
        SUBGAMEN_SobiSetUpWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(4, NULL);
        result = work->unk28;
        if (result == 1) {
            if (func_00682858(work->unk30[0]) == 1 && work->unk12 < 0) {
                i = 0;
                while (1) {
                    work->unk48[i] = work->unk30[i];
                    i++;
                    if (i >= 3) {
                        break;
                    }
                }
                func_00680DB0(1);
                goto open_arm_win;
            }
            code = SBMF_GlbAddEquipment(work->unkA, work->unk30[0], work->unk30[1], work->unk30[2], work->unk12, parts, NULL, NULL, 1);
            if (code != -1) {
                func_00680DB0(1);
                SUBGAMEN_WarningWinOpen(code, parts);
                work->unk2 = 7;
            } else {
                SUBGAMEN_SobiSetUpWinSuspendOFF();
                work->unk26 = 1;
                work->unk2 = 1;
            }
        } else if (result == 2) {
            SUBGAMEN_SelectBusoWinOpen();
            work->unk2 = 2;
        } else if (result == 4) {
            SUBGAMEN_SobiSetUpWinSuspendOFF();
            work->unk2 = 1;
        }
        break;
    case 4:
        SUBGAMEN_SelectArmWinGetInfo(&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            SUBGAMEN_SelectArmWinClose();
            if (work->unk28 == 1) {
                work->unk54 = work->unk2C;
                code = SBMF_GlbAddEquipment(work->unkA, work->unk48[0], work->unk48[1], work->unk48[2], work->unk54, parts, NULL, slots, 1);
                if (code != -1) {
                    if (code < 7) {
                        SUBGAMEN_DelSobiSelectWinOpen(code, work->unkA, slots[0], slots[1]);
                        work->unk2 = 9;
                    } else {
                        SUBGAMEN_WarningWinOpen(code, parts);
                        work->unk2 = 6;
                    }
                } else {
                    func_00680DB0(0);
                    work->unk26 = 1;
                    work->unk2 = 1;
                }
            } else {
                SUBGAMEN_SobiSetUpWinSetPieceCancel();
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                SUBGAMEN_SelectBusoWinOpen();
                work->unk2 = 2;
            }
        }
        break;
    case 5:
    case 6:
    case 7:
        SUBGAMEN_WarningWinGetInfo(&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            SUBGAMEN_WarningWinClose();
            if (work->unk2 == 5 || work->unk2 == 7) {
            back_to_buso_win:
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                if (work->unk2 == 7) {
                    SUBGAMEN_SobiSetUpWinSetPieceCancel();
                    SUBGAMEN_SelectBusoWinOpen();
                } else {
                    SUBGAMEN_SelectBusoWinSuspendOFF();
                    SUBGAMEN_SelectBusoWinDispOn();
                }
                work->unk2 = 2;
            } else {
            open_arm_win:
                SUBGAMEN_SelectArmWinOpen();
                work->unk2 = 4;
            }
        }
        break;
    case 8:
    case 9:
        SUBGAMEN_DelSobiSelectWinGetInfo(&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            SUBGAMEN_DelSobiSelectWinClose();
            if (work->unk28 == 1) {
                if (work->unk2 == 8) {
                    work->unk12 = -1;
                    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0];
                    partType = ms->unk22[work->unk2C].type;
                    if (partType == 3) {
                        work->unk12 = 0;
                    } else if (partType == 4) {
                        work->unk12 = 1;
                    }
                    SUBGAMEN_SobiSetUpWinDelSobiPiece(work->unk2C);
                    func_00681160(work->unkA, -1, -1, -1, work->unk2C);
                    SUBGAMEN_SelectBusoWinClose();
                    work->unk2 = 3;
                } else {
                    SUBGAMEN_SobiSetUpWinDelSobiPiece(work->unk2C);
                    func_00681160(work->unkA, -1, -1, -1, work->unk2C);
                    SUBGAMEN_SobiSetUpWinUpdateGetSobiIdx();
                    SBMF_GlbAddEquipment(work->unkA, work->unk48[0], work->unk48[1], work->unk48[2], work->unk54, NULL, NULL, NULL, 1);
                    work->unk2 = 1;
                }
                func_00680678(work, work->unkC);
                SUBGAMEN_SobiSetUpWinSuspendOFF();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                work->unk26 = 1;
            } else {
                if (work->unk2 == 8) {
                    goto back_to_buso_win;
                }
                goto open_arm_win;
            }
        }
        break;
    case 10:
        AUTOSOBI_WinGetInfo((KakuninWinInfo *)&work->unk28);
        if (work->unk28 == 1 || work->unk28 == 2) {
            AUTOSOBI_WinClose();
            func_00680DB0(0);
            if (work->unk28 == 1) {
                func_00682890(work->unkA, work->unk2C);
                func_00680678(work, -1);
                work->unk26 = 1;
            }
            work->unk2 = 1;
        }
        break;
    }
    return 1;
}

/* from ovl/sub/work/recovered/func_00680678.c */
/* Shows in the MS info window how the selected character's MS values would change if the part itemNo were equipped (trial equip; with two candidate slots the weaker part is the one replaced). */
void func_00680678(SubMainWork *work, s32 itemNo)
{
    SbmEquipResult result;
    SbmMSParam param;
    s32 slots[4];
    s32 part[2];
    GlbRec1DA8 *ms;
    GlbRecBFA8 *info;
    GlbRecBFA8 *other;
    s32 changed;
    s32 flag;
    s32 ret;
    s32 kind;
    s16 atk0;
    s16 atk1;

    changed = 0;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->unkA]].unk0];
    SBMF_GlbGetMSParam(work->unkA, 1, &param, 0);
    if (itemNo >= 0) {
        flag = -1;
        result.slot = 0xFF;
        ret = SBMF_GlbQueryEquipment(work->unkA, itemNo, 0, slots);
        if (ret != -1) {
            if (slots[0] < 0) {
                goto end;
            }
            result.slot = slots[0];
            flag = 0;
            if (slots[1] >= 0) {
                part[0] = ms->unk22[slots[0]].part;
                part[1] = ms->unk22[slots[1]].part;
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[0]].unk20];
                switch (info->unkE) {
                case 1: {
                    GlbRecBFA8 *info1 = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];

                    if ((s16)info->unk2 > (s16)info1->unk2) {
                        result.slot = slots[1];
                    }
                    break;
                }
                case 3:
                    if (info->unk2 == 0 && (other = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20])->unk2 == 0) {
                        if ((s16)info->unk8 + (s16)info->unkA > (s16)other->unk8 + (s16)other->unkA) {
                            result.slot = slots[1];
                        }
                    } else {
                        GlbRecBFA8 *info0 = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[0]].unk20];
                        GlbRecBFA8 *info1;

                        atk0 = info0->unk2;
                        if (atk0 != 0 && (info1 = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20], atk1 = info1->unk2) != 0) {
                            if (atk0 > atk1) {
                                result.slot = slots[1];
                            }
                        } else {
                            GlbRecBFA8 *newInfo = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];

                            if (newInfo->unk2 == 0) {
                                GlbRecBFA8 *info1b = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];

                                if (info1b->unk2 == 0) {
                                    result.slot = slots[1];
                                }
                            } else {
                                GlbRecBFA8 *info1c = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[part[1]].unk20];

                                if (info1c->unk2 != 0) {
                                    result.slot = slots[1];
                                }
                            }
                        }
                    }
                    break;
                }
                flag = ms->unk22[result.slot].type == 4;
            }
            changed = 1;
        } else {
            kind = func_00682858(itemNo);
            if (kind == 1) {
                if (SBMF_GlbAddEquipment(work->unkA, itemNo, 0, 0, 0, 0, &result, slots, 0) == ret) {
                    flag = 0;
                } else if (SBMF_GlbAddEquipment(work->unkA, itemNo, 0, 0, 1, 0, &result, slots, 0) == ret) {
                    flag = 1;
                } else {
                    if (slots[0] < 0) {
                        goto end;
                    }
                    result.slot = slots[0];
#ifdef __mips__
                    /* SN keeps the equipment kind live across both trial calls. */
                    __asm__("" : "+r"(kind));
#endif
                    flag = kind;
                    changed = 1;
                    if (ms->unk22[result.slot].type != 4) {
                        flag = 0;
                    }
                }
            }
        }
        ret = SBMF_GlbAddEquipment(work->unkA, itemNo, 0, 0, flag, 0, &result, 0, 0);
        if (ret == -1 || changed) {
            param.val[0] = result.val[0];
            param.val[1] = result.val[1];
            param.val[2] = result.val[2];
            param.val[3] = result.val[3];
        }
    }
end:
    SUBGAMEN_MSInfoWinSetDispVal(param.unk18, param.unk0, param.unk14, (s16)param.val[0], (s16)param.val[2], (s16)param.val[1], (s16)param.val[3]);
}

/* from ovl/sub/work/n015/func_00680A80.c */
/* Sub-screen state 6 (status): picks a character on the character panel, then shows the status window until it is closed. */
s32 func_00680A80(SubMainWork *work)
{
    s32 result;
    s32 cursor;

    switch (work->unk2) {
    case 0:
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(D_006A6600[(s16)work->unk8], 0);
        if (work->unk25 != 0) {
            work->unk1A = work->unk2C;
        }
        result = work->unk28;
        if (result == 1) {
            work->unkA = work->unk2C;
            work->unk20 = 4;
            work->unk22 = 0;
            func_00680D30(work);
            SUBGAMEN_StatusWinOpen((u8)work->unkA);
            work->unk2 = result;
        } else if (result == 2) {
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = result;
            work->unk2 = 0;
        }
        break;
    case 1:
        SUBGAMEN_StatusWinGetInfo(&work->unk28);
        INFOW_ChangeMessage(work->unk2C + 8, 0);
        cursor = work->unk2C;
        work->unkA = work->unk30[0];
        if (cursor == 1) {
            work->unk26 = cursor;
        }
        if (work->unk28 == 2) {
            SUBGAMEN_StatusWinClose();
            func_00680D00(work);
            func_00680D78(work);
            work->unk2 = 0;
        }
        break;
    }
    return 1;
}

/* from ovl/sub/work/n015/func_00680BB8.c */
/* Sub-screen state 7 (formation change): follows the character panel in change mode and returns to the command state on cancel. */
s32 func_00680BB8(SubMainWork *work)
{
    s32 result;

    if (work->unk2 == 0) {
        SUBGAMEN_CharaPanelGetInfo(&work->unk28);
        INFOW_ChangeMessage(work->unk30[0] + 0xD, 0);
        if (work->unk25 != 0) {
            work->unk1C = work->unk2C;
        }
        result = work->unk28;
        if (result == 2) {
            SUBGAMEN_CharaPanelResetChangeMode();
            SUBGAMEN_CharaPanelSuspendOFF();
            SUBGAMEN_CharaPanelSelectChara(0xFF);
            work->unk0 = result;
            work->unk2 = 0;
        }
    }
    return 1;
}

/* from ovl/sub/work/n015/func_00680C50.c */
/* Sub-screen state 8 (config): shows the help text of the option under the cursor and returns to the command state when the config window has closed. */
s32 func_00680C50(SubMainWork *work)
{
    if (work->unk2 == 0) {
        if (ConfigWindowGetStat() == 0) {
            func_00682C18(work);
            work->unk2 = 0;
            work->unk0 = 2;
            return 0;
        }
        INFOW_ChangeMessage(ConfigWindowGetCursorPos() + 0x10, 0);
    }
    return 1;
}

/* from ovl/sub/work/n015/func_00680CC0.c */
/* Sub-screen state 9 (encyclopedia): runs the encyclopedia and returns to the command state when it ends. */
s32 func_00680CC0(SubMainWork *work)
{
    if (ZUKAN_Main() != 0) {
        work->unk0 = 2;
        work->unk2 = 0;
        work->unk26 = 1;
    }
    return 1;
}

/* from ovl/sub/work/n015/func_00680D00.c */
/* Opens the three panels of the sub-screen top menu (command, character, play time). */
void func_00680D00(SubMainWork *work)
{
    SUBGAMEN_CmdPanelOpen((s16)work->unk8);
    SUBGAMEN_CharaPanelOpen();
    SUBGAMEN_TimePanelOpen();
}

/* from ovl/sub/work/n015/func_00680D30.c */
/* Closes the three top-menu panels if they are shown. */
void func_00680D30(SubMainWork *work)
{
    if (work->unk6 != 0) {
        SUBGAMEN_CmdPanelClose();
        SUBGAMEN_CharaPanelClose();
        SUBGAMEN_TimePanelClose();
        work->unk6 = 0;
    }
}

/* from ovl/sub/work/n015/func_00680D78.c */
/* Moves the input from the command panel to the character panel (cursor on the remembered character). */
void func_00680D78(SubMainWork *work)
{
    SUBGAMEN_CharaPanelSelectChara((u8)work->unkA);
    SUBGAMEN_CmdPanelSuspendON();
    work->unk6 = 2;
}

/* from ovl/sub/work/n016/func_00680DB0.c */
/* Suspends or resumes the four windows of the MS equipment screen (setup, MS info, equipment info, special info). */
void func_00680DB0(s32 suspend)
{
    if (suspend != 0) {
        SUBGAMEN_SobiSetUpWinSuspendON();
        SUBGAMEN_MSInfoWinSuspendON();
        SUBGAMEN_SobiInfoWinSuspendON();
        SUBGAMEN_TokushuInfoWinSuspendON();
    } else {
        SUBGAMEN_SobiSetUpWinSuspendOFF();
        SUBGAMEN_MSInfoWinSuspendOFF();
        SUBGAMEN_SobiInfoWinSuspendOFF();
        SUBGAMEN_TokushuInfoWinSuspendOFF();
    }
}

/* from ovl/sub/work/n016/func_00680E10.c */
/* Counts the occupied party slots (entries other than 0xFF). */
s32 func_00680E10(void)
{
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            count++;
        }
    }
    return count;
}

/* from ovl/sub/work/n016/func_00680E48.c */
/* Looks an item up in the 3-entry map-item table: stores the request kind in *kind and the message number in *msgNo, returns the target mode (0 = not a map item). */
s32 func_00680E48(s32 itemNo, s32 *kind, s32 *msgNo)
{
    SbmMapItemEntry *entry;
    u32 i;

    *msgNo = -1;
    entry = D_006A6628;
    for (i = 0; i < 3; i++, entry++) {
        if (entry->unk2 == itemNo) {
            break;
        }
    }
    if (i != 3 && (s16)entry->unk0 == 6) {
        if (entry->unk4 == 1) {
            *kind = 2;
            *msgNo = 0xED;
            return 2;
        } else if (entry->unk4 == 2) {
            *kind = 1;
            *msgNo = 0xED;
            return 1;
        } else if (entry->unk4 == 3) {
            *kind = 3;
            *msgNo = 0xEE;
            return 2;
        } else if (entry->unk4 == 4) {
            *kind = 4;
            *msgNo = 0xEF;
            return 2;
        } else if (entry->unk4 == 5) {
            *kind = 5;
            return 2;
        }
    }
    *kind = 0;
    return 0;
}

/* from ovl/sub/work/n016/func_00680F20.c */
/* Uses an item from the menu on the chosen target (all-target items go to the whole party), takes one from the stock, refreshes the item window and returns how many are left. */
s32 func_00680F20(s32 itemNo, s32 *target)
{
    s32 unitNo;

    if (target != NULL) {
        unitNo = *target;
        switch (GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk2) {
        case 1:
        case 4:
        case 5:
        case 6:
            unitNo = 0xFF;
            break;
        }
        Naibu_ItemUse(itemNo, unitNo);
    }
    func_55C5C8(itemNo, -1);
    SUBGAMEN_SelectItemWinRefreshForUse();
    return (s8)GLB_DATA->unk7B2[itemNo];
}

/* from ovl/sub/work/n016/func_00680FD8.c */
/* Looks a technique up in the 4-entry map-technique table: stores the request kind in *kind and the message number in *msgNo, returns the target mode (0 = not a map technique). */
s32 func_00680FD8(s32 techNo, s32 *kind, s32 *msgNo)
{
    SbmMapItemEntry *entry;
    u32 i;

    *msgNo = -1;
    entry = D_006A6640;
    for (i = 0; i < 4; i++, entry++) {
        if (entry->unk2 == techNo) {
            break;
        }
    }
    if (i != 4 && (s16)entry->unk0 == 6) {
        if (entry->unk4 == 1) {
            *kind = 2;
            *msgNo = 0xED;
            return 2;
        } else if (entry->unk4 == 2) {
            *kind = 1;
            *msgNo = 0xED;
            return 1;
        } else if (entry->unk4 == 3) {
            *kind = 3;
            *msgNo = 0xEE;
            return 2;
        } else if (entry->unk4 == 4) {
            *kind = 4;
            *msgNo = 0xEF;
            return 2;
        } else if (entry->unk4 == 5) {
            *kind = 5;
            return 2;
        }
    }
    *kind = 0;
    return 0;
}

/* from ovl/sub/work/n016/func_006810B0.c */
/* Uses a technique from the menu on the chosen target (all-target techniques go to the whole party), pays its TP cost and returns the user's remaining TP. */
s32 func_006810B0(s32 userNo, s32 techNo, s32 *target)
{
    s32 targetNo;

    if (target != NULL) {
        targetNo = *target;
        switch (GLB_DATA->unk116D8[techNo].unk1B) {
        case 1:
        case 4:
        case 5:
        case 6:
            targetNo = 0xFF;
            break;
        }
        Naibu_TechUse(userNo, targetNo, techNo);
    }
    Naibu_TpZogen(userNo, -GLB_DATA->unk116D8[techNo].unk18);
    return Naibu_GetNowTp(userNo);
}

/* from ovl/sub/work/n016/func_00681160.c */
/* Removes the weapon from a slot of the member's MS (part < 0), or re-equips the slot with the given stored type/part and plays the equip sound. */
void func_00681160(s32 memberNo, s32 part, s32 oldType, s32 oldPart, s32 slot)
{
    SubWinSobiHenko henko;
    GlbRec1DA8 *ms;

    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0];
    if (part < 0) {
        SubWinNaibu_DelMsSobi(memberNo, slot);
    } else {
        henko.memberNo = memberNo;
        henko.oldType = oldType;
        henko.oldPart = oldPart;
        henko.part = 0xFFFF;
        henko.slot = slot;
        henko.type = ms->unk22[slot].type;
        SubWinNaibu_SetMsSobi(&henko);
        SNDDRV_StartSound(0x100);
    }
}

/* from ovl/sub/work/n017/SBMF_GlbAddEquipment.c */
/* Equips the weapon itemNo on the member's MS: works out its slot type (hand 0/1 for hand weapons), returns a conflict code with the clashing parts/slots (outParts, slots) or -1, picks a free or replaceable slot, and either only computes the parameter change (result given) or really equips it. */
s32 SBMF_GlbAddEquipment(s32 charaNo, s32 itemNo, s32 oldType, s32 oldPart, s32 hand, u16 *outParts, SbmEquipResult *result, s32 *slots, s32 playSound)
{
    SubWinSobiHenko localHenko;
    s16 handCnt[2];
    SubWinSobiHenko *henko;
    GlbRec1DA8 *ms;
    s32 type;
    s32 ret;
    s32 r;
    s32 i;
    s32 slot;
    s32 spare;

    type = -1;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
    if (result != NULL) {
        henko = (SubWinSobiHenko *)result;
    } else {
        henko = &localHenko;
    }
    /* count the hand weapons already held in each hand */
    handCnt[1] = 0;
    handCnt[0] = 0;
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part != 0xFFFF) {
            if (ms->unk22[i].type == 3 && GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                handCnt[0]++;
            }
            if (ms->unk22[i].type == 4 && GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                handCnt[1]++;
            }
        }
    }
    if (outParts != NULL) {
        for (i = 2; i >= 0; i--) {
            outParts[i] = 0xFFFF;
        }
    }
    if (slots != NULL) {
        slots[1] = -1;
        slots[0] = -1;
    }
    ret = -1;
    switch (GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkE) {
    case 0:
        type = 0;
        break;
    case 1:
        type = 1;
        break;
    case 2:
        type = 2;
        break;
    case 3:
        if (hand == 0) {
            type = 3;
            if (handCnt[0] != 0) {
                ret = 5;
            }
        } else if (hand == 1) {
            type = 4;
            if (handCnt[1] != 0) {
                ret = 5;
            }
        }
        break;
    case 4:
        type = 4;
        hand = 1;
        break;
    case 5:
        return -1;
    }
    /* hand weapons: check the new part against every equipped part */
    if (type == 3 || type == 4) {
        r = func_00682248(ms, GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unk10, itemNo, outParts, hand);
        if (r != -1) {
            ret = r;
        }
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part != 0xFFFF) {
                r = func_00682040(GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unk10, GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkE, ms->unk22[i].part, ms->unk22[i].type, hand);
                if (r != -1) {
                    ret = r;
                    break;
                }
            }
        }
    }
    if (ret != -1) {
        if (outParts != NULL) {
            outParts[0] = itemNo;
        }
        /* report up to two occupied slots of the same kind */
        if (slots != NULL) {
            if (type >= 0) {
                s32 found = 0;
                s32 n = 0;

                for (i = 0; i < 6; i++) {
                    if (ms->unk22[i].type != 0xFFFF) {
                        if (ms->unk22[i].type == type) {
                            found = 1;
                        } else if (type == 3 && ms->unk22[i].type == 4) {
                            found = 1;
                        }
                        if (found) {
                            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                                slots[n] = i;
                                n++;
                            }
                            found = 0;
                        }
                        if (n >= 2) {
                            break;
                        }
                    }
                }
            }
        }
        if (result == NULL) {
            return ret;
        }
    }
    henko->memberNo = charaNo;
    henko->oldType = oldType;
    henko->part = itemNo;
    henko->oldPart = oldPart;
    henko->type = type;
    if (result != NULL) {
        /* trial equip: choose the slot to replace, then compute the change */
        spare = -1;
        slot = -1;
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == 0xFFFF) {
                if (slot <= -1) {
                    slot = i;
                }
                continue;
            }
            if (ms->unk22[i].type == 3 && type == 3) {
                s32 found = 0;
                s32 j;

                if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                    for (j = 0; j < 6; j++) {
                        if (ms->unk22[j].type == 4) {
                            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[j].part].unk20].unkE == 5) {
                                slot = j;
                                found = 1;
                            } else {
                                slot = i;
                                found = 1;
                            }
                            break;
                        }
                    }
                    if (found) {
                        break;
                    }
                    continue;
                }
                slot = i;
                break;
            }
            if (ms->unk22[i].type == 4 && type == 4) {
                if (itemNo < 0x19C || itemNo >= 0x1B3) {
                    if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE != 5) {
                        s32 found = 0;
                        s32 j;

                        for (j = 0; j < 6; j++) {
                            if (ms->unk22[j].type == 3) {
                                slot = j;
                                found = 1;
                                break;
                            }
                        }
                        if (found) {
                            break;
                        }
                    }
                    continue;
                }
                slot = i;
                break;
            }
            if (ms->unk22[i].type == 0 && type == 0) {
                slot = i;
                break;
            }
            if (GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkF == 0x1C && ms->unk22[i].type == 0 && type == 3) {
                slot = i;
                break;
            }
            if (ms->unk22[i].type == 5) {
                spare = i;
                continue;
            }
            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF == 0 && type == 0) {
                slot = i;
                break;
            }
        }
        if (slot < 0 && spare >= 0) {
            slot = spare;
        }
        if (henko->slot == 0xFF) {
            henko->slot = slot;
        }
        SubWinNaibu_GetSobiHenkaryo(henko, result->val);
        if (ret != -1) {
            return ret;
        }
    } else {
        /* real equip: empty or built-in slots only */
        spare = -1;
        slot = -1;
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part == 0xFFFF) {
                if (slot <= -1) {
                    slot = i;
                }
                continue;
            }
            if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkE == 5) {
                if (ms->unk22[i].type == 3 && type == 3) {
                    slot = i;
                    break;
                }
                if (ms->unk22[i].type == 4 && type == 4) {
                    slot = i;
                    break;
                }
                if (ms->unk22[i].type == 0 && type == 0) {
                    slot = i;
                    break;
                }
                if (GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkF == 0x1C && ms->unk22[i].type == 0 && type == 3) {
                    slot = i;
                    break;
                }
                if (ms->unk22[i].type == 5) {
                    spare = i;
                }
            } else if (GLB_PART_INFO[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF == 0 && type == 0) {
                slot = i;
                break;
            }
        }
        if (slot < 0 && spare >= 0) {
            slot = spare;
        }
        henko->slot = slot;
        SubWinNaibu_SetMsSobi(henko);
        if (playSound != 0) {
            SNDDRV_StartSound(0x100);
        }
    }
    return -1;
}

/* from ovl/sub/work/n018/SBMF_GlbQueryEquipment.c */
/* Asks whether the part itemNo can be equipped on the character's MS: returns -1 if it can, else a conflict code; out[] gets the conflicting parts and slots[] up to two slots the part could replace. */
s32 SBMF_GlbQueryEquipment(s32 charaNo, s32 itemNo, u16 *out, s32 *slots)
{
    u16 count[10];
    s16 handCount[2];
    GlbRec1DA8 *ms;
    GlbRecBFA8 *info;
    GlbRecBFA8 *newInfo;
    s32 ret;
    s32 i;
    s32 mode;
    s32 slotType;
    s32 hasFixed;
    s32 hasSpecial;
    s32 num;
    s32 found;

    hasFixed = 0;
    slotType = -1;
    hasSpecial = 0;
    mode = -1;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
    memset(count, 0, sizeof(count));
    handCount[1] = 0;
    handCount[0] = 0;
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part != 0xFFFF) {
            info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];
            count[info->unkE]++;
            if (info->unkF == 0) {
                hasFixed = 1;
            }
            if (ms->unk22[i].type == 3) {
                GlbRecBFA8 *part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];

                if (part->unkE != 5) {
                    handCount[0]++;
                }
            }
            if (ms->unk22[i].type == 4) {
                GlbRecBFA8 *part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];

                if (part->unkE != 5) {
                    handCount[1]++;
                }
            }
            if (ms->unk22[i].type == 0) {
                GlbRecBFA8 *part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];

                if (part->unkE == 5) {
                    hasSpecial = 1;
                }
            }
            if (ms->unk22[i].part == 0x264) {
                hasSpecial = 1;
            }
        }
    }
    newInfo = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
    if (out != 0) {
        for (i = 0; i < 3; i++) {
            out[i] = 0xFFFF;
        }
    }
    if (slots != 0) {
        slots[0] = slots[1] = -1;
    }
    if (newInfo->unkE < 2) {
        mode = 0;
    } else if (newInfo->unkE == 4) {
        mode = 1;
    }
    ret = func_00682248(ms, newInfo->unk10, itemNo, out, mode);
    if (ret == -1) {
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].part != 0xFFFF) {
                if ((ret = func_00682040(newInfo->unk10, newInfo->unkE, ms->unk22[i].part, ms->unk22[i].type, -1)) != -1) {
                    break;
                }
            }
        }
        if (ret == -1) {
            for (i = 0; i < 6; i++) {
                if (ms->unk22[i].part != 0xFFFF) {
                    info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];
                    ret = func_00682160(newInfo->unkE, info->unk10, info->unkE, ms->unk22[i].type);
                    if (ret != -1) {
                        if (out != 0) {
                            out[1] = ms->unk22[i].part;
                        }
                        break;
                    }
                }
            }
        }
        if (ret != -1) {
            if (out != 0) {
                out[0] = itemNo;
            }
        }
        if (ret == -1) {
            switch (newInfo->unkE) {
            case 0:
                if ((s16)count[0] != 0 && !hasSpecial && !hasFixed) {
                    ret = 2;
                    slotType = 0;
                }
                break;
            case 1:
                if ((s16)count[1] >= 2) {
                    ret = 3;
                    slotType = 1;
                }
                break;
            case 2:
                if ((s16)count[2] > 0) {
                    ret = 4;
                    slotType = 2;
                }
                break;
            case 3:
                if (handCount[0] + handCount[1] >= 2) {
                    ret = 5;
                    slotType = 3;
                }
                break;
            case 4:
                if (handCount[1] != 0 || (s16)count[4] > 0) {
                    ret = 6;
                    slotType = 4;
                }
                break;
            case 5:
                break;
            }
        }
    }
    if (slots != 0 && slotType >= 0) {
        num = 0;
        found = 0;
        for (i = 0; i < 6; i++) {
            if (ms->unk22[i].type == slotType) {
                found = 1;
            } else if (slotType == 3 && ms->unk22[i].type == 4) {
                found = 1;
            }
            if (found) {
                GlbRecBFA8 *part = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];

                if (part->unkE != 5) {
                    slots[num] = i;
                    num++;
                }
                found = 0;
            }
            if (num >= 2) {
                break;
            }
        }
    }
    return ret;
}

/* from ovl/sub/work/n018/func_00682040.c */
/* Checks whether the equipped part partNo (in a slot of type slotType) blocks a new part with equip flags `flags` and kind `kind`; returns the conflict code or -1. */
s32 func_00682040(s32 flags, s32 kind, u16 partNo, u16 slotType, s32 mode)
{
    GlbRecBFA8 *info;
    s32 ret;
    u8 partKind;

    ret = -1;
    if (GLB_DATA->unk22FC[partNo].unk1F != 1) {
        return -1;
    }
    info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[partNo].unk20];
    partKind = info->unkE;
    if ((flags & 1) && partKind == 0 && info->unkF != 0 && partNo != 0x264) {
        if (kind != 3 || mode == 0) {
            ret = 7;
        }
    } else if ((flags & 4) && partKind == 1) {
        if (kind != 3 || mode == 0) {
            ret = 9;
        }
    } else if ((flags & 0x100) && partKind == 2) {
        ret = 0x11;
    } else if ((flags & 0x10) && partKind == 3) {
        if (slotType == 3) {
            ret = 0xB;
        } else if (slotType == 4) {
            ret = 0xD;
        }
    } else if ((flags & 0x40) && partKind == 4) {
        ret = 0xF;
    }
    return ret;
}

/* from ovl/sub/work/n018/func_00682160.c */
/* Checks whether a new part of kind `kind` conflicts with an equipped part (equip flags `flags`, kind otherKind, in a slot of type slotType); returns the conflict code or -1. */
s32 func_00682160(u32 kind, s32 flags, u32 otherKind, s32 slotType)
{
    s32 ret;

    ret = -1;
    if ((flags & 1) && kind == 0) {
        ret = 0;
    } else if ((flags & 4) && kind == 1) {
        ret = 0;
    } else if ((flags & 0x100) && kind == 2) {
        ret = 0;
    } else if ((flags & 0x10) && kind == 3) {
        ret = 0;
    } else if ((flags & 0x40) && kind == 4) {
        ret = 0;
    }
    if (ret != -1) {
        ret = -1;
        switch (otherKind) {
        case 0:
            ret = 8;
            break;
        case 1:
            ret = 0xA;
            break;
        case 2:
            ret = 0x12;
            break;
        case 3:
            if (slotType == 3) {
                ret = 0xC;
            } else if (slotType == 4) {
                if (kind >= 2) {
                    ret = 0xE;
                }
            }
            break;
        case 4:
            ret = 0x10;
            break;
        case 5:
            break;
        }
    }
    return ret;
}

/* from ovl/sub/work/n018/func_00682248.c */
/* Looks for an equipped part of the MS (slots, then the option list, then the slots against the parts' own flags) that conflicts with the new part itemNo; fills out[0..1] with the pair and returns the conflict code or -1. */
s32 func_00682248(GlbRec1DA8 *ms, s32 flags, s32 itemNo, u16 *out, s32 mode)
{
    u16 list[10];
    GlbRecBFA8 *newInfo;
    GlbRecF6A8 *opt;
    s32 ret;
    s32 i;

    ret = -1;
    for (i = 0; i < 6; i++) {
        if (ms->unk22[i].part == 0xFFFF) {
            continue;
        }
        if (mode < 0) {
            GlbRecBFA8 *info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];
            u8 kind = info->unkE;

            if (kind == 3) {
                newInfo = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
                if (newInfo->unkE == kind) {
                    continue;
                }
            }
        }
        ret = SBMF_GlbQueryEqu_SobiJokenSPC(flags, ms->unk22[i].part, ms->unk22[i].type, ms->unk22[i].part, mode);
        if (ret != -1) {
            if (out != 0) {
                out[0] = itemNo;
                out[1] = ms->unk22[i].part;
            }
            break;
        }
    }
    if (ret == -1) {
        for (i = 0; i < 4; i++) {
            list[i] = ms->unk52[i + 6];
        }
        list[4] = ms->unk52[1];
        list[5] = ms->unk52[2];
        list[6] = ms->unk52[3];
        list[7] = ms->unk52[4];
        list[8] = ms->unk52[5];
        list[9] = ms->unk52[0];
        for (i = 0; i < 10; i++) {
            if (list[i] == 0xFFFF) {
                continue;
            }
            if (mode < 0) {
                opt = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[(s16)list[i]].unk20];
                if (opt->unk0 == 2 || opt->unk0 == 3) {
                    newInfo = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
                    if (newInfo->unkE == 3) {
                        continue;
                    }
                }
            }
            ret = SBMF_GlbQueryEqu_SobiJokenSPC(flags, list[i], 0xFFFF, list[i], mode);
            if (ret != -1) {
                if (out != 0) {
                    out[0] = itemNo;
                    out[1] = list[i];
                }
                break;
            }
        }
        if (ret == -1) {
            for (i = 0; i < 6; i++) {
                GlbRecBFA8 *info;

                if (ms->unk22[i].part == 0xFFFF) {
                    continue;
                }
                info = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];
                if (mode < 0) {
                    u8 kind = info->unkE;

                    if (kind == 3) {
                        newInfo = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[itemNo].unk20];
                        if (newInfo->unkE == kind) {
                            continue;
                        }
                    }
                }
                ret = SBMF_GlbQueryEqu_SobiJokenSPC(info->unk10, ms->unk22[i].part, ms->unk22[i].type, itemNo, mode);
                if (ret != -1) {
                    if (out != 0) {
                        out[0] = itemNo;
                        out[1] = ms->unk22[i].part;
                    }
                    break;
                }
            }
        }
    }
    return ret;
}

/* from ovl/sub/work/recovered/SBMF_GlbQueryEqu_SobiJokenSPC.c */
s32 SBMF_GlbQueryEqu_SobiJokenSPC(s32 flags, u16 partNo, u16 slotType, u16 itemNo, s32 mode)
{
#ifdef __mips__
    register s32 mask __asm__("t6") = flags;
#else
    s32 mask = flags;
#endif
    s32 result = -1;
    s32 i, row;
    u32 j;
    if (GLB_DATA->unk22FC[partNo].unk1F == 1) {
        switch (((GlbRecBFA8 *)0x01FE8FA8)[GLB_DATA->unk22FC[partNo].unk20].unkE) {
        case 0: result = 8; break;
        case 1: result = 10; break;
        case 2: result = 18; break;
        case 5: break;
        case 4: result = 16; break;
        case 3:
            if (slotType == 3 && mode == 0) result = 12;
            else if (slotType == 4 && mode == 1) result = 14;
            break;
        }
    } else if (GLB_DATA->unk22FC[partNo].unk1F == 2) {
        switch (((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[partNo].unk20].unk0) {
        case 0: result = 22; break;
        case 1: break;
        case 2: if (mode == 0) result = 21; break;
        case 3: if (mode == 1) result = 21; break;
        case 4: if (mode == 0) result = 20; break;
        case 5: if (mode == 1) result = 20; break;
        default: result = 19; break;
        }
    }
    for (i = 0; i < 20; i++) {
        s32 bit = mask & (1 << i);
        row = -1;
        if (bit & 0x2) row = 0;
        else if (bit & 0x8) row = 1;
        else if (bit & 0x200) row = 4;
        else if (bit & 0x20) row = 2;
        else if (bit & 0x80) row = 3;
        else if (bit & 0x400) row = 5;
        else if (bit & 0x800) row = 6;
        else if (bit & 0x1000) row = 7;
        else if (bit & 0x2000) row = 8;
        else if (bit & 0x4000) row = 9;
        else if (bit & 0x8000) row = 10;
        else if (bit & 0x10000) row = 11;
        else if (bit & 0x20000) row = 12;
        if (row >= 0) {
            for (j = 0; j < 52; j++) {
                if (glb_sobiJoken[row][j] != 0xFFFF && glb_sobiJoken[row][j] == itemNo)
                    return result;
            }
        }
    }
    return -1;
}

/* from ovl/sub/work/n019/func_00682858.c */
/* Returns 1 when the part itemNo is a hand-held part (part kind 3). */
s32 func_00682858(s32 itemNo)
{
    return GLB_PART_INFO[GLB_DATA->unk22FC[itemNo].unk20].unkE == 3;
}

/* from ovl/sub/work/recovered/func_00682890.c */
/* Keep the comparison immediates in the PS2 compiler's scratch registers. */
#ifdef __mips__
#define SOBI_COMPARE(reg, value) ({ register s32 limit __asm__(reg) = (value); limit; })
#else
#define SOBI_COMPARE(reg, value) (value)
#endif
/* Automatic equip: takes every removable part off the member's MS, asks the set-up window for the best set and equips each part of it that is not equipped yet. */
void func_00682890(s32 charaNo, s32 kind)
{
    SobiSetUpCell autoSet[8];
    GlbRec1DA8 *ms;
    GlbRecBFA8 *info;
    SobiSetUpCell *entry;
    s32 i;
    s32 hand;
    s32 argPart;
    s32 partSub;
    u16 part;
    u16 oldType;
    u16 oldPart;

    entry = autoSet;
    ms = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[charaNo]].unk0];
    for (i = 5; i >= 0; i--) {
        part = ms->unk22[i].part;
        if (part == 0xFFFF) {
            continue;
        }
        info = &GLB_PART_INFO[GLB_DATA->unk22FC[part].unk20];
        partSub = info->unkF;
        if (info->unkE != 5 && partSub != 0 && part != 0x264) {
            SUBGAMEN_SobiSetUpWinDelSobiPiece(i);
            func_00681160(charaNo, -1, -1, -1, i);
        }
    }
    SUBGAMEN_SobiSetUpWinAutoSetSobi(kind, charaNo, autoSet);
    for (i = 0; i < 8; i++) {
        part = entry[i].item;
        if (part == SOBI_COMPARE("v0", 0xFFFF)) {
            continue;
        }
        oldType = entry[i].x;
        oldPart = entry[i].y;
        if (SBMF_GlbQueryEquipment(charaNo, part, 0, 0) != SOBI_COMPARE("v1", -1)) {
            continue;
        }
        argPart = part;
        if (func_00682858(part) == SOBI_COMPARE("v1", 1)) {
            if (i == SOBI_COMPARE("v0", 2)) {
                goto leftHand;
            }
            hand = 0;
#ifdef __mips__
            __asm__("" : "+r"(hand));
#endif
            if (i == SOBI_COMPARE("v0", 4)) {
                goto equip;
            }
            hand = 0;
            if (i != SOBI_COMPARE("v0", 5)) {
                goto equip;
            }
leftHand:
            hand = 1;
            argPart = part;
equip:
            SBMF_GlbAddEquipment(charaNo, argPart, oldType, oldPart, hand, 0, 0, 0, 0);
        } else {
            SBMF_GlbAddEquipment(charaNo, part, oldType, oldPart, -1, 0, 0, 0, 0);
        }
    }
}

#undef SOBI_COMPARE

/* from ovl/sub/work/n019/SBMF_GlbGetMSParam.c */
/* Gets the display parameters of an MS (no is a party slot when isMember is set, else an MS number) and stores them in the sub-screen's order. */
void SBMF_GlbGetMSParam(s32 no, s32 isMember, s32 *out, s32 kind)
{
    s32 param[7];

    if (isMember != 0) {
        no = GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0;
    }
    ComonNaibu_GetMsParam(no, param, kind);
    out[0] = param[1];
    out[1] = param[3];
    out[2] = param[4];
    out[3] = param[5];
    out[4] = param[6];
    out[5] = param[2];
    out[6] = param[0];
}

/* from ovl/sub/work/n019/func_00682B50.c */
/* Restores the sub-screen's saved cursor positions from the save data (clamped to the party size) when the "remember cursor" option is on. */
void func_00682B50(SubMainWork *work)
{
    s16 *cursor;
    s32 members;
    s32 i;
    s8 *slot;

    work->unk25 = 0;
    if (GLB_DATA->unk22577 != 0) {
        for (members = 0; members < 6; members++) {
            if (GLB_DATA->unkB89[members] == 0xFF) {
                break;
            }
        }
        slot = (s8 *)&GLB_DATA->unk22C79[1];
        for (i = 0; i < 4; i++, slot++) {
            if (*slot >= members) {
                *slot = members - 1;
            }
        }
        cursor = (s16 *)&work->unk14;
        for (i = 0; i < 6; i++) {
            cursor[i] = (s8)GLB_DATA->unk22C79[i];
        }
        work->unk25 = 1;
    }
}

/* from ovl/sub/work/n019/func_00682C18.c */
/* Stores the sub-screen's cursor positions in the save data when the "remember cursor" option is on; otherwise clears them and all the saved window cursors. */
void func_00682C18(SubMainWork *work)
{
    s16 *cursor;
    s32 i;
    s32 j;

    if (GLB_DATA->unk22577 != 0) {
        cursor = (s16 *)&work->unk14;
        for (i = 0; i < 6; i++) {
            GLB_DATA->unk22C79[i] = cursor[i];
        }
        work->unk25 = 1;
        return;
    }
    cursor = (s16 *)&work->unk14;
    for (i = 5; i >= 0; i--) {
        cursor[i] = 0;
    }
    work->unk25 = 0;
    for (i = 0; i < 6; i++) {
        for (j = 0; j < 2; j++) {
            GLB_DATA->unk22C7F[i][j] = 0;
            GLB_DATA->unk22C8C[i][j] = 0;
            GLB_DATA->unk22CA4[i][j] = 0;
            GLB_DATA->unk22CBC[i][j] = 0;
            GLB_DATA->unk22CD4[i][j] = 0;
            GLB_DATA->unk22CF0[i][j] = 0;
        }
    }
    for (i = 0; i < 2; i++) {
        GLB_DATA->unk22CEC[i] = 0;
        GLB_DATA->unk22D08[i] = 0;
        GLB_DATA->unk22D0C[i] = 0;
        GLB_DATA->unk22D10[i] = 0;
        GLB_DATA->unk22D14[i] = 0;
    }
}

/* from ovl/sub/work/port/FADE_SetFlag.c */
/* Sets the flag of the running fade task. */
void FADE_SetFlag(s32 flag)
{
    ((TitleFadeWork *)D_006C3A00->state)->flag = flag;
}

/* from ovl/sub/work/port/FADEIN_Start.c */
/* Starts the fade-in task. */
void FADEIN_Start(s32 frames)
{
    D_006C3A00 = SYS_RgstTask(func_00682E58, 0x18, 0xFE);
    func_00683068(0x261, 4, 0xA0, 0xFF, frames);
}

/* from ovl/sub/work/port/FADEOUT_Start.c */
/* Starts the fade-out task. */
void FADEOUT_Start(s32 frames)
{
    D_006C3A00 = SYS_RgstTask(func_00682F60, 0x18, 0xFE);
    func_00683068(0x261, 4, 0xA0, 0, frames);
}

/* from ovl/sub/work/port/FADEIN_IsEnd.c */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 FADEIN_IsEnd(void)
{
    if (D_006C3A00 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_006C3A00->state)->unk14;
}

/* from ovl/sub/work/port/FADEOUT_IsEnd.c */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 FADEOUT_IsEnd(void)
{
    if (D_006C3A00 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_006C3A00->state)->unk14;
}

/* from ovl/sub/work/port/FADE_Reset.c */
/* Removes the fade task and its resources. */
void FADE_Reset(void)
{
    func_006831D8();
}

/* from ovl/sub/work/port/func_00682E58.c */
/* Fade task step: draws the full-screen panel and ramps its alpha down over work->unkC frames. */
void func_00682E58(Task *task)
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
    param.unk24 = D_006A66D0;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A66E8;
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

/* from ovl/sub/work/port/func_00682F60.c */
/* Fade task step: draws the full-screen panel and ramps its alpha up over work->unkC frames. */
void func_00682F60(Task *task)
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
    param.unk24 = D_006A66D0;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A66E8;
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

/* from ovl/sub/work/port/func_00683068.c */
/* Sets up the fade work: camera, sub raster, and the full-screen panel primitive. */
void func_00683068(s32 prim, s32 cameraHandle, s32 textureHandle, s32 alpha, s32 frames)
{
    WinDrawInitParam init;
    WinDrawParam param;
    TitleFadeWork *work;
    B3dCamera *camera;

    work = (TitleFadeWork *)D_006C3A00->state;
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
    init.unk14 = D_006A66E8;
    init.unk18 = 0;
    init.unk1C = D_006A66D0;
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
    param.unk24 = D_006A66D0;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A66E8;
    WIN_Draw(&param);
}

/* from ovl/sub/work/port/func_006831D8.c */
/* Frees the fade task: sub raster, camera, panel primitive and the task itself. */
void func_006831D8(void)
{
    TitleFadeWork *work;

    if (D_006C3A00 != NULL) {
        work = (TitleFadeWork *)D_006C3A00->state;
        B3D_DelTexture(work->texture);
        B3D_DelCamera(work->camera);
        B3D_UnLink2DDrawPrim(work->unk2);
        SYS_DelTask(D_006C3A00);
        D_006C3A00 = NULL;
    }
}

/* from ovl/sub/work/port/WINCMN_GetMergeFileAdr.c */
/* Returns the address of entry `index` inside a merged file. */
void *WINCMN_GetMergeFileAdr(void *file, s32 index)
{
    return (u8 *)file + func_00683258(file, index);
}

/* from ovl/sub/work/port/func_00683258.c */
/* Returns the offset of entry `index` from a merged file's header table. */
s32 func_00683258(void *file, s32 index)
{
    return ((s32 *)file)[index + 3];
}

/* from ovl/sub/work/port/WINCMN_GetCharaName.c */
/* Copies the name of a character into `dst`. */
void WINCMN_GetCharaName(u8 charaNo, char *dst)
{
    u8 *chara;

    func_0(charaNo, &chara);
    strcpy(dst, (char *)(0x01FDE880 + chara[0] * 0x78));
}

/* from ovl/sub/work/port/WINCMN_GetZeneiNum.c */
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

/* from ovl/sub/work/port/WINCMN_GetKoeiNum.c */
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

/* from ovl/sub/work/port/WINCMN_GetTekiNum.c */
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

/* from ovl/sub/work/port/WINCMN_GetKetasu.c */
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

/* from ovl/sub/work/port/WINCMN_DelTexture.c */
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

/* from ovl/sub/work/recovered/WINCMN_GetCharaStatus.c */
/* Fills `list` (4 entries, -1 terminated) with the status ailments of a character. */
void WINCMN_GetCharaStatus(u8 charaNo, s8 *list)
{
    s32 count;
    s32 i;

    count = Naibu_GetCharJyotaiIjyo(charaNo, list);
    for (i = count; i < 4; i++) {
        list[i] = -1;
    }
    if (Naibu_MsJyotaiChk(charaNo, 6) == 1) {
        return;
    }
    if (Naibu_CharJyotaiChk(charaNo, 8) != 1) {
        if (Naibu_GetMsTokushu(charaNo, 7) == 1) {
            list[count] = 8;
            count++;
        }
    }
    if (Naibu_GetMsTokushu(charaNo, 9) == 1) {
        list[count] = 9;
    }
}

/* from ovl/sub/work/recovered/WINCMN_GetMSStatus.c */
/* Fills `list` (6 entries, -1 terminated) with the status ailments of a mobile suit. */
void WINCMN_GetMSStatus(u8 msNo, s8 *list)
{
    s32 count;
    s32 i;

    count = Naibu_GetMsJyotaiIjyo(msNo, list);
    for (i = count; i < 6; i++) {
        list[i] = -1;
    }
    if (Naibu_MsJyotaiChk(msNo, 1) != 1) {
        if (Naibu_GetMsTokushu(msNo, 1) == 1) {
            list[count] = 1;
            count++;
        }
    }
    if (Naibu_MsJyotaiChk(msNo, 3) != 1) {
        if (Naibu_GetMsTokushu(msNo, 3) == 1) {
            list[count] = 3;
            count++;
        }
    }
    if (Naibu_MsJyotaiChk(msNo, 5) != 1) {
        if (Naibu_GetMsTokushu(msNo, 5) == 1) {
            list[count] = 5;
        }
    }
}

/* from ovl/sub/work/port/WINCMN_GetTechnicSortList.c */
/* Sorts a list of technique numbers into ascending order. */
void WINCMN_GetTechnicSortList(u16 *list, s32 num)
{
    if (num >= 2) {
        func_006836F8(list, 0, num - 1);
    }
}

/* from ovl/sub/work/port/WINCMN_GetBstSortList.c */
/* Sorts a list of character numbers by sort key, then by number among equal keys. */
void WINCMN_GetBstSortList(u16 *list, s32 num)
{
    s32 i;
    u16 a;
    u16 b;

    if (num >= 2) {
        func_00683828(list, 0, num - 1);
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

/* from ovl/sub/work/port/func_006836F8.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_006836F8(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_00683770(list, left, right);
        func_006836F8(list, left, mid - 1);
        func_006836F8(list, mid + 1, right);
    }
}

/* from ovl/sub/work/port/func_00683770.c */
/* Quicksort partition of a u16 list in ascending order; returns the pivot's final index. */
s32 func_00683770(u16 *list, s32 lo, s32 hi)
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

/* from ovl/sub/work/port/func_00683828.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_00683828(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_006838A0(list, left, right);
        func_00683828(list, left, mid - 1);
        func_00683828(list, mid + 1, right);
    }
}

/* from ovl/sub/work/port/func_006838A0.c */
/* Quicksort partition step by character sort key: pivot is list[hi], returns its final index. */
s32 func_006838A0(u16 *list, s32 lo, s32 hi)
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

/* from ovl/sub/work/port/WINCMN_drawLinkF4.c */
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

/* from ovl/sub/work/port/WINCMN_drawLinkG4.c */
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

/* from ovl/sub/work/port/WINCMN_drawLinkFT4.c */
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

/* from ovl/sub/work/port/WINCMN_drawLinkGT4.c */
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

/* from ovl/sub/work/port/WINCMN_DrawF4.c */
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

/* from ovl/sub/work/port/WINCMN_DrawG4.c */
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

/* from ovl/sub/work/recovered/WINCMN_DrawFT4.c */
void WINCMN_DrawFT4(WincmnFT4Param *param)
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

/* from ovl/sub/work/port/WINCMN_DrawGT4.c */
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

/* from ovl/sub/work/port/WINCMN_SetUVWH_NO.c */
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

/* from ovl/sub/work/port/WINCMN_SetUVWH_NO_LeftShift.c */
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

/* from ovl/sub/work/port/WINCMN_CursorPosShusei1.c */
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

/* from ovl/sub/work/port/WINCMN_CursorPosShusei2.c */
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

/* from ovl/sub/work/port/WINCMN_SetMSStatus.c */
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

/* from ovl/sub/work/port/WINCMN_SetCharaStatus.c */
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

/* from ovl/sub/work/port/WIN_TitleScrollDrawInit.c */
/* Creates the prims of a window with a title bar and a scroll bar. */
void WIN_TitleScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00685930(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00685AE0(param->unk3C + 0x1E, param->unk10, param->unk14);
    func_00685CB8(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 11;
    init.unk14 = D_006A6BA8;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/port/WIN_TitleDrawInit.c */
/* Creates the prims of a window with a title bar. */
void WIN_TitleDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00685930(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00685AE0(param->unk3C + 0x1E, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_006A6BB8;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/port/WIN_ScrollDrawInit.c */
/* Creates the prims of a window with a scroll bar. */
void WIN_ScrollDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00685930(param->unk38, param->unk3C, param->unk10, param->unk14);
    func_00685CB8(param->unk38 + 0x48, param->unk24, param->unk28, param->unk2C, param->unk30, param->unk10);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 8;
    init.unk14 = D_006A6BC8;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/port/WIN_NormalDrawInit.c */
/* Creates the prims of a plain window frame. */
void WIN_NormalDrawInit(WinNormalParam *param)
{
    WinDrawInitParam init;

    func_00685930(param->unk38, param->unk3C, param->unk10, param->unk14);
    init.unk0 = param->unk0;
    init.unk4 = param->unk4;
    init.unk8 = param->unk10;
    init.unkC = param->unk14;
    init.unk10 = 5;
    init.unk14 = D_006A6BC0;
    init.unk1C = param->unk38;
    init.unk20 = (s32)param->unk3C;
    init.unk18 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/port/WIN_TitleScrollDraw.c */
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
        switch (D_006A6BA8[typeNo]) {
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

/* from ovl/sub/work/port/WIN_TitleDraw.c */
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
        switch (D_006A6BB8[typeNo]) {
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

/* from ovl/sub/work/recovered/WIN_ScrollDraw.c */
void WIN_ScrollDraw(WinNormalParam *param)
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
    for (; i < 8; typeNo++, i++, id++) {
        switch (D_006A6BC8[typeNo]) {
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

/* from ovl/sub/work/recovered/WIN_NormalDraw.c */
void WIN_NormalDraw(WinNormalParam *param)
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
    for (; i < 5; typeNo++, i++, id++) {
        switch (D_006A6BC0[typeNo]) {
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

/* from ovl/sub/work/port/WIN_TitleScrollDispON_OFF.c */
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
        switch (D_006A6BA8[typeNo]) {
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

/* from ovl/sub/work/recovered/WIN_NormalDispON_OFF.c */
void WIN_NormalDispON_OFF(WinNormalParam *param, s32 on)
{
    s32 id;
    s32 i;
    s32 typeNo;
    B3d2DDrawPrim *prim;

    typeNo = 0;
    i = 0;
    id = param->unk4;
    for (; i < 5; typeNo++, i++, id++) {
        switch (D_006A6BC0[typeNo]) {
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

/* from ovl/sub/work/port/WIN_NormalDrawEnd.c */
/* Unlinks the five draw prims of a normal window. */
void WIN_NormalDrawEnd(WinNormalParam *param)
{
    s32 i;

    for (i = 0; i < 5; i++) {
        B3D_UnLink2DDrawPrim(param->unk4 + i);
    }
}

/* from ovl/sub/work/port/func_00685930.c */
/* Fills the prim definitions of a plain window: gradient background and the four frame edges. */
void func_00685930(WincmnLinkF4 *frame, WincmnLinkG4 *back, s32 width, s32 height)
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

/* from ovl/sub/work/port/func_00685AE0.c */
/* Fills the prim definitions of a window title bar: the gradient bar and its upper and lower trim. */
void func_00685AE0(WincmnLinkG4 *bar, s32 width, s32 height)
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

/* from ovl/sub/work/port/func_00685CB8.c */
/* Fills the prim definitions of a window scroll bar: frame, trough and the thumb sized by shown/total. */
void func_00685CB8(WincmnLinkF4 *part, s32 y, s32 height, s32 shown, s32 total, s32 width)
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

/* from ovl/sub/work/port/WIN_DrawInit.c */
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

/* from ovl/sub/work/port/WIN_Draw.c */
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

/* from ovl/sub/work/port/WIN_PadNyuryoku1.c */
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

/* from ovl/sub/work/port/WIN_PadNyuryoku2.c */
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

/* from ovl/sub/work/port/WIN_DrawCursor1.c */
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

/* from ovl/sub/work/port/WIN_DrawCursor2.c */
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

/* from ovl/sub/work/port/WIN_CursorAnim.c */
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

/* from ovl/sub/work/n019/BaseWindowOpen.c */
/* Registers the base window task with the given priority and marks its work as freshly opened. */
Task *BaseWindowOpen(u16 priority)
{
    Task *task;
    SubBaseWindowWork *work;

    task = SYS_RgstTask(func_00687978, sizeof(SubBaseWindowWork), priority);
    if (task != NULL) {
        work = (SubBaseWindowWork *)task->state;
        work->init = 1;
        work->kill = 0;
        work->hasScroll = 1;
        work->hasCursor = 1;
    }
    return task;
}

/* from ovl/sub/work/n020/func_00687978.c */
/* Task of a base window: sets up its 12 frame/title/scroll bar/cursor quads, then places and colours them every frame. */
void func_00687978(Task *task)
{
    SubBaseWindowWork *work = (SubBaseWindowWork *)task->state;
    B3d2DQuadPrim *prim;
    s32 i;
    s32 j;
    const B3dRGBA (*table)[4];
    s32 alpha;
    s32 bright;
    const B3dRGBA *color;
    u8 r, g, b, a;

    if (work->kill != 0) {
        for (i = 0; i < 12; i++) {
            if (work->prims[i] != -1) {
                B3D_UnLink2DDrawPrim(work->prims[i]);
            }
        }
        SYS_DelTask(task);
        return;
    }

    if (work->init != 0) {
        for (i = 0; i < 5; i++) {
            work->prims[i] = work->primBase + i;
        }
        if (work->noTitle == 0) {
            work->prims[5] = work->primBase + i++;
            work->prims[6] = work->primBase + i++;
            work->prims[7] = work->primBase + i++;
        } else {
            work->prims[5] = -1;
            work->prims[6] = -1;
            work->prims[7] = -1;
        }
        if (work->hasScroll == 1) {
            work->prims[8] = work->primBase + i++;
            work->prims[9] = work->primBase + i++;
            work->prims[10] = work->primBase + i++;
        } else {
            work->prims[8] = -1;
            work->prims[9] = -1;
            work->prims[10] = -1;
        }
        if (work->hasCursor == 1) {
            work->prims[11] = work->primBase + i;
        } else {
            work->prims[11] = -1;
        }

        for (i = 0; i < 12; i++) {
            if (work->prims[i] != -1) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[i]);
                prim->unk8 |= D_006ADF60[D_006ADF68[i]];
                prim->unkC = work->camera;
                prim->unk98 = -1;
                prim->unkF = 3;
                if (i != 11) {
                    prim->unkD = 1;
                } else {
                    prim->unkD = 3;
                }
                prim->unkE = work->layer + D_006ADF78[i];
                for (j = 0; j < 4; j++) {
                    prim->q[j] = ourGlobals.zBufferNear;
                }
                B3D_Link2DDrawPrim(work->prims[i]);
            }
        }
        work->init = 0;
    }

    if (work->visible != 0) {
        alpha = (work->alpha << 7) / 100;
        bright = (work->bright << 7) / 100;
        for (i = 0; i < 11; i++) {
            if (work->prims[i] != -1) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[i]);
                table = D_006ADEE0;
                color = table[D_006ADF50[i]];
                for (j = 0; j < 4; j++) {
                    r = (color[j].r * bright) >> 7;
                    g = (color[j].g * bright) >> 7;
                    b = (color[j].b * bright) >> 7;
                    a = (color[j].a * alpha) >> 7;
                    prim->colors[j].r = r;
                    prim->colors[j].g = g;
                    prim->colors[j].b = b;
                    prim->colors[j].a = a;
                }
            }
        }

        /* background */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[0]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x;
        prim->x[1] = prim->x[2] = prim->x[0] + work->w;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + work->h;

        /* left edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[1]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x;
        prim->x[1] = prim->x[2] = prim->x[0] + 2;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + work->h;

        /* right edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[2]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x + work->w - 2;
        prim->x[1] = prim->x[2] = prim->x[0] + 2;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + work->h;

        /* top edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[3]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x + 2;
        prim->x[1] = prim->x[2] = prim->x[0] + work->w - 4;
        prim->y[0] = prim->y[1] = work->y;
        prim->y[2] = prim->y[3] = prim->y[0] + 2;

        /* bottom edge */
        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[4]);
        prim->unk8 |= 1;
        prim->x[0] = prim->x[3] = work->x + 2;
        prim->x[1] = prim->x[2] = prim->x[0] + work->w - 4;
        prim->y[0] = prim->y[1] = work->y + work->h - 2;
        prim->y[2] = prim->y[3] = prim->y[0] + 2;

        if (work->noTitle == 0) {
            /* title bar */
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[5]);
            prim->unk8 |= 1;
            prim->x[0] = prim->x[3] = work->x + 6;
            prim->x[1] = prim->x[2] = prim->x[0] + work->w - 12;
            prim->y[0] = prim->y[1] = work->y + 6;
            prim->y[2] = prim->y[3] = prim->y[0] + 22;

            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[6]);
            prim->unk8 |= 1;
            prim->x[0] = prim->x[3] = work->x + 6;
            prim->x[1] = prim->x[2] = prim->x[0] + work->w - 12;
            prim->y[0] = prim->y[1] = work->y + 8;
            prim->y[2] = prim->y[3] = prim->y[0] + 18;

            /* footer bar */
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[7]);
            prim->unk8 |= 1;
            prim->x[0] = prim->x[3] = work->x + 6;
            prim->x[1] = prim->x[2] = prim->x[0] + work->w - 12;
            prim->y[0] = prim->y[1] = work->y + work->h - 10;
            prim->y[2] = prim->y[3] = prim->y[0] + 4;
        }

        if (work->hasScroll != 0) {
            if (work->scrollOn != 0) {
                /* scroll bar frame, groove and thumb */
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[8]);
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->w - 16;
                prim->x[1] = prim->x[2] = prim->x[0] + 12;
                prim->y[0] = prim->y[1] = work->y + work->scrollY;
                prim->y[2] = prim->y[3] = prim->y[0] + work->scrollH;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[9]);
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->w - 14;
                prim->x[1] = prim->x[2] = prim->x[0] + 8;
                prim->y[0] = prim->y[1] = work->y + work->scrollY + 2;
                prim->y[2] = prim->y[3] = prim->y[0] + work->scrollH - 4;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[10]);
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->w - 12;
                prim->x[1] = prim->x[2] = prim->x[0] + 4;
                prim->y[0] = prim->y[1] = work->y + work->scrollY + 4 + work->scrollBarPos;
                prim->y[2] = prim->y[3] = prim->y[0] + work->scrollBarLen;
            } else {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[8]);
                prim->unk8 &= ~1;
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[9]);
                prim->unk8 &= ~1;
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[10]);
                prim->unk8 &= ~1;
            }
        }

        if (work->hasCursor == 1) {
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[11]);
            if (work->cursorOn != 0) {
                prim->unk8 |= 1;
                prim->x[0] = prim->x[3] = work->x + work->cursorX;
                prim->x[1] = prim->x[2] = prim->x[0] + work->cursorW;
                prim->y[0] = prim->y[1] = work->y + work->cursorY;
                prim->y[2] = prim->y[3] = prim->y[0] + work->cursorH;
                bright = (work->cursorBright << 7) / 100;
                alpha = (work->alpha << 7) / 100;
                color = D_006ADEE0[D_006ADF50[11]];
                for (i = 0; i < 4; i++) {
                    r = (color[i].r * bright) >> 7;
                    g = (color[i].g * bright) >> 7;
                    b = (color[i].b * bright) >> 7;
                    a = (color[i].a * alpha) >> 7;
                    prim->colors[i].r = r;
                    prim->colors[i].g = g;
                    prim->colors[i].b = b;
                    prim->colors[i].a = a;
                }
            } else {
                prim->unk8 &= ~1;
            }
        }
    } else {
        for (i = 0; i < 12; i++) {
            if (work->prims[i] != -1) {
                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(work->prims[i]);
                prim->unk8 &= ~1;
            }
        }
    }
}

/* from ovl/sub/work/n021/ConfigWindowOpen.c */
/* Starts the config window task in the given mode; returns 0 when one is already open. */
s32 ConfigWindowOpen(s32 mode)
{
    Task *task;
    ConfigWindowWork *work;

    if (D_006A6C84 == 0) {
        task = SYS_RgstTask(func_00688568, sizeof(ConfigWindowWork), 0x6E);
        work = (ConfigWindowWork *)task->state;
        D_006C3A04 = task;
        work->unk19 = 1;
        work->unk1B = 1;
        work->unk20 = 0x94;
        work->unk1A = 0;
        work->unk14 = 0;
        work->mode = mode;
        D_006A6C84 = 1;
        return 1;
    }
    return 0;
}

/* from ovl/sub/work/n021/ConfigWindowGetStat.c */
/* Returns nonzero while the config window is open. */
s32 ConfigWindowGetStat(void)
{
    return D_006A6C84;
}

/* from ovl/sub/work/n021/ConfigWindowGetCursorPos.c */
/* Returns the config window's current cursor row. */
s32 ConfigWindowGetCursorPos(void)
{
    return ((ConfigWindowWork *)D_006C3A04->state)->cursor;
}

/* from ovl/sub/work/n022/func_00688568.c */
/* Task of the config window: builds the option grid, handles the pad, draws the texts and fades the window in and out. */
void func_00688568(Task *task)
{
    ConfigWindowWork *work = (ConfigWindowWork *)task->state;
    SubBaseWindowWork *win;
    B3d2DQuadPrim *prim;
    s32 i;
    s32 j;
    s32 k;
    s32 value;

    if (work->unk19 != 0) {
        work->unk24 = BaseWindowOpen(0x6D);
        win = (SubBaseWindowWork *)work->unk24->state;
        win->visible = 1;
        win->bright = 100;
        win->x = 8;
        win->y = 0x48;
        win->w = 0x1F0;
        win->h = 0x15D;
        win->alpha = 0;
        win->noTitle = 0;
        win->camera = work->mode;
        win->primBase = 0x5A9;
        win->cursorOn = 0;
        win->scrollOn = 0;
        win->layer = work->unk20 + 1;

        work->saved[0] = SUB_CONFIG_SAVE->unk2573;
        for (i = 1; i < 4; i++) {
            if (SUB_CONFIG_SAVE->unk2574 == i) {
                work->saved[i] = 1;
            } else if (SUB_CONFIG_SAVE->unk2575 == i) {
                work->saved[i] = 2;
            } else if (SUB_CONFIG_SAVE->unk2576 == i) {
                work->saved[i] = 3;
            } else {
                work->saved[i] = 0;
            }
        }
        work->saved[4] = SUB_CONFIG_SAVE->unk2577;
        work->saved[5] = SUB_CONFIG_SAVE->unk25AC;
        work->saved[6] = SUB_CONFIG_SAVE->unk2578;
        work->saved[7] = 0;
        for (i = 0; i < sizeof(work->values); i++) {
            work->values[i] = 0;
        }
        work->cursor = 0;
        work->values[0] = work->saved[0];

        for (i = 0; i < sizeof(work->values); i++) {
            for (j = 0; j < 5; j++) {
                s32 x;
                s32 y;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 5 + j + 0x5B5);
                prim->unk8 |= D_006ADFF8[D_006AE000[j]] | 1;
                prim->unkC = work->mode;
                prim->unk98 = -1;
                x = D_006ADF90[j].x + 7;
                y = D_006ADF90[j].y + 0x35;
                prim->x[0] = prim->x[3] = win->x + x;
                prim->x[1] = prim->x[2] = prim->x[0] + D_006ADF90[j].w;
                prim->y[0] = prim->y[1] = win->y + y + i * 30;
                prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[j].h;
                prim->unkF = 3;
                prim->unkE = work->unk20 + 1;
                prim->unkD = 1;
                for (k = 0; k < 4; k++) {
                    prim->q[k] = ourGlobals.zBufferNear;
                    prim->colors[k] = D_006ADFB8[D_006ADFD8[j][k]];
                }
                B3D_Link2DDrawPrim(i * 5 + j + 0x5B5);
            }
        }

        for (i = 0; i < 2; i++) {
            s32 x;
            s32 y;

            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x5E2);
            prim->unk8 |= D_006ADFF8[0];
            prim->unkC = work->mode;
            prim->unk98 = -1;
            x = D_006ADF90[i].x + 7;
            y = D_006ADF90[i].y + 0x35;
            prim->x[0] = prim->x[3] = win->x + x;
            prim->x[1] = prim->x[2] = prim->x[0] + D_006ADF90[i].w;
            prim->y[0] = prim->y[1] = win->y + y;
            prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[i].h;
            prim->unkF = 3;
            prim->unkE = work->unk20 + 2;
            prim->unkD = 3;
            for (j = 0; j < 4; j++) {
                prim->q[j] = ourGlobals.zBufferNear;
                prim->colors[j] = D_006ADFB8[D_006ADFF0[i][j]];
            }
            B3D_Link2DDrawPrim(i + 0x5E2);
        }
        work->blinkDir[1] = 1;
        work->blink[0] = 75;
        work->blink[1] = 25;
        work->blinkDir[0] = 0;
        work->unk19 = 0;
    } else {
        win = (SubBaseWindowWork *)work->unk24->state;
    }

    if (work->unk1A != 0) {
        if (sys_padTrig[0] & 0x4000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == 8) {
                work->cursor = 0;
            } else {
                work->cursor++;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->cursor != 8) {
                SNDDRV_StartSound(0xFC);
                work->cursor++;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padTrig[0] & 0x1000) {
            SNDDRV_StartSound(0xFC);
            if (work->cursor == 0) {
                work->cursor = 8;
            } else {
                work->cursor--;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padRepeat[0] & 0x1000) {
            if (work->cursor != 0) {
                SNDDRV_StartSound(0xFC);
                work->cursor--;
            }
            work->values[work->cursor] = work->saved[work->cursor];
        } else if (sys_padTrig[0] & 0x8000) {
            if (work->cursor < 7) {
                SNDDRV_StartSound(0xFC);
                if (work->values[work->cursor] == 0) {
                    work->values[work->cursor] = D_006AE100[work->cursor] - 1;
                } else {
                    work->values[work->cursor]--;
                }
            }
        } else if (sys_padRepeat[0] & 0x8000) {
            if (work->cursor < 7) {
                if (work->values[work->cursor] != 0) {
                    SNDDRV_StartSound(0xFC);
                    work->values[work->cursor]--;
                }
            }
        } else if (sys_padTrig[0] & 0x2000) {
            if (work->cursor < 7) {
                SNDDRV_StartSound(0xFC);
                if (work->values[work->cursor] == D_006AE100[work->cursor] - 1) {
                    work->values[work->cursor] = 0;
                } else {
                    work->values[work->cursor]++;
                }
            }
        } else if (sys_padRepeat[0] & 0x2000) {
            if (work->cursor < 7) {
                if (work->values[work->cursor] != D_006AE100[work->cursor] - 1) {
                    SNDDRV_StartSound(0xFC);
                    work->values[work->cursor]++;
                }
            }
        } else if (sys_padTrig[0] & 0x40) {
            if (work->cursor == 7) {
                SNDDRV_StartSound(0xFD);
                for (i = 0; i < 7; i++) {
                    work->saved[i] = D_006AE110[i];
                }
                DISC_SetChannel(D_006AE110[6]);
            } else if (work->cursor == 8) {
                SNDDRV_StartSound(0xFD);
                work->unk1A = 0;
                work->unk1B = 2;
            } else {
                if (work->cursor >= 1 && work->cursor <= 3) {
                    for (i = 1; i < 4; i++) {
                        if (work->cursor != i && work->saved[i] == work->values[work->cursor] && work->saved[i] != 0) {
                            work->saved[i] = work->saved[work->cursor];
                        }
                    }
                } else if (work->cursor == 6) {
                    DISC_SetChannel(work->values[6]);
                }
                if (work->saved[work->cursor] == work->values[work->cursor]) {
                    SNDDRV_StartSound(0xFF);
                } else {
                    SNDDRV_StartSound(0xFD);
                }
                work->saved[work->cursor] = work->values[work->cursor];
            }
        } else if (sys_padTrig[0] & 0x20) {
            SNDDRV_StartSound(0xFE);
            work->unk1A = 0;
            work->unk1B = 2;
        }

        for (i = 0; i < 2; i++) {
            if (work->blinkDir[i] != 0) {
                value = work->blink[i];
                value += B3D_GetVSyncInterval();
                if (value < 100) {
                    work->blink[i] = value;
                } else {
                    work->blink[i] = 100;
                    work->blinkDir[i] = 0;
                }
            } else {
                value = work->blink[i];
                value -= B3D_GetVSyncInterval();
                if (value <= 0) {
                    work->blink[i] = 0;
                    work->blinkDir[i] = 1;
                } else {
                    work->blink[i] = value;
                }
            }
        }

        {
            s32 y;

            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x5E2);
            y = D_006ADF90[0].y + 0x35;
            prim->y[0] = prim->y[1] = win->y + y + work->cursor * 30;
            prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[0].h;
            prim->unk8 |= 1;
            for (i = 0; i < 4; i++) {
                prim->colors[i].r = D_006ADFB8[D_006ADFF0[0][i]].r * work->blink[0] / 100;
                prim->colors[i].g = D_006ADFB8[D_006ADFF0[0][i]].g * work->blink[0] / 100;
                prim->colors[i].b = D_006ADFB8[D_006ADFF0[0][i]].b * work->blink[0] / 100;
                prim->colors[i].a = D_006ADFB8[D_006ADFF0[0][i]].a;
            }
        }

        prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(0x5E3);
        if (work->cursor >= 7) {
            prim->unk8 &= ~1;
        } else {
            s32 x;
            s32 y;

            x = D_006ADF90[work->values[work->cursor] + 1].x + 7;
            prim->x[0] = prim->x[3] = win->x + x;
            prim->x[1] = prim->x[2] = prim->x[0] + D_006ADF90[work->values[work->cursor] + 1].w;
            y = D_006ADF90[work->values[work->cursor] + 1].y + 0x35;
            prim->y[0] = prim->y[1] = win->y + y + work->cursor * 30;
            prim->y[2] = prim->y[3] = prim->y[0] + D_006ADF90[work->values[work->cursor] + 1].h;
            for (i = 0; i < 4; i++) {
                prim->colors[i].r = D_006ADFB8[D_006ADFF0[1][i]].r * work->blink[1] / 100;
                prim->colors[i].g = D_006ADFB8[D_006ADFF0[1][i]].g * work->blink[1] / 100;
                prim->colors[i].b = D_006ADFB8[D_006ADFF0[1][i]].b * work->blink[1] / 100;
                prim->colors[i].a = D_006ADFB8[D_006ADFF0[1][i]].a;
            }
            prim->unk8 |= 1;
        }
    } else {
        for (i = 0; i < 2; i++) {
            prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i + 0x5E2);
            prim->unk8 &= ~1;
        }
    }

    FSF_SetDispArea(win->x, win->y, 0x1F0, 0x15D, 0);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_SetColor(win->bright * 255 / 100, win->bright * 255 / 100, win->bright * 255 / 100, 0xFF);
    FSF_SetCanning(-1);
    FSF_ChangeCamera(work->mode);
    FSF_SetPriority(work->unk20 + 3);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 30.0f, 9.0f);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, work->unk14 * 255 / 100);
    FSF_Print("Config");
    for (i = 0; i < 9; i++) {
        FSF_MoveFocus(1, 8.0f, i * 30 + 0x38);
        FSF_SetFontColor(0xFF, 0xFF, 0xFF, work->unk14 * 255 / 100);
        FSF_Print("%s", D_006A6BD0[i][0]);
        for (j = 1; j < 5; j++) {
            ((u8 (*)(s16, u16, u8))FSF_SetRegion)(D_006ADF90[j].x + 7, D_006ADF90[j].w, 2);
            if (work->saved[i] == j - 1) {
                FSF_SetFontColor(0xFF, 0xFF, 0xFF, work->unk14 * 255 / 100);
            } else {
                FSF_SetFontColor(0x8E, 0x8E, 0x8E, work->unk14 * 255 / 100);
            }
            FSF_PrintRegion("%s", D_006A6BD0[i][j]);
        }
    }

    if (work->unk1B == 1) {
        win->alpha += 20;
        work->unk14 += 20;
        if (work->unk14 >= 100) {
            work->unk14 = 100;
            win->alpha = 100;
            work->unk1A = 1;
            work->unk1B = 0;
        }
        for (i = 0; i < 7; i++) {
            for (j = 0; j < 5; j++) {
                s32 id = j + 0x5B5;

                prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 5 + id);
                for (k = 0; k < 4; k++) {
                    prim->colors[k].a = D_006ADFB8[D_006ADFD8[j][k]].a * work->unk14 / 100;
                }
            }
        }
    } else if (work->unk1B == 2) {
        win->alpha -= 20;
        work->unk14 -= 20;
        if (work->unk14 <= 0) {
            for (i = 0x5B5; i < 0x5E4; i++) {
                B3D_UnLink2DDrawPrim(i);
            }
            win->kill = 1;
            D_006A6C84 = 0;
            SUB_CONFIG_SAVE->unk2573 = work->saved[0];
            SUB_CONFIG_SAVE->unk2577 = work->saved[4];
            SUB_CONFIG_SAVE->unk25AC = work->saved[5];
            SUB_CONFIG_SAVE->unk2578 = work->saved[6];
            SUB_CONFIG_SAVE->unk2574 = 0;
            SUB_CONFIG_SAVE->unk2575 = 0;
            SUB_CONFIG_SAVE->unk2576 = 0;
            for (i = 1; i < 4; i++) {
                if (work->saved[i] == 1) {
                    SUB_CONFIG_SAVE->unk2574 = i;
                } else if (work->saved[i] == 2) {
                    SUB_CONFIG_SAVE->unk2575 = i;
                } else if (work->saved[i] == 3) {
                    SUB_CONFIG_SAVE->unk2576 = i;
                }
            }
            SYS_DelTask(task);
        } else {
            for (i = 0; i < 8; i++) {
                for (j = 0; j < 5; j++) {
                    s32 id = j + 0x5B5;

                    prim = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 5 + id);
                    for (k = 0; k < 4; k++) {
                        prim->colors[k].a = D_006ADFB8[D_006ADFD8[j][k]].a * work->unk14 / 100;
                    }
                }
            }
        }
    }
}

/* from ovl/sub/work/port/SUBGAMEN_PilotInfoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_PilotInfoWinInit(void)
{
    D_006C3AB0 = NULL;
}

/* from ovl/sub/work/n023/SUBGAMEN_PilotInfoWinOpen.c */
/* Opens the pilot info window for a character: registers its task and clears the work. */
void SUBGAMEN_PilotInfoWinOpen(u8 chara)
{
    PilotInfoWinWork *work;
    s32 i;

    if (D_006C3AB0 != NULL) {
        SUBGAMEN_PilotInfoWinReset();
    }
    D_006C3AB0 = SYS_RgstTask(func_00689B18, sizeof(PilotInfoWinWork), 0xFE);
    work = (PilotInfoWinWork *)D_006C3AB0->state;
    work->chara = chara;
    work->readId = -1;
    work->state = 0;
    for (i = 2; i >= 0; i--) {
        work->textures[i] = -1;
    }
    work->prim = 3;
}

/* from ovl/sub/work/n023/SUBGAMEN_PilotInfoWinChangeChara.c */
/* Switches the pilot info window to another character: drops the loaded textures and pending read, hides the prims and restarts loading. */
void SUBGAMEN_PilotInfoWinChangeChara(u8 chara)
{
    PilotInfoWinWork *work;
    s32 i;

    work = (PilotInfoWinWork *)D_006C3AB0->state;
    if (work->state != 0) {
        if (work->chara != chara) {
            for (i = 0; i < 3; i++) {
                if (work->textures[i] != -1) {
                    B3D_DelTexture(work->textures[i]);
                    work->textures[i] = -1;
                }
            }
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
                work->readId = -1;
            }
            for (i = 0; i < 3; i++) {
                B3D_Get2DDrawPrim(i + 0x2D5)->unk8 &= 0xFFFE;
            }
        }
        work->chara = chara;
        work->state = 1;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_PilotInfoWinClose.c */
void SUBGAMEN_PilotInfoWinClose(void)
{
    PilotInfoWinWork *work = (PilotInfoWinWork *)D_006C3AB0->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_PilotInfoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_PilotInfoWinIsEnd(void)
{
    return D_006C3AB0 == NULL;
}

/* from ovl/sub/work/n023/SUBGAMEN_PilotInfoWinReset.c */
/* Closes the pilot info window: cancels the pending read, frees the textures and deletes the task. */
void SUBGAMEN_PilotInfoWinReset(void)
{
    PilotInfoWinWork *work;
    s32 i;

    if (D_006C3AB0 != NULL) {
        work = (PilotInfoWinWork *)D_006C3AB0->state;
        if (work->state != 0) {
            func_0068A5C0();
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        for (i = 0; i < 3; i++) {
            if (work->textures[i] != -1) {
                B3D_DelTexture(work->textures[i]);
                work->textures[i] = -1;
            }
        }
        SYS_DelTask(D_006C3AB0);
        D_006C3AB0 = NULL;
    }
}

/* from ovl/sub/work/n023/func_006899F8.c */
/* Sets up the pilot info window's frame and its contents panel. */
void func_006899F8(void)
{
    WinDrawInitParam init;
    PilotInfoWinWork *work;

    work = (PilotInfoWinWork *)D_006C3AB0->state;
    D_006C3A70.unk0 = work->prim;
    D_006C3A70.unk4 = 0x2BD;
    D_006C3A70.unk8 = 5;
    D_006C3A70.unkC = 0x38;
    D_006C3A70.unk10 = 0xF9;
    D_006C3A70.unk14 = 0x16F;
    D_006C3A70.unk1C = 0xFF;
    D_006C3A70.unk18 = 0xFF;
    D_006C3A70.unk20 = 0x94;
    D_006C3A70.unk24 = 0;
    D_006C3A70.unk28 = 0;
    D_006C3A70.unk2C = 0;
    D_006C3A70.unk30 = 0;
    D_006C3A70.unk34 = 0;
    D_006C3A70.unk38 = D_006C3A08;
    D_006C3A70.unk3C = D_006C3A50;
    WIN_NormalDrawInit(&D_006C3A70);
    init.unk0 = work->prim;
    init.unk4 = 0x2C2;
    init.unk8 = 0xF9;
    init.unkC = 0x16F;
    init.unk10 = 0x17;
    init.unk14 = D_006A6F48;
    init.unk18 = (s32)D_006A6C88;
    init.unk1C = D_006A6CF0;
    init.unk20 = (s32)D_006A6D28;
    init.unk24 = (s32)D_006A6F08;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n024/func_00689B18.c */
/* Pilot info window task: loads the character's portrait textures, draws the frame and prints name, TP, level, exp and the five pilot parameters. */
void func_00689B18(Task *task)
{
    WinDrawParam param;
    s32 stats[5];
    PilotInfoWinWork *work;
    s32 handle;
    void *file;
    s32 slot;
    s32 i;
    s32 oldCamera;
    B3d2DDrawPrim *prim;
    s32 next;

    work = (PilotInfoWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_006899F8();
        work->state = 1;
        break;
    case 1:
        work->readId = _DISC_RegistReadFile(work->chara + 0x1F6, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 2;
        }
        break;
    case 2:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->chara + 0x1F6));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            for (i = 0; i < 3; i++) {
                work->textures[i] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(file, i), 1, 0, -1, win_texHTop + 0x4F + i);
                B3D_Get2DDrawPrim(i + 0x2D5)->unk28 = work->textures[i];
            }
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 3;
        }
        break;
    case 3:
    case 4:
        break;
    }

    slot = -1;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == work->chara) {
            slot = i;
            break;
        }
    }

    WIN_NormalDraw(&D_006C3A70);
    param.unk0 = 0x2C2;
    param.unk4 = 0x17;
    param.unk8 = 5;
    param.unkC = 0x38;
    param.unk10 = 0xF9;
    param.unk14 = 0x16F;
    param.unk18 = 0xFF;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A6CF0;
    param.unk28 = (s32)D_006A6D28;
    param.unk2C = (s32)D_006A6F08;
    param.unk38 = D_006A6F48;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A6C88;
    WIN_Draw(&param);

    if (slot != -1) {
        WINCMN_SetUVWH_NO((WinNoUvwh *)D_006A6C88, 0x2D8, slot + 1, 1);
    } else {
        prim = B3D_Get2DDrawPrim(0x2D8);
        prim->unk8 &= 0xFFFE;
    }
    if (work->textures[2] == -1) {
        for (i = 0; i < 3; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x2D5);
            prim->unk8 &= 0xFFFE;
        }
    }
    if (work->state == 4) {
        SUBGAMEN_PilotInfoWinReset();
        return;
    }

    FSF_SetDispArea(5, 0x38, 0xF9, 0x16F, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x99);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->prim);

    FSF_MoveFocus(1, 36.0f, 8.0f);
    FSF_Print("%s", &GLB_DATA->unk1880[work->chara]);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 12.0f, 39.0f);
    FSF_SetFontColor(0x78, 0xAD, 0xC9, 0xFF);
    FSF_Print("\202\163\202\157"); /* "TP" (full width) */
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x2B, 0x2D, 1);
    FSF_MoveFocus(1, 43.0f, 35.0f);
    if (slot != -1) {
        FSF_PrintNum((s16)GLB_DATA->unkB90[GLB_DATA->unkB89[slot]].unk2, 0x4000);
    } else {
        FSF_PrintNum((s16)GLB_DATA->unk1880[work->chara].unk14[0], 0x4000);
    }
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 89.0f, 35.0f);
    FSF_Print("/");
    FSF_SetRegion(0x69, 0x2D, 0);
    FSF_MoveFocus(1, 105.0f, 35.0f);
    FSF_PrintNum((s16)GLB_DATA->unk1880[work->chara].unk14[0], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);

    FSF_SetFont(0);
    FSF_MoveFocus(1, 18.0f, 72.0f);
    FSF_Print("LV.");
    FSF_SetRegion(0x33, 0x14, 1);
    FSF_MoveFocus(1, 51.0f, 72.0f);
    FSF_PrintNum(GLB_DATA->unk1880[work->chara].unkE, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 18.0f, 103.0f);
    FSF_Print("Exp");
    FSF_SetRegion(0x51, 0x38, 1);
    FSF_MoveFocus(1, 81.0f, 103.0f);
    FSF_PrintNum(GLB_DATA->unk1880[work->chara].unk10, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 18.0f, 133.0f);
    FSF_Print("Next");
    FSF_SetRegion(0x59, 0x30, 1);
    FSF_MoveFocus(1, 89.0f, 128.0f);
    if (GLB_DATA->unk1880[work->chara].unkE < 50) {
        next = glb_nextLvlExp[GLB_DATA->unk1880[work->chara].unkE + 1] - GLB_DATA->unk1880[work->chara].unk10;
    } else {
        next = 0;
    }
    FSF_PrintNum(next, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);

    ComonNaibu_GetCharaParam(work->chara, stats);
    FSF_SetFont(0);
    FSF_MoveFocus(1, 15.0f, 177.0f);
    FSF_SetFontColor(0xEF, 0xDA, 0x55, 0xFF);
    FSF_Print("Melee");
    FSF_SetFontColor(0xF9, 0x90, 0x88, 0xFF);
    FSF_SetRegion(0x64, 0x1E, 1);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 100.0f, 183.0f);
    FSF_FlagOn(0x8000);
    FSF_PrintNum(stats[0], 0x4000);
    FSF_FlagOff(0x8000);
    FSF_SetRegion(0, 0, 0);
    FSF_SetFont(0);
    FSF_MoveFocus(1, 15.0f, 211.0f);
    FSF_SetFontColor(0xEF, 0xDA, 0x55, 0xFF);
    FSF_Print("Ranged");
    FSF_SetFontColor(0xF9, 0x90, 0x88, 0xFF);
    FSF_SetRegion(0x64, 0x1E, 1);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 100.0f, 217.0f);
    FSF_FlagOn(0x8000);
    FSF_PrintNum(stats[1], 0x4000);
    FSF_FlagOff(0x8000);
    FSF_SetRegion(0, 0, 0);
    FSF_SetFont(0);
    FSF_MoveFocus(1, 15.0f, 245.0f);
    FSF_SetFontColor(0xEF, 0xDA, 0x55, 0xFF);
    FSF_Print("Reflexes");
    FSF_SetFontColor(0xF9, 0x90, 0x88, 0xFF);
    FSF_SetRegion(0x64, 0x1E, 1);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 100.0f, 251.0f);
    FSF_FlagOn(0x8000);
    FSF_PrintNum(stats[2], 0x4000);
    FSF_FlagOff(0x8000);
    FSF_SetRegion(0, 0, 0);
    FSF_SetFont(0);
    FSF_MoveFocus(1, 15.0f, 279.0f);
    FSF_SetFontColor(0xEF, 0xDA, 0x55, 0xFF);
    FSF_Print("Skill");
    FSF_SetFontColor(0xF9, 0x90, 0x88, 0xFF);
    FSF_SetRegion(0x64, 0x1E, 1);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 100.0f, 285.0f);
    FSF_FlagOn(0x8000);
    FSF_PrintNum(stats[3], 0x4000);
    FSF_FlagOff(0x8000);
    FSF_SetRegion(0, 0, 0);
    FSF_SetFont(0);
    FSF_MoveFocus(1, 15.0f, 313.0f);
    FSF_SetFontColor(0xEF, 0xDA, 0x55, 0xFF);
    FSF_Print("Mind");
    FSF_SetFontColor(0xF9, 0x90, 0x88, 0xFF);
    FSF_SetRegion(0x64, 0x1E, 1);
    FSF_SetFont(1);
    FSF_MoveFocus(1, 100.0f, 319.0f);
    FSF_FlagOn(0x8000);
    FSF_PrintNum(stats[4], 0x4000);
    FSF_FlagOff(0x8000);
    FSF_SetRegion(0, 0, 0);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n024/func_0068A5C0.c */
/* Unlinks all 2D prims of the pilot info window. */
void func_0068A5C0(void)
{
    s32 prim;

    for (prim = 0x2BD; prim < 0x2D9; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/n024/CHARFACE_LoadStart.c */
/* Starts (or restarts) loading of the character face textures: registers the loader task, cancels a pending read and resets the work. */
void CHARFACE_LoadStart(void)
{
    CharFaceWork *work;

    if (D_006A6F60 != NULL) {
        work = (CharFaceWork *)D_006A6F60->state;
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
        }
    } else {
        D_006A6F60 = SYS_RgstTask(func_0068A698, sizeof(CharFaceWork), 0xFF);
    }
    CHARFACE_DelTexture();
    work = (CharFaceWork *)D_006A6F60->state;
    work->unk4 = 0;
    work->state = 0;
    work->unk8 = -1;
    work->readId = -1;
}

/* from ovl/sub/work/port/CHARFACE_IsEndLoad.c */
/* Returns 1 when the info window task is gone. */
s32 CHARFACE_IsEndLoad(void)
{
    return D_006A6F60 == NULL;
}

/* from ovl/sub/work/n025/func_0068A698.c */
/* Task: loads the two face textures of every party slot that has a character and no texture yet. */
void func_0068A698(Task *task)
{
    CharFaceWork *work = (CharFaceWork *)task->state;
    s32 handle;
    void *file;
    s32 slot;
    u8 chara;

    switch (work->state) {
    case 0:
        slot = work->unk4;
        if (slot == 6) {
            SYS_DelTask(task);
            D_006A6F60 = NULL;
        } else if (GLB_DATA->unkB90[slot].unk0 != 0xFF && win_texHList[slot] == -1) {
            chara = GLB_DATA->unkB90[slot].unk0;
            face_charaNo[slot] = chara;
            work->unk8 = chara + 0x1EA;
            work->readId = _DISC_RegistReadFile(work->unk8, 4, 0xFFFFFFFF);
            if (work->readId != -1) {
                work->state = 1;
                work->unk4++;
            }
        } else {
            work->unk4 = slot + 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(work->unk8));
            FIFO_LockMemory(handle);
            file = FIFO_GetAddress(handle);
            win_texHList[work->unk4 - 1] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(file, 0), 1, 0, -1, win_texHTop + (work->unk4 - 1));
            win_texHList[work->unk4 + 5] = B3D_SetImageTexture(WINCMN_GetMergeFileAdr(file, 1), 1, 0, -1, win_texHTop + 5 + work->unk4);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            if (work->unk4 == 6) {
                SYS_DelTask(task);
                D_006A6F60 = NULL;
            } else {
                work->state = 0;
            }
        }
        break;
    }
}

/* from ovl/sub/work/n025/CHARFACE_DelTexture.c */
/* Frees the face textures of the party slots whose character changed and records the new character. */
void CHARFACE_DelTexture(void)
{
    s32 i;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 == 0xFF) {
            if (face_charaNo[i] != 0xFF) {
                face_charaNo[i] = 0xFF;
                if (win_texHList[i] != -1) {
                    B3D_DelTexture(win_texHList[i]);
                    B3D_DelTexture(win_texHList[i + 6]);
                    win_texHList[i] = -1;
                    win_texHList[i + 6] = -1;
                }
            }
        } else if (face_charaNo[i] != GLB_DATA->unkB90[i].unk0) {
            face_charaNo[i] = GLB_DATA->unkB90[i].unk0;
            if (win_texHList[i] != -1) {
                B3D_DelTexture(win_texHList[i]);
                B3D_DelTexture(win_texHList[i + 6]);
                win_texHList[i] = -1;
                win_texHList[i + 6] = -1;
            }
        }
    }
}

/* from ovl/sub/work/port/SUBGAMEN_CharaPanelInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_CharaPanelInit(void)
{
    D_006C3AB8 = NULL;
}

/* from ovl/sub/work/n025/SUBGAMEN_CharaPanelOpen.c */
/* Starts the party panel task and assigns the first draw prim of every front-row and back-row entry. */
void SUBGAMEN_CharaPanelOpen(void)
{
    CharaPanelWork *work;
    s32 i;

    if (D_006C3AB8 == NULL) {
        D_006C3AB8 = SYS_RgstTask(func_0068AED0, sizeof(CharaPanelWork), 0);
        work = (CharaPanelWork *)D_006C3AB8->state;
        work->state = 0;
        work->unk14 = 0;
        work->unk1 = 4;
        work->zeneiNum = WINCMN_GetZeneiNum();
        work->koeiNum = WINCMN_GetKoeiNum();
        work->unk1C = -1;
        work->unk2 = 0;
        work->unk5 = 0xFF;
        work->selChara = 0xFF;
        work->unk20 = 3;
        work->changeMode = 0;
        for (i = 0; i < work->zeneiNum; i++) {
            work->zeneiPrim[i] = 0x30A + i * 0x2D;
        }
        for (i = 0; i < work->koeiNum; i++) {
            work->koeiPrim[i] = 0x391 + i * 0x2E;
        }
    }
}

/* from ovl/sub/work/n025/SUBGAMEN_CharaPanelSelectChara.c */
/* Sets the character highlighted on the party panel (0xFF = none). */
void SUBGAMEN_CharaPanelSelectChara(s32 chara)
{
    ((CharaPanelWork *)D_006C3AB8->state)->selChara = chara;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CharaPanelSuspendON.c */
void SUBGAMEN_CharaPanelSuspendON(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->unk14 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CharaPanelSuspendOFF.c */
void SUBGAMEN_CharaPanelSuspendOFF(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->state = 1;
    work->unk14 = 0;
    work->unk1C = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CharaPanelSetChangeMode.c */
void SUBGAMEN_CharaPanelSetChangeMode(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->changeMode = 1;
}

/* from ovl/sub/work/n025/SUBGAMEN_CharaPanelResetChangeMode.c */
/* Leaves the member-swap mode of the party panel. */
void SUBGAMEN_CharaPanelResetChangeMode(void)
{
    ((CharaPanelWork *)D_006C3AB8->state)->changeMode = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CharaPanelClose.c */
void SUBGAMEN_CharaPanelClose(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    work->state = 5;
}

/* from ovl/sub/work/n025/SUBGAMEN_CharaPanelGetInfo.c */
/* Reports the result of the party panel: decided slot, selected character, and whether it is done (1) or waiting (0). */
void SUBGAMEN_CharaPanelGetInfo(s32 *info)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;

    info[0] = work->unk1C;
    info[1] = work->selChara;
    if (work->state == 4) {
        info[2] = 1;
    } else if (work->state == 3) {
        info[2] = 0;
    }
}

/* from ovl/sub/work/port/SUBGAMEN_CharaPanelIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_CharaPanelIsEnd(void)
{
    return D_006C3AB8 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_CharaPanelReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_CharaPanelReset(void)
{
    if (D_006C3AB8 != NULL) {
        if (((InfowWork *)D_006C3AB8->state)->state != 0) {
            func_0068C130();
        }
        SYS_DelTask(D_006C3AB8);
        D_006C3AB8 = NULL;
    }
}

/* from ovl/sub/work/n025/SUBGAMEN_CharaPanelDrawInit.c */
/* Creates the draw prims of one party panel entry (type 0 = front row, 1 = back row) and sets its number and face texture. */
void SUBGAMEN_CharaPanelDrawInit(s32 unused, u16 prim, u8 type, u8 no)
{
    u8 *tbl14[2] = { D_006A7428, D_006A7790 };
    u8 *tbl1C[2] = { D_006A7108, D_006A7458 };
    u8 *tbl20[2] = { D_006A73A8, D_006A76F8 };
    u8 *tbl24[2] = { D_006A7178, D_006A74C8 };
    u8 *tbl28[2] = { D_006A7408, D_006A7770 };
    s32 primNum[2] = { 0x2D, 0x2E };
    s16 width[2] = { 0x185, 0x185 };
    s16 height[2] = { 0x4E, 0x3E };
    WinDrawInitParam init;
    B3d2DDrawPrim *face;
    u8 chara;

    init.unk0 = 3;
    init.unk4 = prim;
    init.unk8 = width[type];
    init.unkC = height[type];
    init.unk10 = primNum[type];
    init.unk14 = tbl14[type];
    init.unk18 = (s32)D_006A6F68;
    init.unk1C = tbl1C[type];
    init.unk20 = (s32)tbl20[type];
    init.unk24 = (s32)tbl24[type];
    init.unk28 = (s32)tbl28[type];
    WIN_DrawInit(&init);
    if (type == 0) {
        WINCMN_SetUVWH_NO(&D_006A6F68[14], prim + 0xB, no + 1, 1);
        face = B3D_Get2DDrawPrim(prim + 0x25);
    } else {
        WINCMN_SetUVWH_NO(&D_006A6F68[14], prim + 0xC, no + 1, 1);
        face = B3D_Get2DDrawPrim(prim + 0x26);
    }
    chara = GLB_DATA->unkB89[no];
    if ((s16)GLB_DATA->unkB90[chara].unk4 != 0) {
        face->unk28 = win_texHList[chara];
    } else {
        face->unk28 = win_texHList[chara + 6];
    }
}

/* from ovl/sub/work/n025/SUBGAMEN_CharaPanelDrawDataUnlink.c */
/* Unlinks the draw prims of one party panel entry (type 0 = front row, 1 = back row). */
void SUBGAMEN_CharaPanelDrawDataUnlink(u16 prim, u8 type)
{
    s32 primNum[2] = { 0x2D, 0x2E };
    s32 i;

    for (i = 0; i < primNum[type]; i++) {
        B3D_UnLink2DDrawPrim(prim);
        prim++;
    }
}

/* from ovl/sub/work/n026/func_0068AED0.c */
/* Party panel task: member selection and the two-step member swap, then draws every front-row and back-row entry (pilot and MS name, HP/TP numbers, level, exp to the next level). */
void func_0068AED0(Task *task)
{
    WinDrawParam param;
    s32 msParam[8];
    CharaPanelWork *work;
    s32 i;
    s32 total;
    s32 bright;
    s32 color;
    s32 oldCamera;
    s32 prim;
    u8 old;
    B3d2DDrawPrim *p;
    B3d2DDrawPrim *primA;
    B3d2DDrawPrim *primB;
    s32 tmp;

    work = (CharaPanelWork *)task->state;
    switch (work->state) {
    case 0:
        for (i = 0; i < work->zeneiNum; i++) {
            SUBGAMEN_CharaPanelDrawInit(work->unk20, work->zeneiPrim[i], 0, i);
        }
        for (i = 0; i < work->koeiNum; i++) {
            SUBGAMEN_CharaPanelDrawInit(work->unk20, work->koeiPrim[i], 1, i + 3);
        }
        work->state = 1;
        break;
    case 1:
        if (work->changeMode != 0) {
            work->state = 3;
        }
        if (work->selChara != 0xFF) {
            total = work->zeneiNum + work->koeiNum;
            if (sys_padRepeat[0] & 0x1000) {
                if (work->selChara != 0 || (sys_padTrig[0] & 0x1000)) {
                    old = work->selChara;
                    work->selChara = (old + total - 1) % total;
                    if (old != work->selChara) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->selChara != total - 1 || (sys_padTrig[0] & 0x4000)) {
                    old = work->selChara;
                    work->selChara = (old + 1) % total;
                    if (work->selChara != old) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            }
            if (sys_padTrig[0] & 0x20) {
                work->unk1C = 2;
                work->state = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->unk1C = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 3:
        if (work->selChara != 0xFF) {
            total = work->zeneiNum + work->koeiNum;
            if (sys_padRepeat[0] & 0x1000) {
                if (work->selChara != 0 || (sys_padTrig[0] & 0x1000)) {
                    old = work->selChara;
                    work->selChara = (old + total - 1) % total;
                    if (old != work->selChara) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->selChara != total - 1 || (sys_padTrig[0] & 0x4000)) {
                    old = work->selChara;
                    work->selChara = (old + 1) % total;
                    if (work->selChara != old) {
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padTrig[0] & 0x20) {
                work->unk1C = 2;
                work->state = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->unk5 = work->selChara;
                work->selChara = (work->selChara + 1) % total;
                work->state = 4;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 4:
        total = work->zeneiNum + work->koeiNum;
        if (sys_padRepeat[0] & 0x1000) {
            old = work->selChara;
            work->selChara = (old + total - 1) % total;
            if (work->selChara == work->unk5) {
                work->selChara = (work->selChara + total - 1) % total;
            }
            if (!(sys_padTrig[0] & 0x1000)) {
                if (old < work->selChara) {
                    work->selChara = old;
                }
            }
            if (old != work->selChara) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            old = work->selChara;
            work->selChara = (old + 1) % total;
            if (work->selChara == work->unk5) {
                work->selChara = (work->selChara + 1) % total;
            }
            if (!(sys_padTrig[0] & 0x4000)) {
                if (work->selChara < old) {
                    work->selChara = old;
                }
            }
            if (old != work->selChara) {
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 0x20) {
            work->selChara = work->unk5;
            work->unk5 = 0xFF;
            work->state = 3;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            tmp = GLB_DATA->unkB89[work->selChara];
            GLB_DATA->unkB89[work->selChara] = GLB_DATA->unkB89[work->unk5];
            GLB_DATA->unkB89[work->unk5] = tmp;
            if (work->selChara < 3) {
                primA = B3D_Get2DDrawPrim(work->zeneiPrim[work->selChara] + 0x25);
            } else {
                primA = B3D_Get2DDrawPrim(work->koeiPrim[work->selChara - 3] + 0x26);
            }
            if (work->unk5 < 3) {
                primB = B3D_Get2DDrawPrim(work->zeneiPrim[work->unk5] + 0x25);
            } else {
                primB = B3D_Get2DDrawPrim(work->koeiPrim[work->unk5 - 3] + 0x26);
            }
            tmp = primA->unk28;
            primA->unk28 = primB->unk28;
            primB->unk28 = tmp;
            work->unk5 = 0xFF;
            work->state = 3;
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 5:
        SUBGAMEN_CharaPanelReset();
        return;
    }

    if (work->unk14 == 1) {
        if (work->unk1 > 0) {
            work->unk1--;
        }
        work->unk2 = 0x20;
    } else {
        if (work->unk1 < 4) {
            work->unk1++;
        }
        work->unk2 = (work->unk2 + 1) % 64;
    }
    bright = work->unk1 * 127 / 4 + 0x80;

    for (i = 0; i < work->zeneiNum; i++) {
        if (Naibu_MsJyotaiChk(i, 6) == 1) {
            color = bright * 4 / 10;
        } else {
            color = work->unk5 != i ? bright : 0x80;
        }
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0, msParam, 0);
        param.unk0 = work->zeneiPrim[i];
        param.unk4 = 0x2D;
        param.unk8 = 0x76;
        param.unkC = i * 0x48 + 0x2F;
        param.unk10 = 0x185;
        param.unk14 = 0x4E;
        param.unk18 = color;
        param.unk1C = 0xFF;
        param.unk20 = 0x8A;
        param.unk24 = D_006A7108;
        param.unk28 = (s32)D_006A73A8;
        param.unk2C = (s32)D_006A7178;
        param.unk30 = (s32)D_006A7408;
        param.unk34 = (s32)D_006A6F68;
        param.unk38 = D_006A7428;
        WIN_Draw(&param);
        FSF_SetDispArea(0x76, i * 0x48 + 0x2F, 0x185, 0x4E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFontColor(color, color, color, 0xFF);
        FSF_SetFont(0);
        oldCamera = FSF_ChangeCamera(work->unk20);
        FSF_FlagOn(0x400);
        FSF_MoveFocus(1, 90.0f, 40.0f);
        FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_FlagOff(0x400);
        FSF_SetDispArea(0x76, i * 0x48 + 0x2F, 0x185, 0x4E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFont(1);
        FSF_SetFontColor(color, color, color, 0xFF);
        FSF_MoveFocus(1, 90.0f, 12.0f);
        FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_MoveFocus(1, 297.0f, 12.0f);
        FSF_Print("EN");
        FSF_FlagOn(0x8000);
        FSF_MoveFocus(1, 339.0f, 12.0f);
        FSF_SetRegion(0x153, 0x1E, 1);
        FSF_Print("%d", msParam[2]);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0xD, msParam[0], 4);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->zeneiPrim[i] + 0x12, msParam[1], 4);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x17, (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk2, 3);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->zeneiPrim[i] + 0x1B, (s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk14[0], 3);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x27, GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE, 2);
        if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE != 50) {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x1F, glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE + 1] - GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk10, 6);
        } else {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->zeneiPrim[i] + 0x1F, 0, 6);
        }
        func_0068BED8(i, work->zeneiPrim[i]);
        WIN_CursorAnim(work->zeneiPrim[i] + 0xA, D_006A73E4, work->unk2, bright);
        FSF_ChangeCamera(oldCamera);
        if (work->selChara != i) {
            prim = work->zeneiPrim[i];
            p = B3D_Get2DDrawPrim(prim + 0x2C);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0x2B);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0xA);
            p->unk8 &= ~1;
        }
    }

    for (i = 0; i < work->koeiNum; i++) {
        if (Naibu_MsJyotaiChk(i + 3, 6) == 1) {
            color = bright * 4 / 10;
        } else {
            color = work->unk5 != i + 3 ? bright : 0x80;
        }
        param.unk0 = work->koeiPrim[i];
        param.unk4 = 0x2E;
        param.unk8 = 0x76;
        param.unkC = i * 0x38 + 0x107;
        param.unk10 = 0x185;
        param.unk14 = 0x3E;
        param.unk18 = color;
        param.unk1C = 0xFF;
        param.unk20 = 0x8A;
        param.unk24 = D_006A7458;
        param.unk28 = (s32)D_006A76F8;
        param.unk2C = (s32)D_006A74C8;
        param.unk30 = (s32)D_006A7770;
        param.unk34 = (s32)D_006A6F68;
        param.unk38 = D_006A7790;
        WIN_Draw(&param);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0, msParam, 0);
        FSF_SetDispArea(0x76, i * 0x38 + 0x107, 0x185, 0x3E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFont(0);
        FSF_SetFontColor(color, color, color, 0xFF);
        oldCamera = FSF_ChangeCamera(work->unk20);
        FSF_FlagOn(0x400);
        FSF_MoveFocus(1, 90.0f, 33.0f);
        FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0]);
        FSF_FlagOff(0x400);
        FSF_SetDispArea(0x76, i * 0x38 + 0x107, 0x185, 0x3E, 0);
        FSF_SetCanning(-1);
        FSF_SetPriority(0x8F);
        FSF_SetFont(1);
        FSF_SetFontColor(color, color, color, 0xFF);
        FSF_MoveFocus(1, 90.0f, 12.0f);
        FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0]);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0xE, msParam[0], 4);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->koeiPrim[i] + 0x13, msParam[1], 4);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x18, (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk2, 3);
        WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], work->koeiPrim[i] + 0x1C, (s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unk14[0], 3);
        WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x28, GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unkE, 2);
        if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unkE != 50) {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x20, glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unkE + 1] - GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i + 3]].unk0].unk10, 6);
        } else {
            WINCMN_SetUVWH_NO(&D_006A6F68[14], work->koeiPrim[i] + 0x20, 0, 6);
        }
        func_0068BED8(i + 3, work->koeiPrim[i]);
        WIN_CursorAnim(work->koeiPrim[i] + 0xB, D_006A7752, work->unk2, bright);
        FSF_ChangeCamera(oldCamera);
        if (work->selChara - 3 != i) {
            prim = work->koeiPrim[i];
            p = B3D_Get2DDrawPrim(prim + 0x2D);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0x2C);
            p->unk8 &= ~1;
            p = B3D_Get2DDrawPrim(prim + 0xB);
            p->unk8 &= ~1;
        }
    }
}

/* from ovl/sub/work/n027/func_0068BED8.c */
/* Sets the two status icons of a party panel entry from the member's MS and pilot status ailments. */
void func_0068BED8(u8 no, s32 prim)
{
    s8 msJyotai[6];
    s8 charJyotai[6];
    s32 iconPrim[2];
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;

    if (no < 3) {
        iconPrim[0] = prim + 0x29;
        iconPrim[1] = prim + 0x2A;
    } else {
        iconPrim[0] = prim + 0x2A;
        iconPrim[1] = prim + 0x2B;
    }
    if (Naibu_GetMsJyotaiIjyo(no, msJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::MS JYOTAI OVER");
    }
    if (Naibu_GetCharJyotaiIjyo(no, charJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::CHARA JYOTAI OVER");
    }
    if (msJyotai[0] != 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        p->unk8 &= ~1;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] == 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] != 0 && charJyotai[0] != -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p->unk8 &= ~1;
    }
}

/* from ovl/sub/work/n027/func_0068C130.c */
/* Unlinks the draw prims of every front-row and back-row entry of the party panel. */
void func_0068C130(void)
{
    CharaPanelWork *work = (CharaPanelWork *)D_006C3AB8->state;
    s32 i;

    for (i = 0; i < work->zeneiNum; i++) {
        SUBGAMEN_CharaPanelDrawDataUnlink(work->zeneiPrim[i], 0);
    }
    for (i = 0; i < work->koeiNum; i++) {
        SUBGAMEN_CharaPanelDrawDataUnlink(work->koeiPrim[i], 1);
    }
}

/* from ovl/sub/work/n027/SUBGAMEN_CharaPanelDrawZenei.c */
/* Draws one front-row party panel entry (name, MS, EN, HP/TP, level, exp, status icons) at the given place, without the cursor. */
void SUBGAMEN_CharaPanelDrawZenei(CharaPanelZeneiArg *arg)
{
    WinDrawParam param;
    s8 charJyotai[6];
    s8 msJyotai[6];
    s32 iconPrim[2];
    s32 msParam[8];
    B3d2DDrawPrim *p;
    WinNoUvwh *uv;
    s32 oldCamera;
    s32 prim;
    u8 no;

    param.unk0 = arg->prim;
    param.unk4 = 0x2D;
    param.unk8 = arg->x;
    param.unkC = arg->y;
    param.unk10 = 0x185;
    param.unk14 = 0x4E;
    param.unk18 = arg->color;
    param.unk1C = arg->alpha;
    param.unk20 = arg->priority;
    param.unk24 = D_006A7108;
    param.unk28 = (s32)D_006A73A8;
    param.unk2C = (s32)D_006A7178;
    param.unk30 = (s32)D_006A7408;
    param.unk34 = (s32)D_006A6F68;
    param.unk38 = D_006A7428;
    WIN_Draw(&param);
    no = arg->no;
    ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0, msParam, 0);
    FSF_SetDispArea(arg->x, arg->y, 0x185, 0x4E, 0);
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    FSF_SetPriority(arg->priority + 5);
    FSF_SetFontColor(arg->color, arg->color, arg->color, 0xFF);
    oldCamera = FSF_ChangeCamera(arg->camera);
    FSF_FlagOn(0x400);
    FSF_MoveFocus(1, 88.0f, 40.0f);
    FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0]);
    FSF_FlagOff(0x400);
    FSF_SetDispArea(arg->x, arg->y, 0x185, 0x4E, 0);
    FSF_SetPriority(arg->priority + 5);
    FSF_SetFont(1);
    FSF_SetFontColor(arg->color, arg->color, arg->color, 0xFF);
    FSF_MoveFocus(1, 88.0f, 12.0f);
    FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0]);
    FSF_MoveFocus(1, 297.0f, 12.0f);
    FSF_Print("EN");
    FSF_FlagOn(0x8000);
    FSF_SetRegion(0x153, 0x1E, 1);
    FSF_MoveFocus(1, 339.0f, 12.0f);
    FSF_PrintNum(msParam[2], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
    WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0xD, msParam[0], 4);
    WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], arg->prim + 0x12, msParam[1], 4);
    WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x17, (s16)GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk2, 3);
    WINCMN_SetUVWH_NO_LeftShift(&D_006A6F68[14], arg->prim + 0x1B, (s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk14[0], 3);
    WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x27, GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unkE, 2);
    if (GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unkE != 50) {
        WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x1F, glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unkE + 1] - GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[no]].unk0].unk10, 6);
    } else {
        WINCMN_SetUVWH_NO(&D_006A6F68[14], arg->prim + 0x1F, 0, 6);
    }
    if (Naibu_GetMsJyotaiIjyo(no, msJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::MS JYOTAI OVER");
    }
    if (Naibu_GetCharJyotaiIjyo(no, charJyotai) >= 2) {
        PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::CHARA JYOTAI OVER");
    }
    iconPrim[0] = arg->prim + 0x29;
    iconPrim[1] = arg->prim + 0x2A;
    if (msJyotai[0] != 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        p->unk8 &= ~1;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] == 0 && charJyotai[0] == -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else if (msJyotai[0] != 0 && charJyotai[0] != -1) {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        p->unk8 &= ~1;
    } else {
        p = B3D_Get2DDrawPrim(iconPrim[0]);
        uv = &D_006A6F68[38];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p = B3D_Get2DDrawPrim(iconPrim[1]);
        uv = &D_006A6F68[charJyotai[0] + 29];
        p->unk28 = win_texHList[uv->tex];
        p->unk2A = uv->u;
        p->unk2C = uv->v;
        p->unk2E = uv->w;
        p->unk30 = uv->h;
        p->unk8 &= ~1;
    }
    prim = arg->prim;
    p = B3D_Get2DDrawPrim(prim + 0x2C);
    p->unk8 &= ~1;
    p = B3D_Get2DDrawPrim(prim + 0x2B);
    p->unk8 &= ~1;
    B3D_Get2DDrawPrim(prim + 0xA)->unk8 &= ~1;
}

/* from ovl/sub/work/n027/SUBGAMEN_CmdPanelInit.c */
/* Resets the command panel: no task, cursor memory not initialised, six commands. */
void SUBGAMEN_CmdPanelInit(void)
{
    D_006C3ABC = NULL;
    D_006C3AC0 = 0;
    D_006C3AC1 = 6;
}

/* from ovl/sub/work/n027/SUBGAMEN_CmdPanelOpen.c */
/* Starts the command panel task (or reopens the existing one) with the given command selected and works out which commands are usable. */
void SUBGAMEN_CmdPanelOpen(s32 selCmd)
{
    CmdPanelWork *work;
    s32 i;
    s32 extraChk;

    if (D_006C3ABC != NULL) {
        work = (CmdPanelWork *)D_006C3ABC->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    D_006C3ABC = SYS_RgstTask(func_0068CB08, sizeof(CmdPanelWork), 0);
    if (D_006C3ABC == NULL) {
        PS2_SysError2("SUBGAMEN_CMDPANLEOPEN::RGST TASK FAILED\n");
    }
    work = (CmdPanelWork *)D_006C3ABC->state;
    work->state = 0;
    work->unk1C = 0;
    work->unk2 = 0;
    work->unk1 = 4;
    work->result = -1;
    if (Naibu_GetItemKosu(0x3A6) > 0) {
        D_006C3AC1 = 7;
        extraChk = 0;
    } else {
        extraChk = -1;
    }
    work->cmdChk[0] = SubWinNaibu_ItemCmdChk();
    work->cmdChk[1] = SubWinNaibu_TechCmdChk();
    work->cmdChk[2] = SubWinNaibu_SobiCmdChk();
    work->cmdChk[3] = 0;
    work->cmdChk[4] = SubWinNaibu_ChangeCmdChk();
    work->cmdChk[6] = extraChk;
    work->selCmd = selCmd;
    work->camera = 3;
    work->cmdChk[5] = 0;
    if (D_006C3AC0 == 0) {
        for (i = 0; i < D_006C3AC1; i++) {
            work->unkC[i] = D_006C3AC1 - i;
        }
    } else {
        for (i = 0; i < D_006C3AC1; i++) {
            work->unkC[i] = 7;
        }
    }
    D_006C3AC0 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CmdPanelSuspendON.c */
void SUBGAMEN_CmdPanelSuspendON(void)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    work->unk1C = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CmdPanelSuspendOFF.c */
void SUBGAMEN_CmdPanelSuspendOFF(void)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    work->state = 1;
    work->unk1C = 0;
    work->result = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_CmdPanelClose.c */
void SUBGAMEN_CmdPanelClose(void)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    work->state = 4;
}

/* from ovl/sub/work/n027/SUBGAMEN_CmdPanelGetInfo.c */
/* Reports the result of the command panel: decision (-1 while open) and the selected command. */
void SUBGAMEN_CmdPanelGetInfo(s32 *info)
{
    CmdPanelWork *work = (CmdPanelWork *)D_006C3ABC->state;

    info[0] = work->result;
    info[1] = work->selCmd;
}

/* from ovl/sub/work/port/SUBGAMEN_CmdPanelIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_CmdPanelIsEnd(void)
{
    return D_006C3ABC == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_CmdPanelReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_CmdPanelReset(void)
{
    if (D_006C3ABC != NULL) {
        if (((InfowWork *)D_006C3ABC->state)->state != 0) {
            func_0068D258();
        }
        SYS_DelTask(D_006C3ABC);
        D_006C3ABC = NULL;
    }
}

/* from ovl/sub/work/n028/func_0068CB08.c */
/* Command panel task: moves the cursor, handles decide/cancel, slides the command plates in and draws the panel, the command names and the blinking cursor. */
void func_0068CB08(Task *task)
{
    WinDrawInitParam init;
    WinDrawParam param;
    s16 slideX[8] = { -104, -76, -53, -33, -19, -8, -2, 0 };
    CmdPanelWork *work;
    s32 alpha;
    s32 i;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    f32 x;
    f32 xr;
    u8 *color;

    work = (CmdPanelWork *)task->state;
    switch (work->state) {
    case 0:
        init.unk0 = work->camera;
        init.unk4 = 0x2E9;
        init.unk8 = 0x6B;
        init.unkC = 0x101;
        init.unk10 = 0xF;
        init.unk14 = D_006A79F0;
        init.unk18 = (s32)D_006A7888;
        init.unk1C = D_006A7898;
        init.unk20 = 0;
        init.unk24 = 0;
        init.unk28 = (s32)D_006A7928;
        WIN_DrawInit(&init);
        work->state = 1;
        break;
    case 1:
        if (work->unk1C != 0) {
            work->state = 2;
        }
        if (sys_padRepeat[0] & 0x1000) {
            if (work->selCmd != 0 || (sys_padTrig[0] & 0x1000)) {
                work->selCmd = (work->selCmd + D_006C3AC1 - 1) % D_006C3AC1;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->selCmd != D_006C3AC1 - 1 || (sys_padTrig[0] & 0x4000)) {
                work->selCmd = (work->selCmd + 1) % D_006C3AC1;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 0x20) {
            work->state = work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->cmdChk[work->selCmd] == 0) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_CmdPanelReset();
        return;
    }
    if (work->unk1C == 1) {
        if (work->unk1 > 0) {
            work->unk1--;
        }
        work->unk2 = 0x20;
    } else {
        if (work->unk1 < 4) {
            work->unk1++;
        }
        work->unk2 = (work->unk2 + 1) % 64;
    }
    alpha = work->unk1 * 0x7F / 4 + 0x80;
    param.unk0 = 0x2E9;
    param.unk4 = (D_006C3AC1 == 7) ? 0xF : 0xD;
    param.unk8 = 8;
    param.unkC = 0x3E;
    param.unk10 = 0x6B;
    param.unk14 = 0x101;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x8A;
    param.unk24 = D_006A7898;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = (s32)D_006A7928;
    param.unk38 = D_006A79F0;
    param.unk34 = (s32)D_006A7888;
    WIN_Draw(&param);
    for (i = 0; i < D_006C3AC1; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x2EA);
        prim->unk32 = -(slideX[work->unkC[i]] + -0x32);
        quad = (B3d2DDrawQuad *)B3D_Get2DDrawPrim(i + 0x2F0);
        x = slideX[work->unkC[i]] + 8;
        xr = x + 104.0f;
        quad->x[0] = x;
        quad->x[3] = x;
        quad->x[1] = xr;
        quad->x[2] = xr;
    }
    FSF_SetDispArea(8, 0x3E, 0x6B, 0x101, 0);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x8C);
    FSF_SetFont(0);
    FSF_FlagOn(0x400);
    FSF_ChangeCamera(work->camera);
    for (i = 0; i < D_006C3AC1; i++) {
        if (work->cmdChk[i] == 0) {
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        } else {
            FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
        }
        FSF_MoveFocus(1, slideX[work->unkC[i]] + 8, i * 0x20 + 1);
        FSF_Print("%s", D_006A7A00[i]);
    }
    FSF_FlagOff(0x400);
    FSF_ChangeCamera(work->camera);
    prim = B3D_Get2DDrawPrim(0x2E9);
    color = D_006A7898;
    if (work->unk2 < 0x20) {
        prim->color.r = color[0] * work->unk2 / 32 * alpha / 255;
        prim->color.g = color[1] * work->unk2 / 32 * alpha / 255;
        prim->color.b = color[2] * work->unk2 / 32 * alpha / 255;
    } else {
        prim->color.r = color[0] * (0x40 - work->unk2) / 32 * alpha / 255;
        prim->color.g = color[1] * (0x40 - work->unk2) / 32 * alpha / 255;
        prim->color.b = color[2] * (0x40 - work->unk2) / 32 * alpha / 255;
    }
    prim->unk32 = -(slideX[work->unkC[work->selCmd]] + -0x35);
    prim->unk34 = -(work->selCmd * 0x20 + -0x80);
    for (i = 0; i < D_006C3AC1; i++) {
        if (work->unkC[i] < 7) {
            work->unkC[i]++;
        }
    }
}

/* from ovl/sub/work/n028/func_0068D258.c */
/* Unlinks the command panel's 2D draw primitives (0x2E9-0x2F7). */
void func_0068D258(void)
{
    s32 prim;

    for (prim = 0x2E9; prim < 0x2F8; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/port/INFOW_Init.c */
/* Clears the info window task pointer. */
void INFOW_Init(void)
{
    D_006C3EC8 = NULL;
}

/* from ovl/sub/work/port/INFOW_Open.c */
/* Opens the info window with message msgNo (or just changes the message when it is already open). */
void INFOW_Open(s32 msgNo, s32 *args)
{
    InfowWork *work;
    Task *task;

    if (D_006C3EC8 != NULL) {
        work = (InfowWork *)D_006C3EC8->state;
        INFOW_ChangeMessage(msgNo, args);
        work->state = 1;
    } else {
        task = SYS_RgstTask(func_0068DBF8, 0x20, 0xFE);
        work = (InfowWork *)task->state;
        D_006C3EC8 = task;
        work->state = 0;
        work->suspend = 0;
        work->fade = 0;
        work->slide = 4;
        work->msgNo = -1;
        work->camera = 3;
        INFOW_ChangeMessage(msgNo, args);
        func_0068DB80();
    }
}

/* from ovl/sub/work/port/INFOW_SetDamageMessage.c */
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

    work = (InfowWork *)D_006C3EC8->state;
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
    strcpy(D_006C3AC8[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&size[0], NULL, NULL, D_006C3AC8[0]);
    if (size[0] + 16.0f > 496.0f) {
        work->wait = 60;
        len = strlen(D_006C3AC8[0]);
        for (j = 11; j >= 0; j--) {
            D_006C3AC8[0][len++] = ' ';
        }
        D_006C3AC8[0][len] = 0;
        FSF_CalDispSize(&size[0], NULL, NULL, D_006C3AC8[0]);
        strcpy(D_006C3AC8[1], D_006C3AC8[0]);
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

/* from ovl/sub/work/port/INFOW_ChangeMessage.c */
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

    work = (InfowWork *)D_006C3EC8->state;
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
                    strncpy(buf + len, D_006A7AC0[*args], strlen(D_006A7AC0[*args]));
                    len += strlen(D_006A7AC0[*args++]);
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
    strcpy(D_006C3AC8[0], buf);
    FSF_SetDispArea(0, 0xB, 0x200, 0x22, 0);
    FSF_SetFont(0);
    FSF_CalDispSize(&width, NULL, NULL, D_006C3AC8[0]);
    if (width + 16.0f > 496.0f) {
        work->wait = 60;
        pos = strlen(D_006C3AC8[0]);
        for (i = 11; i >= 0; i--) {
            D_006C3AC8[0][pos++] = ' ';
        }
        D_006C3AC8[0][pos] = 0;
        FSF_CalDispSize(&width, NULL, NULL, D_006C3AC8[0]);
        strcpy(D_006C3AC8[1], D_006C3AC8[0]);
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

/* from ovl/sub/work/port/INFOW_SuspendON.c */
/* Makes the info window slide away while something else is shown. */
void INFOW_SuspendON(void)
{
    ((InfowWork *)D_006C3EC8->state)->suspend = 1;
}

/* from ovl/sub/work/port/INFOW_SuspendOFF.c */
/* Lets the info window slide back in. */
void INFOW_SuspendOFF(void)
{
    ((InfowWork *)D_006C3EC8->state)->suspend = 0;
}

/* from ovl/sub/work/recovered/INFOW_Close.c */
void INFOW_Close(void)
{
    InfowWork *work = (InfowWork *)D_006C3EC8->state;

    work->state = 2;
}

/* from ovl/sub/work/port/INFOW_IsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 INFOW_IsEnd(void)
{
    return D_006C3EC8 == NULL;
}

/* from ovl/sub/work/port/INFOW_Reset.c */
/* Removes the info window task and its draw prims. */
void INFOW_Reset(void)
{
    if (D_006C3EC8 != NULL) {
        if (((InfowWork *)D_006C3EC8->state)->state != 0) {
            func_0068DF60();
        }
        SYS_DelTask(D_006C3EC8);
        D_006C3EC8 = NULL;
    }
}

/* from ovl/sub/work/port/func_0068DB80.c */
/* Creates the draw prims of the info window frame. */
void func_0068DB80(void)
{
    WinDrawInitParam param;

    param.unk0 = ((InfowWork *)D_006C3EC8->state)->camera;
    param.unk4 = 0x262;
    param.unk8 = 0x200;
    param.unkC = 0x22;
    param.unk10 = 5;
    param.unk14 = D_006A7AB8;
    param.unk18 = 0;
    param.unk1C = NULL;
    param.unk20 = (s32)D_006A7A20;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}

/* from ovl/sub/work/port/func_0068DBF8.c */
/* Info window task: runs the open/close fade and the suspend slide, then draws. */
void func_0068DBF8(Task *task)
{
    InfowWork *work = (InfowWork *)D_006C3EC8->state;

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
        func_0068DCD8(work);
    }
}

/* from ovl/sub/work/port/func_0068DCD8.c */
/* Draws the info window frame and its (scrolling) message. */
void func_0068DCD8(InfowWork *work)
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
    param.unk28 = (s32)D_006A7A20;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A7AB8;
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
                    FSF_Print("%s", D_006C3AC8[i]);
                }
            }
        } else {
            FSF_SetRegion(0, 0x200, 2);
            FSF_MoveFocus(1, 0.0f, 6.0f);
            FSF_PrintRegion("%s", D_006C3AC8[0]);
            FSF_SetRegion(0, 0, 0);
        }
        FSF_ChangeCamera(oldCamera);
    }
}

/* from ovl/sub/work/port/func_0068DF60.c */
/* Unlinks the five 2D draw prims of the info window frame. */
void func_0068DF60(void)
{
    s32 id;

    for (id = 0x262; id < 0x267; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_ItemSortWinInit(void)
{
    D_006C3F78 = NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinOpen.c */
/* Opens the item sort window: re-opens the existing task or registers a new one and resets its work. */
void SUBGAMEN_ItemSortWinOpen(void)
{
    ItemSortWinWork *work;

    if (D_006C3F78 != NULL) {
        work = (ItemSortWinWork *)D_006C3F78->state;
        work->state = 2;
        work->result = -1;
        return;
    }
    D_006C3F78 = SYS_RgstTask(func_0068E248, sizeof(ItemSortWinWork), 0x9E);
    if (D_006C3F78 == NULL) {
        PS2_SysError2("SUBGAMEN_ITEMSORTWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (ItemSortWinWork *)D_006C3F78->state;
    work->state = 0;
    work->closing = 0;
    work->cursorAnim = 0;
    work->pad.unk6 = 0;
    work->pad.unk4 = 0;
    work->pad.cursor = 0;
    work->pad.unk8 = 0;
    work->fade = 4;
    work->result = -1;
    work->pad.unk0 = 9;
    work->pad.unk2 = 9;
    work->camera = 3;
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinSuspendON.c */
/* Suspends the item sort window (sets the flag at 0x10, named closing in the shared struct). */
void SUBGAMEN_ItemSortWinSuspendON(void)
{
    ((ItemSortWinWork *)D_006C3F78->state)->closing = 1;
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinSuspendOFF.c */
/* Resumes the item sort window and clears its result. */
void SUBGAMEN_ItemSortWinSuspendOFF(void)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_006C3F78->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_ItemSortWinClose.c */
void SUBGAMEN_ItemSortWinClose(void)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_006C3F78->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinGetInfo.c */
/* Returns the result of the item sort window and the selected entry (pad.unk6 + pad.cursor). */
void SUBGAMEN_ItemSortWinGetInfo(s32 *info)
{
    ItemSortWinWork *work = (ItemSortWinWork *)D_006C3F78->state;

    info[0] = work->result;
    info[1] = work->pad.unk6 + work->pad.cursor;
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_ItemSortWinIsEnd(void)
{
    return D_006C3F78 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_ItemSortWinReset(void)
{
    if (D_006C3F78 != NULL) {
        if (((InfowWork *)D_006C3F78->state)->state != 0) {
            func_0068ED68();
        }
        SYS_DelTask(D_006C3F78);
        D_006C3F78 = NULL;
    }
}

/* from ovl/sub/work/port/func_0068E138.c */
/* Creates the frame and the inner panel of the item sort window. */
void func_0068E138(void)
{
    WinDrawInitParam init;
    ItemSortWinWork *work;

    work = (ItemSortWinWork *)D_006C3F78->state;
    D_006C3F38.unk0 = work->camera;
    D_006C3F38.unk4 = 0x53A;
    D_006C3F38.unk8 = 0xE;
    D_006C3F38.unkC = 0x3E;
    D_006C3F38.unk10 = 0xED;
    D_006C3F38.unk14 = 0xE9;
    D_006C3F38.unk1C = 0xFF;
    D_006C3F38.unk18 = 0xFF;
    D_006C3F38.unk20 = 0x9E;
    D_006C3F38.unk24 = 0;
    D_006C3F38.unk28 = 0;
    D_006C3F38.unk2C = 9;
    D_006C3F38.unk30 = 9;
    D_006C3F38.unk34 = 0;
    D_006C3F38.unk38 = D_006C3ED0;
    D_006C3F38.unk3C = D_006C3F18;
    WIN_NormalDrawInit(&D_006C3F38);
    init.unk0 = work->camera;
    init.unk4 = 0x53F;
    init.unk8 = 0xED;
    init.unkC = 0xE9;
    init.unk10 = 1;
    init.unk14 = D_006A7B08;
    init.unk18 = 0;
    init.unk1C = 0;
    init.unk20 = (s32)D_006A7AE8;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/port/func_0068E248.c */
/* Task of the item sort window: handles the menu input, fades the window in/out and draws the nine sort modes. */
void func_0068E248(Task *task)
{
    WinCursorParam cursor;
    WinDrawParam param;
    ItemSortWinWork *work;
    s32 ret;
    s32 alpha;
    s32 prevCamera;
    s32 i;
    s32 y;

    work = (ItemSortWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_0068E138();
        work->state = 1;
        break;
    case 1:
        ret = WIN_PadNyuryoku1(&work->pad);
        if (ret == 2) {
            work->result = 2;
            work->state = 2;
            SNDDRV_StartSound(0xFE);
        } else if (ret == 1) {
            work->result = 1;
            work->state = 2;
            SUBGAMEN_ItemSortWinSort(work->pad.cursor);
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_ItemSortWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_006C3F38.unk18 = alpha;
    WIN_NormalDraw(&D_006C3F38);
    param.unk0 = 0x53F;
    param.unk4 = 1;
    param.unk8 = 0xE;
    param.unkC = 0x3E;
    param.unk10 = 0xED;
    param.unk14 = 0xE9;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = 0;
    param.unk28 = (s32)D_006A7AE8;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A7B08;
    WIN_Draw(&param);
    cursor.prim = 0x53F;
    cursor.x = 0xE;
    cursor.y = 0x3E;
    cursor.w = 0xED;
    cursor.h = 0xE9;
    cursor.alpha = alpha;
    cursor.cursor = work->pad.cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->cursorAnim;
    cursor.unk24 = D_006A7AE8;
    WIN_DrawCursor1(&cursor);
    FSF_SetDispArea(0xE, 0x3E, 0xED, 0xE9, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xA0);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    prevCamera = FSF_ChangeCamera(work->camera);
    y = 0xD;
    for (i = 0; i < 9; i++) {
        FSF_MoveFocus(1, 19.0f, y);
        FSF_Print("%s", D_006A7B10[i]);
        y += 0x18;
    }
    FSF_ChangeCamera(prevCamera);
}

/* from ovl/sub/work/port/SUBGAMEN_ItemSortWinSort.c */
/* Sorts the item list of the save data: modes 7/8 by name, modes 0-6 put that item group first. */
void SUBGAMEN_ItemSortWinSort(s32 mode)
{
    u16 list[0x3D7];
    u16 bucket[7][0x3D7];
    s32 count[7];
    s32 num;
    s32 i;
    s32 j;
    s32 group;
    s32 out;

    /* compact the list: drop the empty (0xFFFF) entries */
    out = 0;
    for (i = 0; i < 0x3D7; i++) {
        if (ITEMSORT_FIXED->list[i] != 0xFFFF) {
            list[out++] = ITEMSORT_FIXED->list[i];
        }
    }
    num = out;
    if (mode == 7) {
        sortItem_Aiueo(list, 0, num - 1);
        func_0068ED30(list, 0, num);
    } else if (mode == 8) {
        sortItem_Aiueo(list, 0, num - 1);
        func_0068EAA0(list, 0, num - 1);
        func_0068ED30(list, 0, num);
    } else {
        func_0068EC00(list, 0, num - 1);
        for (i = 0; i < 7; i++) {
            count[i] = 0;
        }
        /* distribute the items over the seven groups (the unused "out = 0" is needed for the match) */
        for (i = 0, out = 0; i < num; i++) {
            switch (ITEMSORT_FIXED->item[list[i]].kind) {
            case 0:
                if (ITEMSORT_PARTS_TYPE(list[i]) < 3) {
                    group = 0;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 3) {
                    group = 1;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 4 || ITEMSORT_PARTS_TYPE(list[i]) == 5) {
                    group = 2;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 6) {
                    group = 3;
                } else if (ITEMSORT_PARTS_TYPE(list[i]) == 7) {
                    group = 3;
                }
                break;
            case 1:
                group = 4;
                break;
            case 2:
                group = 6;
                if (ITEMSORT_FIXED->weapon[ITEMSORT_FIXED->item[list[i]].no].type >= 6) {
                    group = 5;
                }
                break;
            }
            bucket[group][count[group]] = list[i];
            count[group]++;
        }
        /* write the chosen group first, then the others in order */
        out = 0;
        for (i = 0; i < count[mode]; i++) {
            ITEMSORT_FIXED->list[out++] = bucket[mode][i];
        }
        for (i = 0; i < 7; i++) {
            if (i != mode) {
                for (j = 0; j < count[i]; j++) {
                    ITEMSORT_FIXED->list[out++] = bucket[i][j];
                }
            }
        }
    }
    for (i = num; i < 0x3D7; i++) {
        ITEMSORT_FIXED->list[i] = 0xFFFF;
    }
}

/* from ovl/sub/work/port/sortItem_Aiueo.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void sortItem_Aiueo(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0068E930(list, left, right);
        sortItem_Aiueo(list, left, mid - 1);
        sortItem_Aiueo(list, mid + 1, right);
    }
}

/* from ovl/sub/work/port/func_0068E930.c */
/* Quicksort partition by item name (pivot = list[right]); returns the final index of the pivot. */
s32 func_0068E930(u16 *list, s32 left, s32 right)
{
    s32 i;
    s32 j;
    u16 tmp;

    i = left - 1;
    j = right;
    for (;;) {
        while (strcmp(ITEMSORT_ITEM[list[++i]].name, ITEMSORT_ITEM[list[right]].name) < 0) {
        }
        while (--j > i && strcmp(ITEMSORT_ITEM[list[j]].name, ITEMSORT_ITEM[list[right]].name) > 0) {
        }
        if (i >= j) {
            break;
        }
        tmp = list[i];
        list[i] = list[j];
        list[j] = tmp;
    }
    tmp = list[i];
    list[i] = list[right];
    list[right] = tmp;
    return i;
}

/* from ovl/sub/work/port/func_0068EAA0.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0068EAA0(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0068EB18(list, left, right);
        func_0068EAA0(list, left, mid - 1);
        func_0068EAA0(list, mid + 1, right);
    }
}

/* from ovl/sub/work/port/func_0068EB18.c */
/* Quicksort partition of an item id list, descending by each item's count in the item box; returns the pivot's final index. */
s32 func_0068EB18(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while (GLB_ITEM_BOX->count[list[hi]] < GLB_ITEM_BOX->count[list[++i]]) {
        }
        while (i < --j && GLB_ITEM_BOX->count[list[j]] < GLB_ITEM_BOX->count[list[hi]]) {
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

/* from ovl/sub/work/port/func_0068EC00.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_0068EC00(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_0068EC78(list, left, right);
        func_0068EC00(list, left, mid - 1);
        func_0068EC00(list, mid + 1, right);
    }
}

/* from ovl/sub/work/port/func_0068EC78.c */
/* Quicksort partition of a u16 list in ascending order; returns the pivot's final index. */
s32 func_0068EC78(u16 *list, s32 lo, s32 hi)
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

/* from ovl/sub/work/port/func_0068ED30.c */
/* Copies count ids into the item box id list starting at index. */
void func_0068ED30(u16 *src, s32 index, s32 count)
{
    s32 i;

    for (i = 0; i < count; i++) {
        GLB_ITEM_BOX->id[index + i] = src[i];
    }
}

/* from ovl/sub/work/port/func_0068ED68.c */
/* Unlinks the 2D draw primitives 0x53A-0x53F. */
void func_0068ED68(void)
{
    s32 id;

    for (id = 0x53A; id < 0x540; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_KaizoLvInfoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_KaizoLvInfoWinInit(void)
{
    D_006C4028 = NULL;
}

/* from ovl/sub/work/n028/SUBGAMEN_KaizoLvInfoWinOpen.c */
/* Starts the upgrade level info window task for a unit at the given position (or reopens the existing one). */
void SUBGAMEN_KaizoLvInfoWinOpen(s32 unit, s32 x, s32 y)
{
    KaizoLvInfoWinWork *work;

    if (D_006C4028 != NULL) {
        work = (KaizoLvInfoWinWork *)D_006C4028->state;
        work->state = 2;
        return;
    }
    D_006C4028 = SYS_RgstTask(func_0068F040, sizeof(KaizoLvInfoWinWork), 0xFE);
    if (D_006C4028 == NULL) {
        PS2_SysError2("SUBGAMEN_KAIZOLVINFOWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (KaizoLvInfoWinWork *)D_006C4028->state;
    work->unk4 = unit;
    work->unk1 = 4;
    work->x = x;
    work->y = y;
    work->camera = 3;
    work->state = 0;
    work->unk2 = 0;
    work->priority = 0x94;
}

/* from ovl/sub/work/recovered/SUBGAMEN_KaizoLvInfoWinChangeChara.c */
void SUBGAMEN_KaizoLvInfoWinChangeChara(s32 chara)
{
    KaizoLvInfoWinWork *work = (KaizoLvInfoWinWork *)D_006C4028->state;

    work->unk4 = chara;
}

/* from ovl/sub/work/recovered/SUBGAMEN_KaizoLvInfoWinSuspendON.c */
void SUBGAMEN_KaizoLvInfoWinSuspendON(void)
{
    KaizoLvInfoWinWork *work = (KaizoLvInfoWinWork *)D_006C4028->state;

    work->unk2 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_KaizoLvInfoWinSuspendOFF.c */
void SUBGAMEN_KaizoLvInfoWinSuspendOFF(void)
{
    KaizoLvInfoWinWork *work = (KaizoLvInfoWinWork *)D_006C4028->state;

    work->unk2 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_KaizoLvInfoWinClose.c */
void SUBGAMEN_KaizoLvInfoWinClose(void)
{
    KaizoLvInfoWinWork *work = (KaizoLvInfoWinWork *)D_006C4028->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_KaizoLvInfoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_KaizoLvInfoWinIsEnd(void)
{
    return D_006C4028 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_KaizoLvInfoWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_KaizoLvInfoWinReset(void)
{
    if (D_006C4028 != NULL) {
        if (((InfowWork *)D_006C4028->state)->state != 0) {
            func_0068F508();
        }
        SYS_DelTask(D_006C4028);
        D_006C4028 = NULL;
    }
}

/* from ovl/sub/work/n028/func_0068EF28.c */
/* Sets up the upgrade level info window's frame and its contents panel. */
void func_0068EF28(void)
{
    WinDrawInitParam init;
    KaizoLvInfoWinWork *work;

    work = (KaizoLvInfoWinWork *)D_006C4028->state;
    D_006C3FE8.unk0 = work->camera;
    D_006C3FE8.unk4 = 0x26D;
    D_006C3FE8.unk8 = work->x;
    D_006C3FE8.unkC = work->y;
    D_006C3FE8.unk10 = 0xF7;
    D_006C3FE8.unk14 = 0x4A;
    D_006C3FE8.unk1C = 0xFF;
    D_006C3FE8.unk18 = 0xFF;
    D_006C3FE8.unk20 = work->priority;
    D_006C3FE8.unk24 = 0;
    D_006C3FE8.unk28 = 0;
    D_006C3FE8.unk2C = 0;
    D_006C3FE8.unk30 = 0;
    D_006C3FE8.unk34 = 0;
    D_006C3FE8.unk38 = D_006C3F80;
    D_006C3FE8.unk3C = D_006C3FC8;
    WIN_NormalDrawInit(&D_006C3FE8);
    init.unk0 = work->camera;
    init.unk4 = 0x272;
    init.unk8 = 0xF7;
    init.unkC = 0x4A;
    init.unk10 = 0x31;
    init.unk14 = D_006A7E68;
    init.unk18 = (s32)D_006A7B38;
    init.unk1C = D_006A7E50;
    init.unk20 = 0;
    init.unk24 = (s32)D_006A7B50;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n029/func_0068F040.c */
/* Upgrade level info window task: fades the frame in/out, shows the DUR/ATK/MOB upgrade pips of a unit (or of a stock unit when the index is complemented) and prints its total mod level. */
void func_0068F040(Task *task)
{
    WinDrawParam param;
    KaizoLvInfoWinWork *work;
    s32 index;
    s32 alpha;
    s32 i;
    s32 j;
    s32 primId;
    s32 level;
    s32 oldCamera;
    B3d2DDrawPrim *prim;

    work = (KaizoLvInfoWinWork *)task->state;
    if (work->unk4 >= 0) {
        index = work->unk4;
    } else {
        index = -work->unk4 - 1;
    }
    switch (work->state) {
    case 0:
        func_0068EF28();
        work->state = 2;
        break;
    case 2:
    case 4:
        break;
    }
    if ((s8)work->unk2 == 1) {
        if ((s8)work->unk1 > 0) {
            work->unk1--;
        }
    } else if ((s8)work->unk1 < 4) {
        work->unk1++;
    }
    alpha = (s8)work->unk1 * 0x7F / 4 + 0x80;
    D_006C3FE8.unk18 = alpha;
    WIN_NormalDraw(&D_006C3FE8);
    param.unk0 = 0x272;
    param.unk4 = 0x31;
    param.unk8 = work->x;
    param.unkC = work->y;
    param.unk10 = 0xF7;
    param.unk14 = 0x4A;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = work->priority;
    param.unk24 = D_006A7E50;
    param.unk28 = 0;
    param.unk2C = (s32)D_006A7B50;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A7B38;
    param.unk38 = D_006A7E68;
    WIN_Draw(&param);

    for (i = 0; i < 3; i++) {
        for (j = 1; j < 9; j++) {
            level = work->unk4 >= 0 ? GLB_KAIZO_LV->unit[index].kaizoLv[i] : GLB_KAIZO_LV->stock[index].kaizoLv[i];
            if (level < j) {
                primId = i * 8 + 0x28A;
                prim = B3D_Get2DDrawPrim(j + primId);
                prim->unk8 &= 0xFFFE;
            }
        }
    }
    if (work->state == 4) {
        SUBGAMEN_KaizoLvInfoWinReset();
        return;
    }

    FSF_SetDispArea(work->x, work->y, 0xF7, 0x4A, 0);
    FSF_SetFont(1);
    FSF_SetPriority(work->priority + 1);
    FSF_SetCanning(-1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);

    FSF_MoveFocus(1, 8.0f, 12.0f);
    FSF_SetFontColor(alpha, alpha * 0x60 / 255, alpha * 8 / 255, 0xFF);
    FSF_Print("Mod Lvl");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_MoveFocus(1, 74.0f, 5.0f);
    FSF_Print("DUR+");
    FSF_MoveFocus(1, 74.0f, 29.0f);
    FSF_Print("ATK+");
    FSF_MoveFocus(1, 74.0f, 53.0f);
    FSF_Print("MOB+");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetFont(0);
    FSF_FlagOn(0x8000);
    FSF_MoveFocus(1, 16.0f, 42.0f);
    FSF_SetRegion(0x10, 0x22, 2);
    if (work->unk4 >= 0) {
        FSF_PrintNum(GLB_KAIZO_LV->unit[index].kaizoLv[0] + GLB_KAIZO_LV->unit[index].kaizoLv[1] + GLB_KAIZO_LV->unit[index].kaizoLv[2], 0x4000);
    } else {
        FSF_PrintNum(GLB_KAIZO_LV->stock[index].kaizoLv[0] + GLB_KAIZO_LV->stock[index].kaizoLv[1] + GLB_KAIZO_LV->stock[index].kaizoLv[2], 0x4000);
    }
    FSF_SetRegion(0, 0, 0);
    FSF_FlagOff(0x8000);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n029/func_0068F508.c */
/* Unlinks the upgrade level info window's 2D prims (0x26D..0x2A2). */
void func_0068F508(void)
{
    s32 i;

    for (i = 0x26D; i < 0x2A3; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_KakuninWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_KakuninWinInit(void)
{
    D_006A7EE8 = NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_KakuninWinOpen.c */
/* Opens the confirmation window: registers its task and copies the message and choices. */
void SUBGAMEN_KakuninWinOpen(KakuninWinParam *param)
{
    s32 widths[4] = { 0, 0, 0x70, 0x70 };
    KakuninWinWork *work;
    s32 i;

    if (D_006A7EE8 != NULL) {
        SUBGAMEN_KakuninWinReset();
    }
    D_006A7EE8 = SYS_RgstTask(func_0068F8C8, 0x48, 0xFA);
    work = (KakuninWinWork *)D_006A7EE8->state;
    work->result = -1;
    work->state = 0;
    work->type = param->type;
    work->unk28 = param->unk0;
    work->choiceCount = param->choiceCount;
    work->width = widths[param->choiceCount];
    if (param->msg16 != NULL) {
        u16 *src = param->msg16;

        for (i = 0; i < 8 && src != NULL && *src != 0xFFFF; i++, src++) {
            work->msg[i] = *src;
        }
        work->msg[i] = 0xFFFF;
    }
    if (param->msg32 != NULL) {
        s32 *src = param->msg32;

        for (i = 0; i < 8 && src != NULL && *src != 0xFFFF; i++, src++) {
            work->msg[i] = *src;
        }
        work->msg[i] = 0xFFFF;
    }
    work->unk44 = 3;
    for (i = 0; i < work->choiceCount; i++) {
        work->choice[i] = param->choice[i];
    }
    func_0068F7B0();
}

/* from ovl/sub/work/recovered/SUBGAMEN_KakuninWinClose.c */
void SUBGAMEN_KakuninWinClose(void)
{
    KakuninWinWork *work = (KakuninWinWork *)D_006A7EE8->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_KakuninWinGetInfo.c */
/* Returns the confirmation window's result and type. */
void SUBGAMEN_KakuninWinGetInfo(KakuninWinInfo *info)
{
    KakuninWinWork *work = (KakuninWinWork *)D_006A7EE8->state;

    info->result = work->result;
    info->type = work->type;
}

/* from ovl/sub/work/port/SUBGAMEN_KakuninWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_KakuninWinIsEnd(void)
{
    return D_006A7EE8 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_KakuninWinReset.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_KakuninWinReset(void)
{
    if (D_006A7EE8 != NULL) {
        func_0068FE88();
        SYS_DelTask(D_006A7EE8);
        D_006A7EE8 = NULL;
    }
}

/* from ovl/sub/work/port/func_0068F7B0.c */
/* Sets up the confirmation window's frame and its cursor panel. */
void func_0068F7B0(void)
{
    WinDrawInitParam init;
    KakuninWinWork *work = (KakuninWinWork *)D_006A7EE8->state;

    D_006C4098.unk0 = work->unk44;
    D_006C4098.unk4 = 0x267;
    D_006C4098.unk8 = 0x70;
    D_006C4098.unkC = 0x59;
    D_006C4098.unk10 = 0x120;
    D_006C4098.unk14 = 0xC3;
    D_006C4098.unk1C = 0xFF;
    D_006C4098.unk18 = 0xFF;
    D_006C4098.unk20 = 0xB2;
    D_006C4098.unk24 = 0;
    D_006C4098.unk28 = 0;
    D_006C4098.unk2C = 9;
    D_006C4098.unk30 = 9;
    D_006C4098.unk34 = 0;
    D_006C4098.unk38 = D_006C4030;
    D_006C4098.unk3C = D_006C4078;
    WIN_NormalDrawInit(&D_006C4098);
    D_006A7EA0[9] = work->width;
    init.unk0 = work->unk44;
    init.unk4 = 0x26C;
    init.unk8 = 0x120;
    init.unkC = 0xC3;
    init.unk10 = 1;
    init.unk14 = D_006A7EC0;
    init.unk18 = 0;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A7EA0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/port/func_0068F8C8.c */
/* Confirmation window task: moves the cursor, handles decide/cancel and draws the message (with inserted names) and the choices. */
void func_0068F8C8(Task *task)
{
    WinCursorParam cursorParam;
    WinDrawParam drawParam;
    char text[0x200];
    s32 tagLen;
    s32 oldCamera;
    KakuninWinWork *work = (KakuninWinWork *)task->state;
    char *src;
    s32 argNo;
    s32 pos;
    s32 found;
    s32 i;
    s32 nameLen;

    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (work->choiceCount >= 2) {
            if (sys_padRepeat[0] & 0x1000) {
                if (work->type != 0 || (sys_padTrig[0] & 0x1000)) {
                    work->type = (work->type + work->choiceCount - 1) % work->choiceCount;
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padRepeat[0] & 0x4000) {
                if (work->type != work->choiceCount - 1 || (sys_padTrig[0] & 0x4000)) {
                    work->type = (work->type + 1) % work->choiceCount;
                    SNDDRV_StartSound(0xFC);
                }
            }
            if (sys_padTrig[0] & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        } else {
            if (sys_padTrig[0] & 0x20) {
                work->state = work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 2:
        break;
    }
    WIN_NormalDraw(&D_006C4098);
    if (work->choiceCount >= 2) {
        drawParam.unk0 = 0x26C;
        drawParam.unk4 = 1;
        drawParam.unk8 = 0x70;
        drawParam.unkC = 0x59;
        drawParam.unk10 = 0x120;
        drawParam.unk14 = 0xC3;
        drawParam.unk18 = 0xFF;
        drawParam.unk1C = 0xFF;
        drawParam.unk20 = 0xB2;
        drawParam.unk24 = NULL;
        drawParam.unk28 = (s32)D_006A7EA0;
        drawParam.unk2C = 0;
        drawParam.unk30 = 0;
        drawParam.unk34 = 0;
        drawParam.unk38 = D_006A7EC0;
        WIN_Draw(&drawParam);
        cursorParam.prim = 0x26C;
        cursorParam.x = 0x70;
        cursorParam.y = 0x59;
        cursorParam.w = 0x120;
        cursorParam.h = 0xC3;
        cursorParam.alpha = 0xFF;
        cursorParam.cursor = work->type;
        cursorParam.lineHeight = 0x18;
        cursorParam.anim = 0x20;
        cursorParam.unk24 = (u8 *)D_006A7EA0;
        WIN_DrawCursor1(&cursorParam);
    }
    if (work->state == 4) {
        SUBGAMEN_KakuninWinReset();
        return;
    }
    FSF_SetDispArea(0x70, 0x59, 0x120, 0xC3, 0xF);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xB4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->unk44);
    pos = 0;
    src = (char *)work->unk28;
    argNo = 0;
    while (*src != 0) {
        found = 0;
        for (i = 0; i < 8; i++) {
            tagLen = strlen(D_006A7EC8[i]);
            if (strncmp(src, D_006A7EC8[i], tagLen) == 0) {
                found = 1;
                break;
            }
        }
        if (found) {
            if (i == 6) {
                if (work->msg[argNo] >= 0) {
                    nameLen = strlen((char *)(0x01FDEDA8 + work->msg[argNo] * 0x7C));
                    strncpy(text + pos, (char *)(0x01FDEDA8 + work->msg[argNo] * 0x7C), nameLen);
                } else {
                    nameLen = strlen((char *)(0x01FDDB90 + -work->msg[argNo] * 0x48));
                    strncpy(text + pos, (char *)(0x01FDDB90 + -work->msg[argNo] * 0x48), nameLen);
                }
            } else if (i == 7) {
                nameLen = strlen((char *)(0x01FDE880 + work->msg[argNo] * 0x78));
                strncpy(text + pos, (char *)(0x01FDE880 + work->msg[argNo] * 0x78), nameLen);
            } else {
                nameLen = strlen((char *)(0x01FDF2FC + work->msg[argNo] * 0x28));
                strncpy(text + pos, (char *)(0x01FDF2FC + work->msg[argNo] * 0x28), nameLen);
            }
            pos += nameLen;
            argNo++;
            src += tagLen;
        } else {
            text[pos++] = *src++;
        }
    }
    text[pos] = 0;
    FSF_MoveFocus(1, 15.0f, 19.0f);
    FSF_Print("%s", text);
    FSF_ChangeCamera(oldCamera);
    FSF_SetDispArea(0x70, 0x59, 0x120, 0xC3, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xB4);
    FSF_SetFontColor(0xFF, 0xFF, 0xFF, 0xFF);
    oldCamera = FSF_ChangeCamera(work->unk44);
    for (i = 0; i < work->choiceCount; i++) {
        FSF_MoveFocus(1, 15.0f, work->width + 2 + i * 0x18);
        FSF_Print("%s", (char *)work->choice[i]);
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/port/func_0068FE88.c */
/* Unlinks the confirmation window's 2D draw primitives (0x267-0x26C). */
void func_0068FE88(void)
{
    s32 prim;

    for (prim = 0x267; prim < 0x26D; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_MasterChargeWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_MasterChargeWinInit(void)
{
    D_006C41D8 = NULL;
}

/* from ovl/sub/work/n029/SUBGAMEN_MasterChargeWinOpen.c */
/* Starts the mastered charge attack list window task for a party slot (or reopens the existing one). */
void SUBGAMEN_MasterChargeWinOpen(u8 chara)
{
    MasterChargeWinWork *work;

    if (D_006C41D8 != NULL) {
        work = (MasterChargeWinWork *)D_006C41D8->state;
        work->state = 2;
    } else {
        D_006C41D8 = SYS_RgstTask(func_006900C0, sizeof(MasterChargeWinWork), 0xFD);
        if (D_006C41D8 == NULL) {
            PS2_SysError2("SUBGAMEN_MASTERCHARGEWIN_OPEN::RGST TASK FAILED\n");
        }
        work = (MasterChargeWinWork *)D_006C41D8->state;
        work->chara = chara;
        work->fade = 4;
        work->state = 0;
        work->closing = 0;
        work->camera = 3;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterChargeWinChangeChara.c */
void SUBGAMEN_MasterChargeWinChangeChara(u8 chara)
{
    MasterChargeWinWork *work = (MasterChargeWinWork *)D_006C41D8->state;

    work->chara = chara;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterChargeWinSuspendON.c */
void SUBGAMEN_MasterChargeWinSuspendON(void)
{
    MasterChargeWinWork *work = (MasterChargeWinWork *)D_006C41D8->state;

    work->closing = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterChargeWinSuspendOFF.c */
void SUBGAMEN_MasterChargeWinSuspendOFF(void)
{
    MasterChargeWinWork *work = (MasterChargeWinWork *)D_006C41D8->state;

    work->closing = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterChargeWinClose.c */
void SUBGAMEN_MasterChargeWinClose(void)
{
    MasterChargeWinWork *work = (MasterChargeWinWork *)D_006C41D8->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_MasterChargeWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_MasterChargeWinIsEnd(void)
{
    return D_006C41D8 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_MasterChargeWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_MasterChargeWinReset(void)
{
    if (D_006C41D8 != NULL) {
        if (((InfowWork *)D_006C41D8->state)->state != 0) {
            func_00690488();
        }
        SYS_DelTask(D_006C41D8);
        D_006C41D8 = NULL;
    }
}

/* from ovl/sub/work/n029/func_00690020.c */
/* Sets up the master charge window's titled frame. */
void func_00690020(void)
{
    MasterChargeWinWork *work;

    work = (MasterChargeWinWork *)D_006C41D8->state;
    D_006C4198.unk0 = work->camera;
    D_006C4198.unk4 = 0x532;
    D_006C4198.unk8 = 5;
    D_006C4198.unkC = 0x38;
    D_006C4198.unk10 = 0x1F0;
    D_006C4198.unk14 = 0x178;
    D_006C4198.unk1C = 0xFF;
    D_006C4198.unk18 = 0xFF;
    D_006C4198.unk20 = 0x94;
    D_006C4198.unk24 = 0;
    D_006C4198.unk28 = 0;
    D_006C4198.unk2C = 0;
    D_006C4198.unk30 = 0;
    D_006C4198.unk34 = 0;
    D_006C4198.unk38 = D_006C40D8;
    D_006C4198.unk3C = D_006C4120;
    WIN_TitleDrawInit(&D_006C4198);
}

/* from ovl/sub/work/n029/func_006900C0.c */
/* Master charge window task: fades the frame in/out and lists the character's mastered charge attacks (name, EN cost, effect text). */
void func_006900C0(Task *task)
{
    u16 list[14];
    s32 oldCamera;
    MasterChargeWinWork *work;
    s32 alpha;
    s32 i;
    s32 num;
    u16 id;
    s32 line;
    f32 y;

    work = (MasterChargeWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00690020();
        work->state = 2;
        break;
    case 2:
    case 4:
        break;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;
    D_006C4198.unk18 = alpha;
    WIN_TitleDraw(&D_006C4198);
    if (work->state == 4) {
        SUBGAMEN_MasterChargeWinReset();
        return;
    }

    FSF_SetDispArea(5, 0x38, 0x1F0, 0x178, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x97);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);

    FSF_MoveFocus(1, 29.0f, 9.0f);
    FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[work->chara]].unk0]);
    FSF_MoveFocus(1, 187.0f, 8.0f);
    FSF_Print("\202\144\202\155"); /* "EN" (full width) */
    FSF_MoveFocus(1, 330.0f, 9.0f);
    FSF_Print("Effect");

    for (i = 13; i >= 0; i--) {
        list[i] = 0xFFFF;
    }
    num = 0;
    for (i = 0; i < 14; i++) {
        id = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[work->chara]].unk0].unk58[i];
        if (id != 0xFFFF) {
            list[num] = id;
            num++;
        }
    }
    WINCMN_GetBstSortList(list, num);

    line = 0;
    for (i = 0; i < 14; i++) {
        id = list[i];
        if (id != 0xFFFF) {
            y = line * 0x18 + 0x22;
            line++;
            FSF_MoveFocus(1, 19.0f, y);
            FSF_Print("%s", &GLB_DATA->unk12024[id]);
            FSF_FlagOn(0x8000);
            FSF_SetRegion(0xC3, 0x1E, 1);
            FSF_MoveFocus(1, 187.0f, y);
            FSF_PrintNum(GLB_DATA->unk12024[id].unk18, 0x4000);
            FSF_SetRegion(0, 0, 0);
            FSF_FlagOff(0x8000);
            FSF_MoveFocus(1, 230.0f, y);
            FSF_Print("%s", chargeSetsumeiStr[id]);
        }
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n029/func_00690488.c */
/* Unlinks the master charge window's 2D prims (0x532..0x539). */
void func_00690488(void)
{
    s32 i;

    for (i = 0x532; i < 0x53A; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_MasterTechWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_MasterTechWinInit(void)
{
    D_006C42E0 = NULL;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterTechWinOpen.c */
void SUBGAMEN_MasterTechWinOpen(u8 chara)
{
    MasterTechWinWork *work;

    if (D_006C42E0 != NULL) {
        work = (MasterTechWinWork *)D_006C42E0->state;
        work->state = 2;
    } else {
        D_006C42E0 = SYS_RgstTask(func_006906C0, sizeof(MasterTechWinWork), 0xFD);
        if (D_006C42E0 == NULL) {
            PS2_SysError2("SUBGAMEN_MASTERTECHNICWIN_OPEN::RGST TASK FAILED\n");
        }
        work = (MasterTechWinWork *)D_006C42E0->state;
        work->chara = chara;
        work->fade = 4;
        work->state = 0;
        work->closing = 0;
        work->camera = 3;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterTechWinChangeChara.c */
void SUBGAMEN_MasterTechWinChangeChara(u8 chara)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->chara = chara;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterTechWinSuspendON.c */
void SUBGAMEN_MasterTechWinSuspendON(void)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->closing = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterTechWinSuspendOFF.c */
void SUBGAMEN_MasterTechWinSuspendOFF(void)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->closing = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MasterTechWinClose.c */
void SUBGAMEN_MasterTechWinClose(void)
{
    MasterTechWinWork *work = (MasterTechWinWork *)D_006C42E0->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_MasterTechWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_MasterTechWinIsEnd(void)
{
    return D_006C42E0 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_MasterTechWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_MasterTechWinReset(void)
{
    if (D_006C42E0 != NULL) {
        if (((InfowWork *)D_006C42E0->state)->state != 0) {
            func_00690A98();
        }
        SYS_DelTask(D_006C42E0);
        D_006C42E0 = NULL;
    }
}

/* from ovl/sub/work/recovered/func_00690620.c */
void func_00690620(void)
{
    MasterTechWinWork *work;

    work = (MasterTechWinWork *)D_006C42E0->state;
    D_006C42A0.unk0 = work->camera;
    D_006C42A0.unk4 = 0x52A;
    D_006C42A0.unk8 = 5;
    D_006C42A0.unkC = 0x38;
    D_006C42A0.unk10 = 0x1F0;
    D_006C42A0.unk14 = 0x178;
    D_006C42A0.unk1C = 0xFF;
    D_006C42A0.unk18 = 0xFF;
    D_006C42A0.unk20 = 0x94;
    D_006C42A0.unk24 = 0;
    D_006C42A0.unk28 = 0;
    D_006C42A0.unk2C = 0;
    D_006C42A0.unk30 = 0;
    D_006C42A0.unk34 = 0;
    D_006C42A0.unk38 = D_006C41E0;
    D_006C42A0.unk3C = D_006C4228;
    WIN_TitleDrawInit(&D_006C42A0);
}

/* from ovl/sub/work/n030/func_006906C0.c */
/* Master technique window task: fades the frame in/out and lists the character's mastered techniques with their TP cost in two columns. */
void func_006906C0(Task *task)
{
    s32 x[2];
    u16 list[28];
    s32 oldCamera;
    MasterTechWinWork *work;
    s32 alpha;
    s32 i;
    s32 num;
    u16 id;
    f32 y;

    work = (MasterTechWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00690620();
        work->state = 2;
        break;
    case 2:
    case 4:
        break;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;
    D_006C42A0.unk18 = alpha;
    WIN_TitleDraw(&D_006C42A0);
    if (work->state == 4) {
        SUBGAMEN_MasterTechWinReset();
        return;
    }

    FSF_SetDispArea(5, 0x38, 0x1F0, 0x178, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x97);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);

    FSF_MoveFocus(1, 29.0f, 9.0f);
    FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[work->chara]].unk0]);
    FSF_MoveFocus(1, 206.0f, 9.0f);
    FSF_Print("\202\163\202\157"); /* "TP" (full width) */
    FSF_MoveFocus(1, 446.0f, 9.0f);
    FSF_Print("\202\163\202\157"); /* "TP" (full width) */

    for (i = 27; i >= 0; i--) {
        list[i] = 0xFFFF;
    }
    num = 0;
    for (i = 0; i < 28; i++) {
        id = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[work->chara]].unk0].unk20[i];
        if (id != 0xFFFF) {
            list[num] = id;
            num++;
        }
    }
    WINCMN_GetTechnicSortList(list, num);

    num = 0;
    for (i = 0; i < 28; i++) {
        id = list[i];
        if (id != 0xFFFF) {
            if (num & 1) {
                x[0] = 0x105;
                x[1] = 0x1BE;
            } else {
                x[0] = 0x15;
                x[1] = 0xCE;
            }
            y = num / 2 * 0x18 + 0x22;
            num++;
            FSF_MoveFocus(1, x[0], y);
            FSF_Print("%s", &GLB_DATA->unk116D8[id]);
            FSF_FlagOn(0x8000);
            FSF_SetRegion(x[1], 0x1E, 1);
            FSF_MoveFocus(1, x[1], y);
            FSF_PrintNum(GLB_DATA->unk116D8[id].unk18, 0x4000);
            FSF_SetRegion(0, 0, 0);
            FSF_FlagOff(0x8000);
        }
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n030/func_00690A98.c */
/* Unlinks the master technique window's 2D prims (0x52A..0x531). */
void func_00690A98(void)
{
    s32 i;

    for (i = 0x52A; i < 0x532; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_MSInfoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_MSInfoWinInit(void)
{
    D_006C43E8 = NULL;
}

/* from ovl/sub/work/n030/SUBGAMEN_MSInfoWinOpen.c */
/* Starts the mobile suit info window task for a character at a screen position (or reopens the existing one). */
void SUBGAMEN_MSInfoWinOpen(s32 chara, s32 x, s32 y, u8 mode)
{
    MSInfoWinWork *work;

    if (D_006C43E8 != NULL) {
        work = (MSInfoWinWork *)D_006C43E8->state;
        work->state = 2;
    } else {
        D_006C43E8 = SYS_RgstTask(func_00690D40, sizeof(MSInfoWinWork), 0xFE);
        if (D_006C43E8 == NULL) {
            PS2_SysError2("SUBGAMEN_MSINFOWIN_OPEN::RGST TASK FAILED\n");
        }
        work = (MSInfoWinWork *)D_006C43E8->state;
        work->fade = 4;
        work->x = x;
        work->y = y;
        work->chara = chara;
        work->mode = mode;
        work->prim = 0x2A3;
        work->camera = 3;
        work->state = 0;
        work->unk2 = 0;
        work->unk28 = 0x94;
    }
}

/* from ovl/sub/work/n030/SUBGAMEN_MSInfoWinSetDispVal.c */
/* Sets the seven values the mobile suit info window displays. */
void SUBGAMEN_MSInfoWinSetDispVal(s32 val0, s32 val1, s32 val2, s32 val3, s32 val4, s32 val5, s32 val6)
{
    MSInfoWinWork *work;

    work = (MSInfoWinWork *)D_006C43E8->state;
    work->val[0] = val0;
    work->val[1] = val1;
    work->val[2] = val2;
    work->val[3] = val3;
    work->val[4] = val4;
    work->val[5] = val5;
    work->val[6] = val6;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSInfoWinChangeChara.c */
void SUBGAMEN_MSInfoWinChangeChara(s32 charaNo)
{
    MSInfoWinWork *work = (MSInfoWinWork *)D_006C43E8->state;

    work->chara = charaNo;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSInfoWinSuspendON.c */
void SUBGAMEN_MSInfoWinSuspendON(void)
{
    MSInfoWinWork *work = (MSInfoWinWork *)D_006C43E8->state;

    work->unk2 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSInfoWinSuspendOFF.c */
void SUBGAMEN_MSInfoWinSuspendOFF(void)
{
    MSInfoWinWork *work = (MSInfoWinWork *)D_006C43E8->state;

    work->unk2 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSInfoWinClose.c */
void SUBGAMEN_MSInfoWinClose(void)
{
    MSInfoWinWork *work = (MSInfoWinWork *)D_006C43E8->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_MSInfoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_MSInfoWinIsEnd(void)
{
    return D_006C43E8 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_MSInfoWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_MSInfoWinReset(void)
{
    if (D_006C43E8 != NULL) {
        if (((InfowWork *)D_006C43E8->state)->state != 0) {
            func_00691CD8();
        }
        SYS_DelTask(D_006C43E8);
        D_006C43E8 = NULL;
    }
}

/* from ovl/sub/work/n030/func_00690CA0.c */
/* Sets up the mobile suit info window's titled frame from the task's position and prim settings. */
void func_00690CA0(void)
{
    MSInfoWinWork *work;

    work = (MSInfoWinWork *)D_006C43E8->state;
    D_006C43A8.unk0 = work->camera;
    D_006C43A8.unk4 = work->prim;
    D_006C43A8.unk8 = work->x;
    D_006C43A8.unkC = work->y;
    D_006C43A8.unk10 = 0xF7;
    D_006C43A8.unk14 = 0x75;
    D_006C43A8.unk1C = 0xFF;
    D_006C43A8.unk18 = 0xFF;
    D_006C43A8.unk20 = work->unk28;
    D_006C43A8.unk24 = 0;
    D_006C43A8.unk28 = 0;
    D_006C43A8.unk2C = 0;
    D_006C43A8.unk30 = 0;
    D_006C43A8.unk34 = 0;
    D_006C43A8.unk38 = D_006C42E8;
    D_006C43A8.unk3C = D_006C4330;
    WIN_TitleDrawInit(&D_006C43A8);
}

/* from ovl/sub/work/n031/func_00690D40.c */
/* Mobile suit info window task: fades the frame and prints the suit's name, HP, EN and four stats, with changed values after an arrow. */
void func_00690D40(Task *task)
{
    u8 color[2][3] = { { 0x6B, 0xCA, 0xF2 }, { 0xE9, 0x1C, 0x24 } };
    u32 param[8];
    MSInfoWinWork *work;
    s32 msNo;
    s32 alpha;

    work = (MSInfoWinWork *)task->state;
    if (work->chara >= 0) {
        msNo = work->chara;
    } else {
        msNo = -work->chara - 1;
    }
    switch (work->state) {
    case 0:
        func_00690CA0();
        work->state = 2;
        break;
    case 2:
    case 4:
        break;
    }
    if ((s8)work->unk2 == 1) {
        if ((s8)work->fade > 0) {
            work->fade--;
        }
    } else if ((s8)work->fade < 4) {
        work->fade++;
    }
    alpha = (s8)work->fade * 0x7F / 4 + 0x80;
    D_006C43A8.unk18 = alpha;
    WIN_TitleDraw(&D_006C43A8);
    if (work->state == 4) {
        SUBGAMEN_MSInfoWinReset();
        return;
    }
    ComonNaibu_GetMsParam(msNo, (s32 *)param, (u32)work->chara >> 31);
    FSF_SetDispArea(work->x, work->y, 0xF7, 0x75, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(work->unk28 + 3);
    FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MoveFocus(1, 17.0f, 9.0f);
    FSF_Print("\202\154\202\162\201\106"); /* "MS:" (full width) */
    FSF_MoveFocus(1, 79.0f, 9.0f);
    FSF_Print("%s", work->chara >= 0 ? (u8 *)&GLB_DATA->unk1DA8[msNo] : (u8 *)&GLB_DATA->unkBD8[msNo]);
    FSF_SetFontColor(alpha * 0x76 / 255, alpha * 0xCC / 255, alpha * 0x6E / 255, 0xFF);
    FSF_MoveFocus(1, 8.0f, 37.0f);
    FSF_Print("HP");
    if (work->mode == 0) {
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_FlagOn(0x8000);
        FSF_SetRegion(0x20, 0x3C, 1);
        if (work->chara >= 0) {
            FSF_PrintNum(work->val[0], 0x4000);
        } else {
            FSF_PrintNum(param[1], 0x4000);
        }
        FSF_SetRegion(0, 0, 0);
        FSF_SetRegion(0x64, 0x3C, 0);
        FSF_MoveFocus(1, 100.0f, 37.0f);
        FSF_PrintNum(work->val[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
        FSF_MoveFocus(1, 92.0f, 37.0f);
        FSF_Print("/");
    } else {
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_FlagOn(0x8000);
        FSF_SetRegion(0x20, 0x3C, 1);
        FSF_MoveFocus(1, 32.0f, 37.0f);
        FSF_PrintNum(param[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
    }
    FSF_SetFontColor(alpha * 0xED / 255, alpha * 0x46 / 255, alpha * 0x4C / 255, 0xFF);
    FSF_MoveFocus(1, 170.0f, 37.0f);
    FSF_Print("EN");
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0xC0, 0xE, 1);
    FSF_MoveFocus(1, 192.0f, 37.0f);
    FSF_PrintNum(param[2], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 10.0f, 60.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\154\202\144\202\153"); /* "MEL" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0x3E, 0x15, 1);
    FSF_MoveFocus(1, 62.0f, 60.0f);
    FSF_PrintNum(param[3], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 133.0f, 60.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\140\202\154\202\161"); /* "AMR" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0xB9, 0x15, 1);
    FSF_MoveFocus(1, 185.0f, 60.0f);
    FSF_PrintNum(param[5], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 10.0f, 87.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\161\202\155\202\146"); /* "RNG" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0x3E, 0x15, 1);
    FSF_MoveFocus(1, 62.0f, 87.0f);
    FSF_PrintNum(param[4], 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, 133.0f, 87.0f);
    FSF_SetFontColor(alpha, alpha * 0xFA / 255, alpha * 0x80 / 255, 0xFF);
    FSF_Print("\202\162\202\157\202\143"); /* "SPD" (full width) */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_SetRegion(0xB9, 0x15, 1);
    FSF_MoveFocus(1, 185.0f, 87.0f);
    FSF_PrintNum(param[6], 0x4000);
    FSF_SetRegion(0, 0, 0);
    if (work->mode == 1 && work->val[1] != param[1]) {
        FSF_MoveFocus(1, 92.0f, 37.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[1] < work->val[1]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[1] > work->val[1]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0x6C, 0x3C, 0);
        FSF_FlagOn(0x8000);
        FSF_MoveFocus(1, 108.0f, 37.0f);
        FSF_PrintNum(work->val[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_FlagOff(0x8000);
    }
    if (work->val[2] != param[2]) {
        FSF_MoveFocus(1, 208.0f, 37.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[2] < work->val[2]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[2] > work->val[2]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0xE0, 0xE, 0);
        FSF_MoveFocus(1, 224.0f, 37.0f);
        FSF_PrintNum(work->val[2], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[3] != param[3]) {
        FSF_MoveFocus(1, 83.0f, 60.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[3] < work->val[3]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[3] > work->val[3]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0x63, 0x15, 0);
        FSF_MoveFocus(1, 99.0f, 60.0f);
        FSF_PrintNum(work->val[3], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[4] != param[5]) {
        FSF_MoveFocus(1, 206.0f, 60.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[5] < work->val[4]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[5] > work->val[4]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0xDE, 0x15, 0);
        FSF_MoveFocus(1, 222.0f, 60.0f);
        FSF_PrintNum(work->val[4], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[5] != param[4]) {
        FSF_MoveFocus(1, 83.0f, 87.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[4] < work->val[5]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[4] > work->val[5]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0x63, 0x15, 0);
        FSF_MoveFocus(1, 99.0f, 87.0f);
        FSF_PrintNum(work->val[5], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    if (work->val[6] != param[6]) {
        FSF_MoveFocus(1, 206.0f, 87.0f);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_Print("\201\250"); /* right arrow */
        if (param[6] < work->val[6]) {
            FSF_SetFontColor(color[0][0] * alpha / 255, color[0][1] * alpha / 255, color[0][2] * alpha / 255, 0xFF);
        } else if (param[6] > work->val[6]) {
            FSF_SetFontColor(color[1][0] * alpha / 255, color[1][1] * alpha / 255, color[1][2] * alpha / 255, 0xFF);
        }
        FSF_SetRegion(0xDE, 0x15, 0);
        FSF_MoveFocus(1, 222.0f, 87.0f);
        FSF_PrintNum(work->val[6], 0x4000);
        FSF_SetRegion(0, 0, 0);
    }
    FSF_ChangeCamera(work->camera);
}

/* from ovl/sub/work/n032/func_00691CD8.c */
/* Unlinks the eight 2D prims 0x2A3..0x2AA. */
void func_00691CD8(void)
{
    s32 prim;

    for (prim = 0x2A3; prim < 0x2AB; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/n032/SUBGAMEN_IsChangeMS.c */
/* Returns 1 when the mobile suit window is absent or is not still loading its model. */
s32 SUBGAMEN_IsChangeMS(void)
{
    if (D_006C43F0 == NULL) {
        return 1;
    }
    return ((MSWinWork *)D_006C43F0->state)->state != 2;
}

/* from ovl/sub/work/port/SUBGAMEN_MSWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_MSWinInit(void)
{
    D_006C43F0 = NULL;
}

/* from ovl/sub/work/n032/SUBGAMEN_MSWinOpen.c */
/* Opens the mobile suit model window for a character (or re-shows the one that is closing). */
void SUBGAMEN_MSWinOpen(s32 chara)
{
    MSWinWork *work;

    if (D_006C43F0 != NULL) {
        work = (MSWinWork *)D_006C43F0->state;
        work->state = 4;
        return;
    }
    D_006C43F0 = SYS_RgstTask(func_00691FC0, 0x38, 0xFE);
    if (D_006C43F0 == NULL) {
        PS2_SysError2("SUBGAMEN_MSWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (MSWinWork *)D_006C43F0->state;
    work->fade = 4;
    work->state = 0;
    work->chara = chara;
    work->closing = 0;
    work->model = -1;
    work->texture = -1;
    work->scene = func_517748(1, win_texHTop + 0x52, 0.75f);
}

/* from ovl/sub/work/n032/SUBGAMEN_MSWinChangeChara.c */
/* Switches the mobile suit window to another character and frees the current model. */
void SUBGAMEN_MSWinChangeChara(s32 chara)
{
    MSWinWork *work;

    work = (MSWinWork *)D_006C43F0->state;
    work->chara = chara;
    if (work->state != 0) {
        work->state = 1;
    }
    if (work->model != -1) {
        func_517EF8(work->model);
        work->model = -1;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSWinSuspendON.c */
void SUBGAMEN_MSWinSuspendON(void)
{
    MSWinWork *work = (MSWinWork *)D_006C43F0->state;

    work->closing = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSWinSuspendOFF.c */
void SUBGAMEN_MSWinSuspendOFF(void)
{
    MSWinWork *work = (MSWinWork *)D_006C43F0->state;

    work->closing = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_MSWinClose.c */
void SUBGAMEN_MSWinClose(void)
{
    MSWinWork *work = (MSWinWork *)D_006C43F0->state;

    work->state = 6;
}

/* from ovl/sub/work/port/SUBGAMEN_MSWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_MSWinIsEnd(void)
{
    return D_006C43F0 == NULL;
}

/* from ovl/sub/work/n032/SUBGAMEN_MSWinReset.c */
/* Closes the mobile suit window: unlinks its prims, frees its sub raster and task. */
void SUBGAMEN_MSWinReset(void)
{
    MSWinWork *work;

    if (D_006C43F0 != NULL) {
        work = (MSWinWork *)D_006C43F0->state;
        if (work->state != 0) {
            func_006922C0();
        }
        if (work->texture != -1) {
            B3D_DelTexture(work->texture);
            work->texture = -1;
        }
        SYS_DelTask(D_006C43F0);
        D_006C43F0 = NULL;
        func_517AB8();
    }
}

/* from ovl/sub/work/recovered/func_00691F48.c */
void func_00691F48(void)
{
    WinDrawInitParam param;

    param.unk0 = ((MSWinWork *)D_006C43F0->state)->scene;
    param.unk4 = 0x5A4;
    param.unk8 = 0x200;
    param.unkC = 0x1C0;
    param.unk10 = 5;
    param.unk14 = D_006A8000;
    param.unk18 = 0;
    param.unk1C = D_006A7FA0;
    param.unk20 = 0;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}

/* from ovl/sub/work/n032/func_00691FC0.c */
/* Mobile suit window task: makes the sub raster, loads the suit model, lets the right stick turn it and draws the frame. */
void func_00691FC0(Task *task)
{
    WinDrawParam param;
    MSWinWork *work;
    s32 alpha;

    work = (MSWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00691F48();
        work->texture = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, win_texHTop + 0x52);
        if (work->texture == -1) {
            PS2_SysError2("SUBGAMEN_MSWINMAIN::MAKE SUBRASTER FAILED\n");
        }
        work->state = 1;
        /* fallthrough */
    case 1:
        work->rot[1] = -3.0543263f;
        work->pos[0] = 4.62945f;
        work->pos[1] = -5.37855f;
        work->pos[2] = 28.4568f;
        work->rot[0] = 0.0f;
        work->rot[2] = 0.0f;
        if (work->chara >= 0) {
            work->model = func_517DA8(2, work->chara + 0x401, work->scene);
        } else {
            work->model = func_517DA8(2, -work->chara + 0x419, work->scene);
        }
        func_517F48(work->model, work->pos, work->rot);
        work->state = 2;
        break;
    case 2:
        if (func_517E00(work->model) == 1) {
            work->state = 3;
        }
        break;
    case 3:
        if (sys_padR3X[0] != 0) {
            work->rot[1] += (f32)sys_padR3X[0] * 0.03125f * 3.1415927f / 180.0f;
            if (work->rot[1] < -3.1415927f) {
                work->rot[1] += 6.2831855f;
            }
            if (work->rot[1] > 3.1415927f) {
                work->rot[1] -= 6.2831855f;
            }
        }
        func_517F48(work->model, work->pos, work->rot);
        break;
    case 4:
    case 5:
    case 6:
        break;
    }

    if (work->state == 6) {
        SUBGAMEN_MSWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else if (work->fade < 4) {
        work->fade++;
    }
    alpha = work->fade * 0x7F / 4 + 0x80;
    param.unk0 = 0x5A4;
    param.unk4 = 5;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A7FA0;
    param.unk38 = D_006A8000;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    WIN_Draw(&param);
    B3D_Get2DDrawPrim(0x5A4)->unk48 = 0.0f;
}

/* from ovl/sub/work/n032/func_006922C0.c */
/* Unlinks the mobile suit window's five 2D prims (0x5A4..0x5A8). */
void func_006922C0(void)
{
    s32 prim;

    for (prim = 0x5A4; prim < 0x5A9; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_PartsInfoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_PartsInfoWinInit(void)
{
    D_006C44A0 = NULL;
}

/* from ovl/sub/work/n032/SUBGAMEN_PartsInfoWinOpen.c */
/* Opens the parts info window task for the given part at the given position. */
void SUBGAMEN_PartsInfoWinOpen(s32 chara, s32 x, s32 y, s32 suspend)
{
    PartsInfoWinWork *work;
    Task *task;

    if (D_006C44A0 != NULL) {
        SUBGAMEN_PartsInfoWinReset();
    }
    task = SYS_RgstTask(func_00692810, 0x38, 0x94);
    D_006C44A0 = task;
    work = (PartsInfoWinWork *)task->state;
    work->unk1 = 4;
    work->x = x;
    work->y = y;
    work->camera = 3;
    work->suspend = suspend;
    work->unk18 = 0x94;
    work->result = -1;
    work->redraw = 1;
    work->unk34 = 0;
    work->state = 0;
    work->unk2 = 0;
    work->cursor = 0;
    work->unk6 = 0;
    work->chara = chara;
    func_00692700();
}

/* from ovl/sub/work/n033/SUBGAMEN_PartsInfoWinChangeChara.c */
/* Switches the parts info window to another unit (cursor back to the top when it changes) and requests a redraw. */
void SUBGAMEN_PartsInfoWinChangeChara(s32 chara)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    if (work->chara != chara) {
        work->cursor = 0;
    }
    work->chara = chara;
    work->redraw = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_PartsInfoWinParamDispON_OFF.c */
void SUBGAMEN_PartsInfoWinParamDispON_OFF(u8 on)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->unk34 = on;
}

/* from ovl/sub/work/recovered/SUBGAMEN_PartsInfoWinSetCursor.c */
void SUBGAMEN_PartsInfoWinSetCursor(s8 cursor)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->cursor = cursor;
}

/* from ovl/sub/work/n033/SUBGAMEN_PartsInfoWinGetInfo.c */
/* Returns the window's result, the selected slot and the item equipped there on the current unit (party MS, or stock MS when chara is negative). */
void SUBGAMEN_PartsInfoWinGetInfo(PartsInfoWinInfo *info)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;
    s32 no;

    info->result = work->result;
    info->slot = work->item[work->cursor];
    if (work->chara >= 0) {
        no = work->chara;
    } else {
        no = -work->chara - 1;
    }
    if (work->chara >= 0) {
        switch (info->slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            info->itemNo = PARTSINFO_GLB->unit[no].weapons[info->slot];
            break;
        case 4:
            info->itemNo = GLB_DATA->unk1DA8[no].unk52[1];
            break;
        case 5:
            info->itemNo = GLB_DATA->unk1DA8[no].unk52[2];
            break;
        case 6:
            info->itemNo = GLB_DATA->unk1DA8[no].unk52[3];
            break;
        case 7:
            info->itemNo = GLB_DATA->unk1DA8[no].unk52[4];
            break;
        case 8:
            info->itemNo = GLB_DATA->unk1DA8[no].unk52[5];
            break;
        }
    } else {
        switch (info->slot) {
        case 0:
        case 1:
        case 2:
        case 3:
            info->itemNo = PARTSINFO_GLB->stock[no].weapons[info->slot];
            break;
        case 4:
            info->itemNo = GLB_DATA->unkBD8[no].unk20[1];
            break;
        case 5:
            info->itemNo = GLB_DATA->unkBD8[no].unk20[2];
            break;
        case 6:
            info->itemNo = GLB_DATA->unkBD8[no].unk20[3];
            break;
        case 7:
            info->itemNo = GLB_DATA->unkBD8[no].unk20[4];
            break;
        case 8:
            info->itemNo = GLB_DATA->unkBD8[no].unk20[5];
            break;
        }
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_PartsInfoWinSuspendON.c */
void SUBGAMEN_PartsInfoWinSuspendON(void)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->unk2 = 1;
}

/* from ovl/sub/work/n033/SUBGAMEN_PartsInfoWinSuspendOFF.c */
/* Resumes the parts info window after a suspend and clears its result. */
void SUBGAMEN_PartsInfoWinSuspendOFF(void)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    if (work->suspend != 0) {
        work->state = 1;
    }
    work->unk2 = 0;
    work->result = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_PartsInfoWinClose.c */
void SUBGAMEN_PartsInfoWinClose(void)
{
    PartsInfoWinWork *work = (PartsInfoWinWork *)D_006C44A0->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_PartsInfoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_PartsInfoWinIsEnd(void)
{
    return D_006C44A0 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_PartsInfoWinReset.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_PartsInfoWinReset(void)
{
    if (D_006C44A0 != NULL) {
        func_00693988();
        SYS_DelTask(D_006C44A0);
        D_006C44A0 = NULL;
    }
}

/* from ovl/sub/work/n033/func_00692700.c */
/* Sets up the parts info window's frame and its contents drawing from the task's position and camera. */
void func_00692700(void)
{
    WinDrawInitParam init;
    PartsInfoWinWork *work;

    work = (PartsInfoWinWork *)D_006C44A0->state;
    D_006C4460.unk0 = work->camera;
    D_006C4460.unk4 = 0x2AB;
    D_006C4460.unk8 = work->x;
    D_006C4460.unkC = work->y;
    D_006C4460.unk10 = 0xF7;
    D_006C4460.unk14 = 0xF2;
    D_006C4460.unk1C = 0xFF;
    D_006C4460.unk18 = 0xFF;
    D_006C4460.unk20 = work->unk18;
    D_006C4460.unk24 = 0;
    D_006C4460.unk28 = 0;
    D_006C4460.unk2C = 0;
    D_006C4460.unk30 = 0;
    D_006C4460.unk34 = 0;
    D_006C4460.unk38 = D_006C43F8;
    D_006C4460.unk3C = D_006C4440;
    WIN_NormalDrawInit(&D_006C4460);
    init.unk0 = work->camera;
    init.unk4 = 0x2B0;
    init.unk8 = 0xF7;
    init.unkC = 0xF2;
    init.unk10 = 0xD;
    init.unk14 = D_006A8610;
    init.unk18 = 0;
    init.unk1C = D_006A84F8;
    init.unk20 = (s32)D_006A85B0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/recovered/func_00692810.c */
/* Parts info window task: lists the unit's body parts and weapons (names or spec strings), handles cursor/confirm/cancel input and the "not in party" warning. */
void func_00692810(Task *task)
{
    WinDrawParam param;
    u16 parts[2];
    s32 rowY[12];
    s32 rowH[12];
    PartsInfoWinWork *work;
    s32 no;
    s32 y;
    s32 rowCount;
    s32 used;
    s32 i;
    s32 j;
    u8 size;
    s32 itemNo;
    s32 alpha;
    s32 top;
    s32 rowTop;
    s32 oldCamera;
    s32 primId;
    s32 rows;
    B3d2DDrawPrim *prim;
    B3d2DDrawQuad *quad;
    B3dRGBA *colors;

    work = (PartsInfoWinWork *)task->state;
    if (work->chara >= 0) {
        no = work->chara;
    } else {
        no = -work->chara - 1;
    }

    y = 0;
    rowCount = 0;
    used = 0;
    for (i = 0; i < 4; i++) {
        if (work->chara >= 0) {
            if (PARTSINFO_GLB->unit[no].weapons[i] == 0xFFFF) {
                break;
            }
            size = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[PARTSINFO_GLB->unit[no].weapons[i]].unk20].unk1;
        } else {
            if (PARTSINFO_GLB->stock[no].weapons[i] == 0xFFFF) {
                break;
            }
            size = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[PARTSINFO_GLB->stock[no].weapons[i]].unk20].unk1;
        }
        rowY[rowCount] = y;
        used += size;
        rowH[rowCount] = size * 0x18;
        work->item[rowCount] = i;
        y += size * 0x18;
        rowCount++;
    }
    if (used < 4) {
        rowY[rowCount] = y;
        rowH[rowCount] = (4 - used) * 0x18;
        work->item[rowCount] = i;
        y += (4 - used) * 0x18;
        rowCount++;
    }
    for (i = 0; i < 5; i++) {
        rowY[rowCount] = y;
        rowH[rowCount] = 0x18;
        work->item[rowCount] = i + 4;
        y += 0x18;
        rowCount++;
    }

    if (work->redraw != 0) {
        if (work->suspend != 0) {
            if (work->unk6 != 0) {
                SUBGAMEN_WarningWinClose();
                SUBGAMEN_PartsInfoWinSuspendOFF();
                work->unk6 = 0;
            }
            if (work->chara >= 0) {
                for (i = 0; i < 6; i++) {
                    if (GLB_DATA->unkB89[i] != 0xFF && GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0 == work->chara) {
                        if (func_0((u8)i) == 0) {
                            parts[1] = 0xFFFF;
                            parts[0] = no;
                            SUBGAMEN_WarningWinOpen(0x25, parts);
                            work->unk2 = 1;
                            work->state = 2;
                            work->unk6 = 1;
                        }
                        break;
                    }
                }
            }
        }
        work->redraw = 0;
    }

    switch (work->state) {
    case 0:
        if (work->suspend != 0) {
            work->state = 1;
        } else {
            work->state = 2;
        }
        break;
    case 1:
        if (sys_padRepeat[0] & 0x1000) {
            if (work->cursor != 0 || (sys_padTrig[0] & 0x1000)) {
                work->cursor = (work->cursor + rowCount - 1) % rowCount;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padRepeat[0] & 0x4000) {
            if (work->cursor != rowCount - 1 || (sys_padTrig[0] & 0x4000)) {
                work->cursor = (work->cursor + 1) % rowCount;
                SNDDRV_StartSound(0xFC);
            }
        } else if (sys_padTrig[0] & 0x20) {
            work->state = work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            work->result = 1;
            work->state = 2;
            SNDDRV_StartSound(0xFD);
        } else if (sys_padTrig[0] & 0x800) {
            if (work->unk6 == 0) {
                work->result = 10;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            }
        }
        break;
    case 2:
        if (work->unk6 != 0 && (sys_padTrig[0] & 0x60)) {
            SUBGAMEN_WarningWinClose();
            work->result = 2;
            work->unk2 = 0;
            work->unk6 = 0;
        }
        break;
    }

    if ((s8)work->unk2 == 1) {
        if ((s8)work->unk1 > 0) {
            work->unk1--;
        }
        work->unk3 = 0x20;
    } else {
        if ((s8)work->unk1 < 4) {
            work->unk1++;
        }
        work->unk3 = ((s8)work->unk3 + 1) % 64;
    }
    if (work->state == 2) {
        work->unk3 = 0x20;
    }

    alpha = (s8)work->unk1 * 0x7F / 4 + 0x80;
    D_006C4460.unk18 = alpha;
    WIN_NormalDraw(&D_006C4460);
    param.unk0 = 0x2B0;
    param.unk4 = 0xD;
    param.unk8 = work->x;
    param.unkC = work->y;
    param.unk10 = 0xF7;
    param.unk14 = 0xF2;
    param.unk1C = 0xFF;
    param.unk18 = alpha;
    param.unk20 = work->unk18;
    param.unk24 = D_006A84F8;
    param.unk38 = D_006A8610;
    param.unk28 = (s32)D_006A85B0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    WIN_Draw(&param);
    if (work->state == 4) {
        SUBGAMEN_PartsInfoWinReset();
        return;
    }

    prim = B3D_Get2DDrawPrim(0x2BC);
    colors = (B3dRGBA *)(D_006A85B0 + 0x3C);
    if (work->suspend != 0) {
        s32 cursor = work->cursor;
#ifdef __mips__
        /* Keep the cursor inputs ready before setting up the animation call. */
        __asm__("" : : "r"(work->y) : "$4");
#endif
        quad = (B3d2DDrawQuad *)prim;
        rowTop = rowY[cursor] + 0x1A;
        top = work->y + rowTop;
        quad->y[1] = quad->y[0] = top;
        quad->y[3] = quad->y[2] = top + rowH[work->cursor];
        WIN_CursorAnim(0x2BC, colors, (s8)work->unk3, alpha);
    } else {
        prim->unk8 &= 0xFFFE;
    }

    FSF_SetDispArea(work->x, work->y, 0xF7, 0xF2, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(work->unk18 + 1);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    oldCamera = FSF_ChangeCamera(work->camera);

    MOVE_FOCUS(8.0f, 5.0f);
    if (work->unk34 == 0) {
        FSF_Print("BODY");
    } else {
        FSF_Print("Specs");
    }
    MOVE_FOCUS(8.0f, 125.0f);
    FSF_Print("R-SLD");
    MOVE_FOCUS(8.0f, 149.0f);
    FSF_Print("L-SLD");
    MOVE_FOCUS(8.0f, 173.0f);
    FSF_Print("R-ARM");
    MOVE_FOCUS(8.0f, 197.0f);
    FSF_Print("L-ARM");
    MOVE_FOCUS(8.0f, 221.0f);
    FSF_Print("LEGS");

    if (work->chara >= 0) {
        if (work->unk34 == 0) {
            if (GLB_DATA->unk1DA8[no].unk52[0] != 0xFFFF) {
                MOVE_FOCUS(66.0f, 5.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[1]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[2]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[3]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[4]]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[5]]);
            }
        } else {
            MOVE_FOCUS(56.0f, 5.0f);
            FSF_Print("MEL RNG AMR SPD HP  SP");
            if (GLB_DATA->unk1DA8[no].unk52[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[1])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[2])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[3])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[4])]);
            }
            if (GLB_DATA->unk1DA8[no].unk52[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unk1DA8[no].unk52[5])]);
            }
        }
    } else {
        if (work->unk34 == 0) {
            if (GLB_DATA->unkBD8[no].unk20[0] != 0xFFFF) {
                MOVE_FOCUS(66.0f, 5.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[1]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[2]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[4]]);
            }
            if (GLB_DATA->unkBD8[no].unk20[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", &GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[5]]);
            }
        } else {
            MOVE_FOCUS(56.0f, 5.0f);
            FSF_Print("MEL RNG AMR SPD HP  SP");
            if (GLB_DATA->unkBD8[no].unk20[1] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 125.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[1])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[2] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 149.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[2])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[3] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 173.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[3])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[4] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 197.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[4])]);
            }
            if (GLB_DATA->unkBD8[no].unk20[5] != 0xFFFF) {
                MOVE_FOCUS(56.0f, 221.0f);
                FSF_Print("%s", partsParamStr[func_006939C0(GLB_DATA->unkBD8[no].unk20[5])]);
            }
        }
    }

    used = 0;
    primId = 0x2B8;
    for (i = 0; i < 3; i++) {
        B3D_Get2DDrawPrim(i + 0x2B8)->unk2E = 0;
    }
    for (i = 0; i < 4; i++) {
        top = used * 0x18 + 0x1D;
        if (work->chara >= 0) {
            itemNo = PARTSINFO_GLB->unit[no].weapons[i];
            if (itemNo == 0xFFFF) {
                continue;
            }
        } else {
            itemNo = PARTSINFO_GLB->stock[no].weapons[i];
        }
        if (itemNo == 0xFFFF) {
            continue;
        }
        size = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20].unk1;
        rows = size - 1;
        top += rows * 0xC;
        for (j = 0; j < rows; j++) {
            if (primId >= 0x2BB) {
                break;
            }
            primId++;
        }
        if (primId < 0x2BB) {
            B3D_Get2DDrawPrim(primId++)->unk2E = 0xC3;
        }
        MOVE_FOCUS(56.0f, top);
        if (work->chara >= 0) {
            if (work->unk34 == 0) {
                FSF_Print("%s", &GLB_DATA->unk22FC[PARTSINFO_GLB->unit[no].weapons[i]]);
            } else {
                FSF_Print("%s", partsParamStr[func_006939C0(PARTSINFO_GLB->unit[no].weapons[i])]);
            }
        } else {
            if (work->unk34 == 0) {
                FSF_Print("%s", &GLB_DATA->unk22FC[PARTSINFO_GLB->stock[no].weapons[i]]);
            } else {
                FSF_Print("%s", partsParamStr[func_006939C0(PARTSINFO_GLB->stock[no].weapons[i])]);
            }
        }
        used += size;
    }

    MOVE_FOCUS(10.0f, 54.0f);
    FSF_Print("OPT");
    MOVE_FOCUS(2.0f, 79.0f);
    FSF_Print("[%d/4]", used);
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n035/func_00693988.c */
/* Unlinks the 2D draw prims 0x2AB-0x2BC used by the weapon select window. */
void func_00693988(void)
{
    s32 prim;

    for (prim = 0x2AB; prim < 0x2BD; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/n035/func_006939C0.c */
/* Converts an item number to its index in the parts/weapon name table (two ranges with different offsets). */
s32 func_006939C0(u16 itemNo)
{
    if (itemNo < 0x15F) {
        return itemNo - 0x27;
    }
    return itemNo - 0x7A;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectArmWinInit.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_SelectArmWinInit(void)
{
    SUBGAMEN_KakuninWinInit();
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectArmWinOpen.c */
/* Opens the auto-equip window: a confirmation window with three choices. */
void SUBGAMEN_SelectArmWinOpen(void)
{
    KakuninWinParam param;

    param.unk0 = kakuninMsgStr[0];
    param.choice[0] = D_006A8620[0];
    param.choice[1] = D_006A8620[1];
    param.choice[2] = D_006A8620[2];
    param.choiceCount = 3;
    param.msg16 = NULL;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/sub/work/port/SUBGAMEN_SelectArmWinClose.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_SelectArmWinClose(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/sub/work/port/SUBGAMEN_SelectArmWinGetInfo.c */
/* Gets the auto-equip window's result and type; result 1 in a type 2 window is reported as 2. */
void SUBGAMEN_SelectArmWinGetInfo(KakuninWinInfo *out)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 2) {
        info.result = 2;
    }
    out->result = info.result;
    out->type = info.type;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectArmWinIsEnd.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_SelectArmWinIsEnd(void)
{
    SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/sub/work/port/SUBGAMEN_SelectArmWinReset.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_SelectArmWinReset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/sub/work/port/SUBGAMEN_SelectBusoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectBusoWinInit(void)
{
    D_006C50D0 = NULL;
}

/* from ovl/sub/work/n035/SUBGAMEN_SelectBusoWinOpen.c */
/* Opens the weapon select window: lists the owned, unequipped weapons of every category and sets up the cursor. */
void SUBGAMEN_SelectBusoWinOpen(void)
{
    u16 first[9] = { 531, 550, 562, 477, 503, 457, 446, 435, 412 };
    u16 last[9] = { 549, 561, 572, 502, 530, 476, 456, 445, 434 };
    s32 top;
    s32 cursor;
    SelectBusoWinWork *work;
    s32 count;
    s32 i;
    u16 item;
    u8 left;

    if (D_006C50D0 != NULL) {
        work = (SelectBusoWinWork *)D_006C50D0->state;
        work->state = 1;
        work->result = -1;
        work->loading = 0;
        return;
    }
    D_006C50D0 = SYS_RgstTask(func_006941C8, sizeof(SelectBusoWinWork), 0xFD);
    if (D_006C50D0 == NULL) {
        PS2_SysError2("SUBGAMEN_SELECT_BUSO_WIN_OPEN::RGST TASK FAILED\n");
    }
    count = 0;
    for (i = 0; i < 9; i++) {
        for (item = first[i]; item <= last[i]; item++) {
            /* weapon items whose equip record is usable, with at least one copy not equipped */
            if (GLB_DATA->unk22FC[item].unk1F == 1 && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C != 0xFF) {
                left = GLB_DATA->unk7B2[item] - SUBGAMEN_SelectBusoGetBusoUseNum(item);
                if (left != 0) {
                    D_006C44A8[count] = item;
                    count++;
                }
            }
        }
    }
    for (i = 0; i < count; i++) {
        D_006C4C58[i] = GLB_DATA->unk7B2[D_006C44A8[i]] - SUBGAMEN_SelectBusoGetBusoUseNum(D_006C44A8[i]);
    }
    for (i = count; i < 0x3D7; i++) {
        D_006C44A8[i] = 0xFFFF;
        D_006C4C58[i] = 0;
    }
    work = (SelectBusoWinWork *)D_006C50D0->state;
    work->pad.unk0 = 10;
    work->fade = 4;
    work->x = 0x101;
    work->y = 0x38;
    work->result = -1;
    work->camera = 3;
    work->state = 0;
    work->cursorAnim = 0;
    work->closing = 0;
    work->loading = 0;
    if (count >= work->pad.unk0) {
        work->pad.unk2 = count;
    } else {
        work->pad.unk2 = work->pad.unk0;
    }
    if (count == 0) {
        work->pad.unk2 = work->pad.unk0 = 1;
    } else {
        work->pad.unk2 = count;
        if (count > 10) {
            work->pad.unk0 = 10;
        } else {
            work->pad.unk0 = count;
        }
    }
    if (GLB_DATA->unk22577 == 0) {
        work->pad.unk8 = work->pad.cursor = work->pad.unk4 = work->pad.unk6 = 0;
    } else {
        top = (s16)GLB_DATA->unk22D08[0];
        cursor = (s16)GLB_DATA->unk22D08[1];
        WINCMN_CursorPosShusei1(&top, &cursor, work->pad.unk0, work->pad.unk2);
        GLB_DATA->unk22D08[0] = top;
        GLB_DATA->unk22D08[1] = cursor;
        work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22D08[0];
        work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22D08[1];
    }
    D_006C5118 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectBusoWinSuspendON.c */
void SUBGAMEN_SelectBusoWinSuspendON(void)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_006C50D0->state;

    work->closing = 1;
}

/* from ovl/sub/work/n035/SUBGAMEN_SelectBusoWinSuspendOFF.c */
/* Resumes the weapon select window: clears the result and goes back to the input state. */
void SUBGAMEN_SelectBusoWinSuspendOFF(void)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_006C50D0->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}

/* from ovl/sub/work/n035/SUBGAMEN_SelectBusoWinDispOFF.c */
/* Hides the weapon select window and puts its task in the hidden state. */
void SUBGAMEN_SelectBusoWinDispOFF(void)
{
    SelectBusoWinWork *work;

    D_006C5118 = 1;
    work = (SelectBusoWinWork *)D_006C50D0->state;
    work->state = 2;
}

/* from ovl/sub/work/n035/SUBGAMEN_SelectBusoWinDispOn.c */
/* Shows the weapon select window again. */
void SUBGAMEN_SelectBusoWinDispOn(void)
{
    D_006C5118 = 0;
}

/* from ovl/sub/work/n035/SUBGAMEN_SelectBusoWinClose.c */
/* Closes the weapon select window and remembers the cursor position if that option is on. */
void SUBGAMEN_SelectBusoWinClose(void)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_006C50D0->state;

    work->state = 4;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22D08[0] = work->pad.unk6;
        GLB_DATA->unk22D08[1] = work->pad.cursor;
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SelectBusoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SelectBusoWinIsEnd(void)
{
    return D_006C50D0 == NULL;
}

/* from ovl/sub/work/n035/SUBGAMEN_SelectBusoWinGetInfo.c */
/* Returns the window's result (info[0]) and the item number under the cursor (info[1]). */
void SUBGAMEN_SelectBusoWinGetInfo(s32 *info)
{
    SelectBusoWinWork *work = (SelectBusoWinWork *)D_006C50D0->state;

    info[0] = work->result;
    info[1] = D_006C44A8[work->pad.unk6 + work->pad.cursor];
}

/* from ovl/sub/work/port/SUBGAMEN_SelectBusoWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectBusoWinReset(void)
{
    if (D_006C50D0 != NULL) {
        if (((InfowWork *)D_006C50D0->state)->state != 0) {
            func_006949D0();
        }
        SYS_DelTask(D_006C50D0);
        D_006C50D0 = NULL;
    }
}

/* from ovl/sub/work/n036/func_00694048.c */
/* Sets up the weapon select window's list panel (scrolling when the list is longer than the window) and its frame. */
void func_00694048(void)
{
    WinDrawInitParam init;
    SelectBusoWinWork *work;

    work = (SelectBusoWinWork *)D_006C50D0->state;
    D_006C50D8.unk0 = work->camera;
    D_006C50D8.unk4 = 0x58F;
    D_006C50D8.unk8 = 8;
    D_006C50D8.unkC = 0x38;
    D_006C50D8.unk10 = 0xF7;
    D_006C50D8.unk14 = 0x127 - (10 - work->pad.unk0) * 0x18;
    D_006C50D8.unk1C = 0xFF;
    D_006C50D8.unk18 = 0xFF;
    D_006C50D8.unk20 = 0xA8;
    D_006C50D8.unk24 = 0x25;
    D_006C50D8.unk28 = 0xF0;
    D_006C50D8.unk2C = work->pad.unk0;
    D_006C50D8.unk30 = work->pad.unk2;
    D_006C50D8.unk34 = 0;
    D_006C50D8.unk38 = D_006C5030;
    D_006C50D8.unk3C = D_006C50B0;
    if (work->pad.unk0 < work->pad.unk2) {
        WIN_ScrollDrawInit(&D_006C50D8);
    } else {
        WIN_NormalDrawInit(&D_006C50D8);
    }
    init.unk0 = work->camera;
    init.unk4 = 0x597;
    init.unk8 = 0xF7;
    init.unkC = 0x127 - (10 - work->pad.unk0) * 0x18;
    init.unk10 = 0xD;
    init.unk14 = D_006A8738;
    init.unk18 = (s32)D_006A8630;
    init.unk1C = D_006A8640;
    init.unk20 = (s32)D_006A86F8;
    init.unk24 = (s32)D_006A8658;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n036/func_006941C8.c */
/* Task of the weapon select window: handles the list input and draws the frame, the item list with counts and the cursor. */
void func_006941C8(Task *task)
{
    WinDrawParam param;
    WinCursorParam cursor;
    SelectBusoWinWork *work;
    B3d2DDrawPrim *prim;
    s32 ret;
    u16 item;
    s32 index;
    s32 alpha;
    s32 i;
    s32 last;
    s32 primNo;
    s32 prevCamera;
    s32 line;
    s32 n;
    B3d2DDrawPrim *hidden;
    u8 gray;

    work = (SelectBusoWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00694048();
        SUBGAMEN_SobiSetUpWinChangeSelectPiece(D_006C44A8[work->pad.unk6 + work->pad.cursor]);
        work->state = 1;
        break;
    case 1:
        item = D_006C44A8[work->pad.unk6 + work->pad.cursor];
        if (work->loading == 0) {
            ret = WIN_PadNyuryoku1(&work->pad);
        } else {
            ret = -1;
        }
        SUBGAMEN_TokushuInfoWinChangeItem2(item);
        if (item != D_006C44A8[work->pad.unk6 + work->pad.cursor]) {
            SUBGAMEN_SobiSetUpWinChangeSelectPiece(D_006C44A8[work->pad.unk6 + work->pad.cursor]);
        }
        if (ret == 1 || work->loading == 1) {
            index = work->pad.unk6 + work->pad.cursor;
            if (D_006C44A8[index] != 0xFFFF) {
                if (D_006C4C58[index] != 0) {
                    work->loading = 1;
                    if (SUBGAMEN_SobiSetUpWinIsLoadPiece() == 0) {
                        work->loading = 0;
                        SUBGAMEN_SobiSetUpWinSetCenterCursorXY();
                        work->result = 1;
                        work->state = 2;
                        SNDDRV_StartSound(0xFD);
                    }
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (ret == 2) {
            SUBGAMEN_SobiSetUpWinChangeSelectPiece(0xFFFF);
            work->state = 2;
            work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (ret == 3) {
            SNDDRV_StartSound(0xFD);
            if (work->x == 8) {
                work->x = 0x101;
            } else {
                work->x = 8;
            }
        }
        break;
    case 2:
        break;
    case 4:
        SUBGAMEN_SelectBusoWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    if (D_006C5118 == 0) {
        alpha = work->fade * 127 / 4 + 0x80;
        ((s32 (*)(s32, s32, s32, s32, s32))FSF_SetDispArea)(work->x, work->y, 0xF7, (u16)(0x127 - (10 - work->pad.unk0) * 0x18), 0);
        gray = alpha;
        primNo = 0x59A;
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority(0xAA);
        prevCamera = FSF_ChangeCamera(work->camera);
        FSF_SetFontColor(alpha * 0x5E / 255, alpha * 0xD9 / 255, alpha * 0x91 / 255, 0xFF);
        FSF_MoveFocus(1, 6.0f, 5.0f);
        FSF_Print("\201\242"); /* triangle */
        FSF_SetFontColor(gray, gray, gray, 0xFF);
        FSF_Print(" button: Switch window position");
        param.unk0 = 0x597;
        param.unk4 = 0xD;
        param.unk8 = work->x;
        param.unkC = work->y;
        param.unk10 = 0xF7;
        param.unk14 = 0x127 - (10 - work->pad.unk0) * 0x18;
        param.unk18 = alpha;
        param.unk1C = 0xFF;
        param.unk20 = 0xA8;
        param.unk24 = D_006A8640;
        param.unk28 = (s32)D_006A86F8;
        param.unk2C = (s32)D_006A8658;
        param.unk30 = 0;
        param.unk38 = D_006A8738;
        param.unk34 = (s32)D_006A8630;
        WIN_Draw(&param);
        line = 0;
        last = work->pad.unk6 + 9;
        for (i = work->pad.unk6; i <= last; i++) {
            if (D_006C44A8[i] == 0xFFFF) {
                prim = B3D_Get2DDrawPrim(primNo);
                primNo++;
                prim->unk8 &= ~1;
            } else {
                prim = B3D_Get2DDrawPrim(primNo);
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[D_006C44A8[i]].unk1E + 0xC]];
                if (D_006C4C58[i] != 0) {
                    FSF_SetFontColor(gray, gray, gray, 0xFF);
                    FSF_MoveFocus(1, 31.0f, line * 0x18 + 0x2A);
                    FSF_Print("%s", &GLB_DATA->unk22FC[D_006C44A8[i]]);
                    FSF_FlagOn(0x8000);
                    FSF_SetRegion(0xC6, 0x1E, 1);
                    FSF_MoveFocus(1, 198.0f, line * 0x18 + 0x2A);
                    FSF_PrintNum(D_006C4C58[i], 0x4000);
                    FSF_SetRegion(0, 0, 0);
                    FSF_FlagOff(0x8000);
                } else {
                    prim->color.r >>= 1;
                    prim->color.g >>= 1;
                    prim->color.b >>= 1;
                    FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
                    FSF_MoveFocus(1, 31.0f, line * 0x18 + 0x2A);
                    FSF_Print("%s", &GLB_DATA->unk22FC[D_006C44A8[i]]);
                    FSF_FlagOn(0x8000);
                    FSF_MoveFocus(1, 210.0f, line * 0x18 + 0x2A);
                    FSF_Print("-");
                    FSF_FlagOff(0x8000);
                }
                primNo++;
                line++;
            }
        }
        D_006C50D8.unk8 = work->x;
        D_006C50D8.unk18 = alpha;
        D_006C50D8.unk34 = work->pad.unk6;
        if (work->pad.unk0 < work->pad.unk2) {
            WIN_ScrollDraw(&D_006C50D8);
        } else {
            WIN_NormalDraw(&D_006C50D8);
        }
        cursor.prim = 0x599;
        cursor.x = work->x;
        cursor.y = work->y;
        cursor.w = 0xF7;
        cursor.h = 0x127 - (10 - work->pad.unk0) * 0x18;
        cursor.alpha = alpha;
        cursor.cursor = work->pad.cursor;
        cursor.lineHeight = 0x18;
        cursor.anim = work->cursorAnim;
        cursor.unk24 = D_006A8716;
        WIN_DrawCursor1(&cursor);
        FSF_ChangeCamera(prevCamera);
    } else {
        for (n = 0x597; n < 0x5A4; n++) {
            hidden = B3D_Get2DDrawPrim(n);
            hidden->unk8 &= ~1;
        }
        for (n = 0; n < 0xB; n++) {
            hidden = B3D_Get2DDrawPrim(n + 0x58F);
            hidden->unk8 &= ~1;
        }
    }
}

/* from ovl/sub/work/n036/func_006949D0.c */
/* Unlinks the weapon select window's 2D prims: the list panel (with or without scroll bar) and the frame. */
void func_006949D0(void)
{
    SelectBusoWinWork *work;
    s32 i;
    s32 end;

    work = (SelectBusoWinWork *)D_006C50D0->state;
    end = 0x594;
    if (work->pad.unk0 < work->pad.unk2) {
        end = 0x597;
    }
    for (i = 0x58F; i < end; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
    for (i = 0x597; i < 0x5A4; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/n036/SUBGAMEN_SelectBusoGetBusoUseNum.c */
/* Counts how many weapon slots of the party's mobile suits hold the given item. */
s32 SUBGAMEN_SelectBusoGetBusoUseNum(u16 item)
{
    s32 count;
    s32 member;
    u8 slot;

    count = 0;
    if (item == 0xFFFF) {
        return 0;
    }
    for (member = 0; member < 6; member++) {
        if (GLB_DATA->unkB89[member] != 0xFF) {
            for (slot = 0; slot < 6; slot++) {
                if (item == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0].unk22[slot].part) {
                    count++;
                }
            }
        }
    }
    return count;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectCharaWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectCharaWinInit(void)
{
    D_006C5120 = NULL;
}

/* from ovl/sub/work/n037/SUBGAMEN_SelectCharaWinOpen.c */
/* Opens the character select window for an item (mode 0/1) or a skill (other modes) and looks up its target type. */
void SUBGAMEN_SelectCharaWinOpen(s32 mode, u8 charaNo, u16 itemNo)
{
    SelectCharaWinWork *work;
    s8 *flag;
    s32 i;

    if (D_006C5120 != NULL) {
        work = (SelectCharaWinWork *)D_006C5120->state;
        work->state = 2;
        work->result = -1;
        return;
    }
    D_006C5120 = SYS_RgstTask(func_00694EE8, sizeof(SelectCharaWinWork), 0xFD);
    if (D_006C5120 == NULL) {
        PS2_SysError2("SUBGAMEN_SELECT_CHARAWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (SelectCharaWinWork *)D_006C5120->state;
    work->mode = mode;
    work->state = 0;
    work->unk18 = 0;
    work->unk3 = 0;
    work->unk1 = 0;
    work->unk2 = 4;
    work->zeneiNum = WINCMN_GetZeneiNum();
    work->koeiNum = WINCMN_GetKoeiNum();
    work->charaNo = charaNo;
    work->result = -1;
    work->itemNo = itemNo;
    work->unk4 = 0;
    work->unk1C = 0;
    work->cursor = 0;
    for (i = 5, flag = &work->disabled[5]; i >= 0; i--) {
        *flag-- = -1;
    }
    if (work->mode < 2) {
        work->target = GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk2;
    } else {
        work->target = GLB_DATA->unk116D8[itemNo].unk1B;
    }
    work->camera = 3;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectCharaWinSuspendON.c */
void SUBGAMEN_SelectCharaWinSuspendON(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;

    work->unk18 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectCharaWinSuspendOFF.c */
void SUBGAMEN_SelectCharaWinSuspendOFF(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;

    work->state = 1;
    work->unk18 = 0;
    work->result = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectCharaWinClose.c */
void SUBGAMEN_SelectCharaWinClose(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;

    work->state = 4;
}

/* from ovl/sub/work/n037/SUBGAMEN_SelectCharaWinGetInfo.c */
/* Returns the window's result followed by the selected party slots (the cursor slot, or every enabled slot for all-target items), ended by -1. */
void SUBGAMEN_SelectCharaWinGetInfo(s32 *info)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;
    s32 i;
    s32 count;

    info[0] = work->result;
    if ((u32)(work->target - 2) < 2) {
        info[1] = work->cursor;
        info[2] = -1;
        return;
    }
    count = 0;
    for (i = 0; i < work->zeneiNum + work->koeiNum; i++) {
        if (work->disabled[i] == 0) {
            info[1 + count] = i;
            count++;
        }
    }
    info[1 + count] = -1;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectCharaWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SelectCharaWinIsEnd(void)
{
    return D_006C5120 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectCharaWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectCharaWinReset(void)
{
    if (D_006C5120 != NULL) {
        if (((InfowWork *)D_006C5120->state)->state != 0) {
            func_00695D58();
        }
        SYS_DelTask(D_006C5120);
        D_006C5120 = NULL;
    }
}

/* from ovl/sub/work/n037/func_00694E00.c */
/* Creates the draw prims of the character select window's numbered rows. */
void func_00694E00(s32 rows)
{
    WinDrawInitParam init;
    s32 prim;
    s32 i;

    init.unk0 = ((SelectCharaWinWork *)D_006C5120->state)->camera;
    init.unk8 = 0x150;
    init.unkC = 0x28;
    init.unk10 = 0xB;
    init.unk14 = D_006A8888;
    init.unk18 = (s32)D_006A8748;
    init.unk1C = D_006A8798;
    init.unk20 = (s32)D_006A8808;
    init.unk24 = (s32)D_006A8868;
    init.unk28 = 0;
    prim = 0x540;
    for (i = 0; i < rows; i++) {
        init.unk4 = prim;
        WIN_DrawInit(&init);
        WINCMN_SetUVWH_NO(D_006A8748, prim + 7, i + 1, 1);
        prim += 0xB;
    }
}

/* from ovl/sub/work/n038/func_00694EE8.c */
/* Character select window task: marks which party members the item/skill can target, handles the cursor and confirm/cancel, and draws one row per member (MS name, pilot name, status, HP, TP) with the selection highlights. */
void func_00694EE8(Task *task)
{
    WinDrawParam param;
    s8 msJyotai[16];
    s8 charJyotai[16];
    s32 msParam[8];
    SelectCharaWinWork *work;
    s32 total;
    s32 count;
    s32 i;
    s32 bright;
    s32 oldCamera;
    s32 offset;
    s32 offset2;
    B3d2DDrawPrim *prim;
    B3d2DQuadPrim *quad;

    work = (SelectCharaWinWork *)task->state;
    count = 0;
    total = work->zeneiNum + work->koeiNum;
    if (work->mode < 2) {
        for (i = 0; i < total; i++) {
            work->disabled[i] = SubWinNaibu_SelectItemTaishoChk(work->itemNo, i);
            if (work->disabled[i] == 0) {
                count++;
            }
        }
    } else {
        for (i = 0; i < total; i++) {
            work->disabled[i] = SubWinNaibu_SelectTechTaishoChk(work->charaNo, work->itemNo, i);
            if (work->disabled[i] == 0) {
                count++;
            }
        }
    }

    switch (work->state) {
    case 0:
        func_00694E00(total);
        work->state = 1;
        break;
    case 2:
        break;
    case 1:
        if ((u32)(work->target - 2) < 2) {
            if ((sys_padRepeat[0] & 0x1000) && work->unk1C == 0) {
                if (work->cursor != 0 || (sys_padTrig[0] & 0x1000)) {
                    if (total >= 2 && count != 0) {
                        work->cursor = (work->cursor + total - 1) % total;
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if ((sys_padRepeat[0] & 0x4000) && work->unk1C == 0) {
                if (work->cursor != total - 1 || (sys_padTrig[0] & 0x4000)) {
                    if (total >= 2 && count != 0) {
                        work->cursor = (work->cursor + 1) % total;
                        SNDDRV_StartSound(0xFC);
                    }
                }
            } else if (sys_padTrig[0] & 0x20) {
                work->state = 2;
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                if (count == 0) {
                    work->state = 2;
                    work->result = 2;
                    SNDDRV_StartSound(0xFD);
                } else if (work->disabled[work->cursor] == 0) {
                    work->unk4 = 0;
                    work->state = 2;
                    work->result = 1;
                    work->unk1C = 1;
                    work->selected[0] = work->cursor;
                    SNDDRV_StartSound(0x124);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else {
            if (sys_padTrig[0] & 0x20) {
                work->state = 2;
                work->result = 2;
                SNDDRV_StartSound(0xFE);
            } else if (sys_padTrig[0] & 0x40) {
                if (count == 0) {
                    work->state = 2;
                    work->result = 2;
                } else {
                    work->result = 1;
                    work->state = 2;
                    work->unk1C = 1;
                    work->unk4 = 0;
                    for (i = 0; i < total; i++) {
                        work->selected[i] = work->disabled[i];
                    }
                    SNDDRV_StartSound(0x124);
                }
            }
        }
        break;
    }

    if (work->unk18 == 1) {
        if ((s8)work->unk2 > 0) {
            work->unk2--;
        }
        work->unk3 = 0x20;
    } else {
        if ((s8)work->unk2 < 4) {
            work->unk2++;
        }
        work->unk3 = ((s8)work->unk3 + 1) % 64;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectCharaWinReset();
        return;
    }

    bright = (s8)work->unk2 * 127 / 4 + 0x80;
    param.unk4 = 0xB;
    param.unk8 = D_006A8898[(s8)work->mode].x;
    param.unk10 = 0x150;
    param.unk14 = 0x28;
    param.unk18 = bright;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = D_006A8798;
    param.unk28 = (s32)D_006A8808;
    param.unk2C = (s32)D_006A8868;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A8748;
    param.unk38 = D_006A8888;
    for (i = 0; i < total; i++) {
        if (Naibu_GetMsJyotaiIjyo(i, msJyotai) >= 2) {
            PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::MS JYOTAI OVER");
        }
        if (Naibu_GetCharJyotaiIjyo(i, charJyotai) >= 2) {
            PS2_SysError2("SUBGAMEN_CHARAPANELDRAWZENEI::CHARA JYOTAI OVER");
        }
        param.unk0 = i * 0xB + 0x540;
        param.unkC = D_006A8898[(s8)work->mode].y + i * 0x2A;
        WIN_Draw(&param);
        FSF_SetDispArea(param.unk8, param.unkC, 0x150, 0x28, 0);
        FSF_SetFont(1);
        FSF_SetCanning(-1);
        FSF_SetPriority(0xA0);
        oldCamera = FSF_ChangeCamera(work->camera);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0, msParam, 0);
        FSF_MoveFocus(1, 46.0f, 4.0f);
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_Print("%s", &GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_MoveFocus(1, 46.0f, 24.0f);
        FSF_SetFontColor(bright * 0x6D / 255, bright * 0xCF / 255, bright * 0xF6 / 255, 0xFF);
        FSF_Print("%s", &GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0]);
        FSF_MoveFocus(1, 173.0f, 4.0f);
        if (msJyotai[0] == -1) {
            FSF_SetFontColor(bright * 0x7A / 255, bright * 0xD4 / 255, bright * 0x7B / 255, 0xFF);
            FSF_Print("\202\147\202\157"); /* "HP" (full width) */
        } else if (msJyotai[0] == 0) {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Acid");
        } else {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Immobile  ");
        }
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_SetRegion(0xF1, 0x1E, 1);
        FSF_MoveFocus(1, 241.0f, 4.0f);
        FSF_PrintNum(msParam[0], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_MoveFocus(1, 281.0f, 4.0f);
        FSF_Print("/");
        FSF_SetRegion(0x129, 0x1E, 1);
        FSF_MoveFocus(1, 297.0f, 4.0f);
        FSF_PrintNum(msParam[1], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_MoveFocus(1, 173.0f, 24.0f);
        if (charJyotai[0] == -1) {
            FSF_SetFontColor(bright * 0x78 / 255, bright * 0xAD / 255, bright * 0xC9 / 255, 0xFF);
            FSF_Print("\202\163\202\157"); /* "TP" (full width) */
        } else if (charJyotai[0] == 4) {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Hurt");
        } else {
            FSF_SetFontColor(bright * 0xFC / 255, bright * 0x39 / 255, bright * 0x39 / 255, 0xFF);
            FSF_Print("Hurt+");
        }
        FSF_SetFontColor(bright, bright, bright, 0xFF);
        FSF_SetRegion(0xF1, 0x1E, 1);
        FSF_MoveFocus(1, 241.0f, 24.0f);
        FSF_PrintNum((s16)GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk2, 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_MoveFocus(1, 281.0f, 24.0f);
        FSF_Print("/");
        FSF_SetRegion(0x129, 0x1E, 1);
        FSF_MoveFocus(1, 297.0f, 24.0f);
        FSF_PrintNum((s16)GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk14[0], 0x4000);
        FSF_SetRegion(0, 0, 0);
        FSF_ChangeCamera(oldCamera);
    }

    for (i = 0; i < 6; i++) {
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
        quad->unk8 &= ~1;
        quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
        quad->unk8 &= ~1;
    }
    if (work->unk1C != 0) {
        for (i = 0; i < total; i++) {
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
            offset = (s8)work->unk4 * 0x12 - 0x75;
            quad->x[3] = quad->x[0] = D_006A8898[(s8)work->mode].x - offset;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
            offset2 = (s8)work->unk4 * 0x12 + 0x106;
            quad->x[2] = quad->x[1] = D_006A8898[(s8)work->mode].x + offset2;
        }
        if ((u32)(work->target - 2) < 2) {
            for (i = 0; i < total; i++) {
                if (i == work->selected[0]) {
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
                    quad->unk8 |= 1;
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
                    quad->unk8 |= 1;
                }
            }
        } else {
            for (i = 0; i < total; i++) {
                if (work->selected[i] == 0) {
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x549);
                    quad->unk8 |= 1;
                    quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x54A);
                    quad->unk8 |= 1;
                }
            }
        }
        work->unk4++;
    }
    if (count == 0 || work->unk1C == 1) {
        for (i = 0; i < total; i++) {
            prim = B3D_Get2DDrawPrim(i * 0xB + 0x546);
            prim->unk8 &= ~1;
            quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x548);
            quad->unk8 &= ~1;
        }
    } else if ((u32)(work->target - 2) < 2) {
        for (i = 0; i < total; i++) {
            WIN_CursorAnim(i * 0xB + 0x546, (B3dRGBA *)D_006A8808, (s8)work->unk3, bright);
            if (i != work->cursor) {
                prim = B3D_Get2DDrawPrim(i * 0xB + 0x546);
                prim->unk8 &= ~1;
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x548);
                quad->unk8 &= ~1;
            }
        }
    } else {
        for (i = 0; i < total; i++) {
            WIN_CursorAnim(i * 0xB + 0x546, (B3dRGBA *)D_006A8808, (s8)work->unk3, bright);
            if (work->disabled[i] != 0) {
                prim = B3D_Get2DDrawPrim(i * 0xB + 0x546);
                prim->unk8 &= ~1;
                quad = (B3d2DQuadPrim *)B3D_Get2DDrawPrim(i * 0xB + 0x548);
                quad->unk8 &= ~1;
            }
        }
    }
    if ((s8)work->unk4 == 5) {
        work->unk1C = 0;
    }
}

/* from ovl/sub/work/n039/func_00695D58.c */
/* Removes the draw prims of the character select window's rows. */
void func_00695D58(void)
{
    SelectCharaWinWork *work = (SelectCharaWinWork *)D_006C5120->state;
    s32 i;
    s32 j;

    for (i = 0; i < work->zeneiNum + work->koeiNum; i++) {
        for (j = 0; j < 11; j++) {
            B3D_UnLink2DDrawPrim(0x540 + i * 0xB + j);
        }
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SelectTownWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectTownWinInit(void)
{
    D_006C5240 = NULL;
}

/* from ovl/sub/work/n039/SUBGAMEN_SelectTownWinOpen.c */
/* Opens the town select window: lists the towns that are open and restores the last cursor position. */
void SUBGAMEN_SelectTownWinOpen(void)
{
    s32 top;
    s32 cursor;
    SelectTownWinWork *work;
    s32 count;
    s32 i;

    if (D_006C5240 != NULL) {
        work = (SelectTownWinWork *)D_006C5240->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    D_006C5240 = SYS_RgstTask(func_00696290, sizeof(SelectTownWinWork), 0xFD);
    work = (SelectTownWinWork *)D_006C5240->state;
    work->state = 0;
    count = 0;
    for (i = 0; i < 14; i++) {
        if ((GLB_DATA->unk22B2C >> i) & 1) {
            D_006C5128[count] = i;
            if (i != 2) {
                D_006C5138[count] = 1;
            } else if (EvtGetHensu(0x54) != 1) {
                D_006C5138[count] = 1;
            } else {
                D_006C5138[count] = 0;
            }
            count++;
        }
    }
    if (count == 0) {
        PS2_SysError2("SUBGAMEN_SELECTTOWNWINOPEN::TOWN CNT = 0");
    }
    work->pad.unk2 = count;
    if (count >= 9) {
        work->pad.unk0 = 8;
    } else {
        work->pad.unk0 = count;
    }
    for (i = count; i < 14; i++) {
        D_006C5128[i] = 0xFF;
        D_006C5138[i] = 0;
    }
    if (GLB_DATA->unk22577 == 0) {
        work->pad.unk6 = 0;
        work->pad.unk4 = 0;
        work->pad.cursor = 0;
        work->pad.unk8 = 0;
    } else {
        top = (s16)GLB_DATA->unk22D0C[0];
        cursor = (s16)GLB_DATA->unk22D0C[1];
        WINCMN_CursorPosShusei1(&top, &cursor, work->pad.unk0, work->pad.unk2);
        GLB_DATA->unk22D0C[0] = top;
        GLB_DATA->unk22D0C[1] = cursor;
        work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22D0C[0];
        work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22D0C[1];
    }
    work->fade = 4;
    work->closing = 0;
    work->result = -1;
    work->cursorAnim = 0;
    work->loadState = 0;
    work->readId = -1;
    work->texture = -1;
    work->camera = 3;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectTownWinSuspendON.c */
void SUBGAMEN_SelectTownWinSuspendON(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    work->closing = 1;
}

/* from ovl/sub/work/n039/SUBGAMEN_SelectTownWinSuspendOFF.c */
/* Resumes the town select window and clears its result. */
void SUBGAMEN_SelectTownWinSuspendOFF(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    work->result = -1;
    work->closing = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectTownWinClose.c */
void SUBGAMEN_SelectTownWinClose(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    work->state = 4;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22D0C[0] = work->pad.unk6;
        GLB_DATA->unk22D0C[1] = work->pad.cursor;
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SelectTownWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SelectTownWinIsEnd(void)
{
    return D_006C5240 == NULL;
}

/* from ovl/sub/work/n039/SUBGAMEN_SelectTownWinGetInfo.c */
/* Returns the town select window's result and the town number under the cursor. */
void SUBGAMEN_SelectTownWinGetInfo(s32 *info)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;

    info[0] = work->result;
    info[1] = D_006C5128[work->pad.unk6 + work->pad.cursor];
}

/* from ovl/sub/work/port/SUBGAMEN_SelectTownWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectTownWinReset(void)
{
    if (D_006C5240 != NULL) {
        if (((InfowWork *)D_006C5240->state)->state != 0) {
            func_00696898();
        }
        SYS_DelTask(D_006C5240);
        D_006C5240 = NULL;
    }
}

/* from ovl/sub/work/n039/func_00696150.c */
/* Sets up the town select window's scrolling list panel and its frame. */
void func_00696150(void)
{
    WinDrawInitParam init;
    SelectTownWinWork *work;

    work = (SelectTownWinWork *)D_006C5240->state;
    D_006C5248.unk0 = work->camera;
    D_006C5248.unk4 = 0x582;
    D_006C5248.unk8 = 8;
    D_006C5248.unkC = 0x2F;
    D_006C5248.unk10 = 0xF8;
    D_006C5248.unk14 = 0x178 - (8 - work->pad.unk0) * 0x18;
    D_006C5248.unk1C = 0xFF;
    D_006C5248.unk18 = 0xFF;
    D_006C5248.unk20 = 0x9E;
    D_006C5248.unk24 = 0x27;
    D_006C5248.unk28 = 0xC0;
    D_006C5248.unk2C = work->pad.unk0;
    D_006C5248.unk30 = work->pad.unk2;
    D_006C5248.unk34 = 0;
    D_006C5248.unk38 = D_006C5148;
    D_006C5248.unk3C = D_006C51C8;
    WIN_TitleScrollDrawInit(&D_006C5248);
    init.unk0 = work->camera;
    init.unk4 = 0x58D;
    init.unk8 = 0xF8;
    init.unkC = 0x178;
    init.unk10 = 2;
    init.unk14 = D_006A88E8;
    init.unk18 = (s32)D_006A88A8;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A88C8;
    init.unk24 = (s32)D_006A88B8;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n039/func_00696290.c */
/* Task of the town select window: handles the list input, loads the picture of the town under the cursor and draws the frame, the town list and the cursor. */
void func_00696290(Task *task)
{
    WinDrawParam param;
    WinCursorParam cursor;
    SelectTownWinWork *work;
    B3d2DDrawPrim *prim;
    s32 ret;
    u8 town;
    s32 index;
    s32 handle;
    s32 alpha;
    s32 i;
    s32 last;
    s32 prevCamera;
    s32 line;
    u8 gray;

    work = (SelectTownWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00696150();
        work->state = 1;
        break;
    case 1:
        town = D_006C5128[work->pad.unk6 + work->pad.cursor];
        ret = WIN_PadNyuryoku1(&work->pad);
        index = work->pad.unk6 + work->pad.cursor;
        if (town != D_006C5128[index]) {
            if (work->readId != -1) {
                DISC_ReadCancel(work->readId);
                work->readId = -1;
            }
            if (work->texture != -1) {
                B3D_DelTexture(work->texture);
                work->texture = -1;
            }
            if (D_006C5128[work->pad.unk6 + work->pad.cursor] == 0xFF) {
                work->loadState = 2;
            } else {
                work->loadState = 0;
            }
        } else if (ret == 1) {
            if (town != 0xFF) {
                if (D_006C5138[index] != 0) {
                    work->result = 1;
                    work->state = 2;
                    SNDDRV_StartSound(0xFD);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (ret == 2) {
            work->state = 2;
            work->result = 2;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectTownWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    switch (work->loadState) {
    case 0:
        work->readId = _DISC_RegistReadFile(D_006C5128[work->pad.unk6 + work->pad.cursor] + 0x202, 4, 0xFFFFFFFF);
        if (work->readId == -1) {
            break;
        }
        work->loadState = 1;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(D_006C5128[work->pad.unk6 + work->pad.cursor] + 0x202));
            FIFO_LockMemory(handle);
            work->texture = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, win_texHTop + 0x52);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->loadState = 2;
        }
        break;
    case 2:
        break;
    }
    alpha = work->fade * 127 / 4 + 0x80;
    FSF_SetDispArea(8, 0x2F, 0xF8, 0x178, 0);
    gray = alpha;
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0xA1);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(gray, gray, gray, 0xFF);
    FSF_MoveFocus(1, 31.0f, 9.0f);
    FSF_Print("Select Town");
    param.unk0 = 0x58D;
    param.unk4 = 2;
    param.unk8 = 8;
    param.unkC = 0x2F;
    param.unk10 = 0xF8;
    param.unk14 = 0x178;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x9E;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006A88C8;
    param.unk2C = (s32)D_006A88B8;
    param.unk30 = 0;
    param.unk38 = D_006A88E8;
    param.unk34 = (s32)D_006A88A8;
    WIN_Draw(&param);
    last = work->pad.unk6 + work->pad.unk0 - 1;
    line = 0;
    for (i = work->pad.unk6; i <= last && D_006C5128[i] != 0xFF; i++) {
        if (D_006C5138[i] != 0) {
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        } else {
            FSF_SetFontColor(alpha / 2, alpha / 2, alpha / 2, 0xFF);
        }
        FSF_MoveFocus(1, 31.0f, line * 0x18 + 0x2A);
        FSF_Print("%s", glb_townName[D_006C5128[i]]);
        line++;
    }
    FSF_ChangeCamera(prevCamera);
    prim = B3D_Get2DDrawPrim(0x58E);
    prim->y += work->pad.unk0 * 0x18;
    if (work->texture != -1) {
        prim->unk28 = work->texture;
    } else {
        prim->unk8 &= ~1;
    }
    D_006C5248.unk18 = alpha;
    D_006C5248.unk34 = work->pad.unk6;
    WIN_TitleScrollDraw(&D_006C5248);
    cursor.prim = 0x58D;
    cursor.x = 8;
    cursor.y = 0x2F;
    cursor.w = 0xF8;
    cursor.h = 0x178;
    cursor.alpha = alpha;
    cursor.cursor = work->pad.cursor;
    cursor.lineHeight = 0x18;
    cursor.anim = work->cursorAnim;
    cursor.unk24 = D_006A88C8;
    WIN_DrawCursor1(&cursor);
}

/* from ovl/sub/work/n039/func_00696898.c */
/* Cancels the town picture's load, frees its texture and removes the town select window's draw prims. */
void func_00696898(void)
{
    SelectTownWinWork *work = (SelectTownWinWork *)D_006C5240->state;
    s32 prim;

    if (work->readId != -1) {
        DISC_ReadCancel(work->readId);
        work->readId = -1;
    }
    if (work->texture != -1) {
        B3D_DelTexture(work->texture);
        work->texture = -1;
    }
    for (prim = 0x582; prim < 0x58F; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SobiInfoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SobiInfoWinInit(void)
{
    D_006C5330 = NULL;
}

/* from ovl/sub/work/n039/SUBGAMEN_SobiInfoWinOpen.c */
/* Opens the equipment info window for a character (or resumes it when it is already open). */
void SUBGAMEN_SobiInfoWinOpen(s32 charaNo)
{
    SobiInfoWinWork *work;

    if (D_006C5330 != NULL) {
        work = (SobiInfoWinWork *)D_006C5330->state;
        work->state = 2;
        return;
    }
    D_006C5330 = SYS_RgstTask(func_00696BD0, sizeof(SobiInfoWinWork), 0xFE);
    if (D_006C5330 == NULL) {
        PS2_SysError2("SUBGAMEN_SOBIINFOWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (SobiInfoWinWork *)D_006C5330->state;
    work->charaNo = charaNo;
    work->fade = 4;
    work->unk1 = 0xFF;
    work->state = 0;
    work->closing = 0;
    work->camera = 3;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiInfoWinChangeChara.c */
void SUBGAMEN_SobiInfoWinChangeChara(s32 charaNo)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->charaNo = charaNo;
}

/* from ovl/sub/work/n040/SUBGAMEN_SobiInfoWinSetCursor.c */
/* Sets the cursor row of the equipment info window (unk1; ignored while no character is set). */
void SUBGAMEN_SobiInfoWinSetCursor(u8 cursor)
{
    SobiInfoWinWork *work;

    work = (SobiInfoWinWork *)D_006C5330->state;
    if (work->charaNo >= 0) {
        work->unk1 = cursor;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiInfoWinSuspendON.c */
void SUBGAMEN_SobiInfoWinSuspendON(void)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->closing = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiInfoWinSuspendOFF.c */
void SUBGAMEN_SobiInfoWinSuspendOFF(void)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->closing = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiInfoWinClose.c */
void SUBGAMEN_SobiInfoWinClose(void)
{
    SobiInfoWinWork *work = (SobiInfoWinWork *)D_006C5330->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_SobiInfoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SobiInfoWinIsEnd(void)
{
    return D_006C5330 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_SobiInfoWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SobiInfoWinReset(void)
{
    if (D_006C5330 != NULL) {
        if (((InfowWork *)D_006C5330->state)->state != 0) {
            func_006980C0();
        }
        SYS_DelTask(D_006C5330);
        D_006C5330 = NULL;
    }
}

/* from ovl/sub/work/n040/func_00696AA8.c */
/* Sets up the equipment info window's list panel and its frame. */
void func_00696AA8(void)
{
    WinDrawInitParam init;
    SobiInfoWinWork *work;

    work = (SobiInfoWinWork *)D_006C5330->state;
    D_006C52F0.unk0 = work->camera;
    D_006C52F0.unk4 = 0x2D9;
    D_006C52F0.unk8 = 0x101;
    D_006C52F0.unkC = 0xB2;
    D_006C52F0.unk10 = 0xF7;
    D_006C52F0.unk14 = 0xAD;
    D_006C52F0.unk1C = 0xFF;
    D_006C52F0.unk18 = 0xFF;
    D_006C52F0.unk20 = 0x94;
    D_006C52F0.unk24 = 0;
    D_006C52F0.unk28 = 0;
    D_006C52F0.unk2C = 6;
    D_006C52F0.unk30 = 6;
    D_006C52F0.unk34 = 0;
    D_006C52F0.unk38 = D_006C5288;
    D_006C52F0.unk3C = D_006C52D0;
    WIN_NormalDrawInit(&D_006C52F0);
    init.unk0 = work->camera;
    init.unk4 = 0x2DE;
    init.unk8 = 0xF7;
    init.unkC = 0xAD;
    init.unk10 = 9;
    init.unk14 = D_006A89A8;
    init.unk18 = (s32)D_006A89B8;
    init.unk1C = D_006A88F0;
    init.unk20 = (s32)D_006A8908;
    init.unk24 = (s32)D_006A8948;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n041/func_00696BD0.c */
/* Task of the equipment info window: draws the frame, the cursor and the part list (name, attack, EN cost) of a stock unit (charaNo < 0) or a party MS. */
void func_00696BD0(Task *task)
{
    WinDrawParam param;
    WinCursorParam cursor;
    u16 exParts[3];
    u16 exTex[3] = { 0x1C, 0x1D, 0x1A };
    SobiInfoWinWork *work;
    B3d2DDrawPrim *prim;
    s32 alpha;
    s32 type;
    s32 prevCamera;
    s32 no;
    s32 line;
    s32 fist;
    s32 item;
    s32 atk;
    u16 part;
    u8 kind;
    s32 i;
    s32 j;
    f32 y;

    work = (SobiInfoWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_00696AA8();
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SobiInfoWinReset();
        return;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
    }
    alpha = work->fade * 127 / 4 + 0x80;
    D_006C52F0.unk18 = alpha;
    WIN_NormalDraw(&D_006C52F0);
    param.unk0 = 0x2DE;
    param.unk4 = 9;
    param.unk8 = 0x101;
    param.unkC = 0xB2;
    param.unk10 = 0xF7;
    param.unk14 = 0xAD;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A88F0;
    param.unk28 = (s32)D_006A8908;
    param.unk2C = (s32)D_006A8948;
    param.unk30 = 0;
    param.unk34 = (s32)D_006A89B8;
    param.unk38 = D_006A89A8;
    WIN_Draw(&param);
    if (work->unk1 != 0xFF) {
        cursor.x = 0x101;
        cursor.prim = 0x2E6;
        cursor.y = 0xB2;
        cursor.w = 0xF7;
        cursor.h = 0xAD;
        cursor.alpha = alpha;
        cursor.cursor = work->unk1;
        cursor.lineHeight = 0x18;
        cursor.anim = 0x20;
        cursor.unk24 = D_006A8908 + 0x1E;
        WIN_DrawCursor1(&cursor);
    } else {
        B3D_Get2DDrawPrim(0x2E6)->unk8 &= ~1;
    }
    FSF_SetDispArea(0x101, 0xB2, 0xF7, 0xAD, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x97);
    prevCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_MoveFocus(1, 6.0f, 5.0f);
    FSF_Print("Equip");
    FSF_MoveFocus(1, 174.0f, 5.0f);
    FSF_Print("Attack");
    FSF_MoveFocus(1, 225.0f, 5.0f);
    FSF_Print("EN");
    if (work->charaNo >= 0) {
        no = work->charaNo;
    } else {
        no = -work->charaNo - 1;
    }
    if (work->charaNo < 0) {
        line = 0;
        fist = 1;
        if (GLB_DATA->unkBD8[no].unk20[3] == 0xFFFF) {
            fist = 0;
        } else if (GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]].unk20].unk10 & 0x40000000) {
            fist = -1;
        } else {
            part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]].unk20].unkE;
            if (part != 0xFFFF) {
                kind = ITEM_INFO(part).unkF;
                if (kind >= 1 && kind <= 4) {
                    fist = 0;
                }
            }
        }
        if (fist != 0) {
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            if (fist == 1) {
                FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            } else {
                FSF_SetFontColor(alpha * 0xE9 / 255, alpha * 0x1C / 255, alpha * 0x24 / 255, 0xFF);
            }
            prim = B3D_Get2DDrawPrim(0x2E0);
            prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[0x261].unk1E + 0xC]];
            FSF_MoveFocus(1, 26.0f, line * 0x18 + 0x1F);
            if (GLB_DATA->unkBD8[no].unk20[3] == 0x75) {
                item = 0x262;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x7B) {
                item = 0x265;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x7E) {
                item = 0x266;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x6C) {
                item = 0x267;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x6D) {
                item = 0x268;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x73) {
                item = 0x269;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x78) {
                item = 0x264;
            } else if (GLB_DATA->unkBD8[no].unk20[3] == 0x7A) {
                item = 0x263;
            } else {
                item = 0x261;
            }
            if (fist != -1) {
                FSF_Print("%s", &GLB_DATA->unk22FC[item]);
            } else {
                FSF_Print("Punch (unusable)");
            }
            if ((s16)GLB_DATA->unkBD8[no].unk16[1] >= 0) {
                atk = (s16)ITEM_INFO(item).unk2 + (s16)GLB_DATA->unkBD8[no].unk16[1];
            } else {
                atk = (s16)ITEM_INFO(item).unk2;
            }
            if (atk >= 10000) {
                atk = 9999;
            }
            if (fist != -1) {
                if (atk > 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(atk, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else if (atk < 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else {
                    FSF_MoveFocus(1, 206.0f, line * 0x18 + 0x1F);
                    FSF_Print("\201\174"); /* minus sign */
                }
                FSF_SetRegion(0xE2, 0xE, 1);
                FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(ITEM_INFO(item).unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                y = line * 0x18 + 0x1F;
                FSF_MoveFocus(1, 206.0f, y);
                FSF_Print("\201\174");
                FSF_MoveFocus(1, 226.0f, y);
                FSF_Print("\201\174");
            }
            line = 1;
        }
        for (i = 0; i < 3; i++) {
            switch (i) {
            case 0:
                if (GLB_DATA->unkBD8[no].unk20[3] == 0xFFFF) {
                    continue;
                }
                part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[3]].unk20].unkE;
                if (part == 0xFFFF) {
                    continue;
                }
                type = 3;
                kind = ITEM_INFO(part).unkF;
                if (kind >= 1 && kind <= 4) {
                    type = 0;
                }
                break;
            case 1:
                if (GLB_DATA->unkBD8[no].unk20[4] == 0xFFFF) {
                    continue;
                }
                part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[4]].unk20].unkE;
                if (part == 0xFFFF) {
                    continue;
                }
                type = 4;
                kind = ITEM_INFO(part).unkF;
                if (kind >= 1 && kind <= 4) {
                    type = 0;
                }
                break;
            case 2:
                part = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unkBD8[no].unk20[0]].unk20].unkE;
                if (part == 0xFFFF) {
                    continue;
                }
                type = 5;
                break;
            }
            FSF_SetFontColor(alpha * 0x6B / 255, alpha * 0xCA / 255, alpha * 0xF2 / 255, 0xFF);
            prim = B3D_Get2DDrawPrim(line + 0x2E0);
            if (type == 5) {
                prim->unk28 = win_texHList[win_texHIdxList[exTex[i]]];
            } else {
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[part].unk1E + 0xC]];
            }
            FSF_MoveFocus(1, 26.0f, line * 0x18 + 0x1F);
            FSF_Print("%s", &GLB_DATA->unk22FC[part]);
            if ((ITEM_INFO(part).unkF >= 5 && ITEM_INFO(part).unkF <= 0x1A) || (ITEM_INFO(part).unkF >= 0x1F && ITEM_INFO(part).unkF <= 0x22) || ITEM_INFO(part).unkF == 0x24) {
                if ((s16)GLB_DATA->unkBD8[no].unk16[2] >= 0) {
                    atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unkBD8[no].unk16[2];
                } else {
                    atk = (s16)ITEM_INFO(part).unk2;
                }
            } else if ((ITEM_INFO(part).unkF >= 1 && ITEM_INFO(part).unkF <= 4) || ITEM_INFO(part).unkF == 0x23 || ITEM_INFO(part).unkF == 0) {
                atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unkBD8[no].unk16[1];
            } else {
                atk = (s16)ITEM_INFO(part).unk2;
            }
            if (atk >= 10000) {
                atk = 9999;
            }
            if (atk > 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(atk, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else if (atk < 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 206.0f, line * 0x18 + 0x1F);
                FSF_Print("\201\174");
            }
            if (ITEM_INFO(part).unk0 != 0) {
                FSF_SetRegion(0xE2, 0xE, 1);
                FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                FSF_PrintNum(ITEM_INFO(part).unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                FSF_Print("\201\174");
            }
            line++;
        }
        for (i = line; i < 6; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x2E0);
            prim->unk8 &= ~1;
        }
    } else {
        /* leftover 6-step loop with an empty body (a for loop here gives i a different register) */
        i = 5;
    empty:
        i--;
        if (i >= 0) {
            goto empty;
        }
        exParts[0] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[3]].unk20].unkE;
        exParts[1] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[4]].unk20].unkE;
        exParts[2] = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[GLB_DATA->unk1DA8[no].unk52[0]].unk20].unkE;
        line = 0;
        for (i = 0; i < 6; i++) {
            part = GLB_DATA->unk1DA8[no].unk22[i].part;
            if (part == 0xFFFF) {
                continue;
            }
            fist = 0;
            if (ITEM_INFO(part).unkE == 5 || part == 0x260) {
                FSF_SetFontColor(alpha * 0x6B / 255, alpha * 0xCA / 255, alpha * 0xF2 / 255, 0xFF);
            } else if (part >= 0x261 && part <= 0x26A) {
                if (ComonNaibu_NackleSobiChk(&GLB_DATA->unk1DA8[no]) != -1) {
                    fist = 1;
                    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
                } else {
                    fist = -1;
                    FSF_SetFontColor(alpha * 0xE9 / 255, alpha * 0x1C / 255, alpha * 0x24 / 255, 0xFF);
                }
            } else {
                FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            }
            type = GLB_DATA->unk1DA8[no].unk22[i].type;
            if (type == 0xFFFF) {
                continue;
            }
            prim = B3D_Get2DDrawPrim(line + 0x2E0);
            if (type != 5) {
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[part].unk1E + 0xC]];
            } else {
                for (j = 0; j < 3; j++) {
                    if (exParts[j] != 0xFFFF && exParts[j] == part) {
                        prim->unk28 = win_texHList[win_texHIdxList[exTex[j]]];
                        exParts[j] = 0xFFFF;
                        break;
                    }
                }
            }
            FSF_MoveFocus(1, 26.0f, line * 0x18 + 0x1F);
            if (fist != -1) {
                FSF_Print("%s", &GLB_DATA->unk22FC[part]);
            } else {
                FSF_Print("Punch (unusable)");
            }
            if ((ITEM_INFO(part).unkF >= 5 && ITEM_INFO(part).unkF <= 0x1A) || (ITEM_INFO(part).unkF >= 0x1F && ITEM_INFO(part).unkF <= 0x22) || ITEM_INFO(part).unkF == 0x24) {
                if ((s16)GLB_DATA->unk1DA8[no].unk16[2] >= 0) {
                    atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unk1DA8[no].unk16[2];
                } else {
                    atk = (s16)ITEM_INFO(part).unk2;
                }
            } else if ((ITEM_INFO(part).unkF >= 1 && ITEM_INFO(part).unkF <= 4) || ITEM_INFO(part).unkF == 0x23 || ITEM_INFO(part).unkF == 0) {
                if ((s16)GLB_DATA->unk1DA8[no].unk16[1] >= 0) {
                    atk = (s16)ITEM_INFO(part).unk2 + (s16)GLB_DATA->unk1DA8[no].unk16[1];
                } else {
                    atk = (s16)ITEM_INFO(part).unk2;
                }
            } else {
                atk = (s16)ITEM_INFO(part).unk2;
            }
            if (atk >= 10000) {
                atk = 9999;
            }
            if (fist != -1) {
                if (atk > 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(atk, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else if (atk < 0) {
                    FSF_SetRegion(0xC2, 0x1C, 1);
                    FSF_MoveFocus(1, 194.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else {
                    FSF_MoveFocus(1, 206.0f, line * 0x18 + 0x1F);
                    FSF_Print("\201\174");
                }
                if (ITEM_INFO(part).unk0 != 0) {
                    FSF_SetRegion(0xE2, 0xE, 1);
                    FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                    FSF_PrintNum(ITEM_INFO(part).unk0, 0x4000);
                    FSF_SetRegion(0, 0, 0);
                } else {
                    FSF_MoveFocus(1, 226.0f, line * 0x18 + 0x1F);
                    FSF_Print("\201\174");
                }
            } else {
                y = line * 0x18 + 0x1F;
                FSF_MoveFocus(1, 206.0f, y);
                FSF_Print("\201\174");
                FSF_MoveFocus(1, 226.0f, y);
                FSF_Print("\201\174");
            }
            line++;
        }
        for (i = line; i < 6; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x2E0);
            prim->unk8 &= ~1;
        }
        FSF_ChangeCamera(prevCamera);
    }
}

/* from ovl/sub/work/n042/func_006980C0.c */
/* Unlinks the equipment set-up window's 2D prims (0x2D9..0x2E6). */
void func_006980C0(void)
{
    s32 id;

    for (id = 0x2D9; id < 0x2E7; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SobiSetUpWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SobiSetUpWinInit(void)
{
    D_006C53E0 = NULL;
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinOpen.c */
/* Opens the equipment set-up window for a party member (or re-opens the suspended one). */
void SUBGAMEN_SobiSetUpWinOpen(u8 memberNo)
{
    SobiSetUpWinWork *work;

    if (D_006C53E0 != NULL) {
        work = (SobiSetUpWinWork *)D_006C53E0->state;
        work->state = 3;
        work->result = -1;
        return;
    }
    D_006C53E0 = SYS_RgstTask(func_006998E8, sizeof(SobiSetUpWinWork), 0xFE);
    work = (SobiSetUpWinWork *)D_006C53E0->state;
    work->state = 0;
    work->memberNo = memberNo;
    work->unk2 = memberNo;
    work->unk1C = 0;
    work->unk8 = 0;
    work->unk3 = 0;
    work->unk24 = 0;
    work->unk20 = 0;
    work->unk6 = 0;
    work->unk7 = 0;
    work->result = -1;
    work->selPiece = 0xFF;
    work->readId = -1;
    work->unk4 = 4;
    work->holdPiece = 0xFF;
    work->unk3EC = -1;
    work->unk3FC = 3;
    work->unk3F4 = -1;
    work->canChange = SubWinNaibu_SobiHenkoKanoChk(memberNo);
    func_006997C0();
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiSetUpWinChangeChara.c */
void SUBGAMEN_SobiSetUpWinChangeChara(u8 memberNo)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->unk2 = memberNo;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiSetUpWinSuspendON.c */
void SUBGAMEN_SobiSetUpWinSuspendON(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->unk1C = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiSetUpWinBrightON.c */
void SUBGAMEN_SobiSetUpWinBrightON(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->unk1C = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiSetUpWinSuspendOFF.c */
void SUBGAMEN_SobiSetUpWinSuspendOFF(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->state = 3;
    work->unk1C = 0;
    work->result = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SobiSetUpWinClose.c */
void SUBGAMEN_SobiSetUpWinClose(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->state = 8;
}

/* from ovl/sub/work/port/SUBGAMEN_SobiSetUpWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SobiSetUpWinIsEnd(void)
{
    return D_006C53E0 == NULL;
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinChangeSelectPiece.c */
/* Changes the piece held over the board to the given item (0xFFFF: none) and starts loading its picture. */
void SUBGAMEN_SobiSetUpWinChangeSelectPiece(u16 item)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    SobiPieceSize *size;
    s32 i;

    if (work->readId != -1) {
        DISC_ReadCancel(work->readId);
        work->readId = -1;
    }
    if (item != 0xFFFF && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C != 0xFF) {
        if (work->selPiece == 0xFF) {
            for (i = 0; i < 7; i++) {
                if (work->pieces[i].item == 0xFFFF) {
                    break;
                }
            }
            work->selPiece = i;
            work->pieces[i].prim = i + 0x4E3;
            work->pieces[i].item = item;
            work->pieces[i].x = 0xFF;
            work->pieces[i].y = 0xFF;
            work->pieces[i].tex = -1;
        } else {
            if (work->pieces[work->selPiece].tex != -1) {
                B3D_DelTexture(work->pieces[work->selPiece].tex);
            }
            work->pieces[work->selPiece].item = item;
            work->pieces[work->selPiece].x = 0xFF;
            work->pieces[work->selPiece].y = 0xFF;
            work->pieces[work->selPiece].tex = -1;
            B3D_Get2DDrawPrim(work->pieces[work->selPiece].prim)->unk8 &= 0xFFFE;
        }
        size = &D_006A89F0[GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C];
        work->pieceX = (0xE8 - size->width) / 2 + 6;
        work->pieceY = (0xE8 - size->height) / 2 + 0x5A;
        work->unk3EC = -1;
        work->state = 4;
    } else if (work->selPiece != 0xFF) {
        func_0069C440();
    }
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinSetCenterCursorXY.c */
/* Puts the equipment set-up window's cursor at the centre of the board. */
void SUBGAMEN_SobiSetUpWinSetCenterCursorXY(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    work->cursorX = 0x7A;
    work->cursorY = 0xCE;
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinGetInfo.c */
/* Reports what the equipment set-up window decided: info[0] is the result code, the rest depends on it. */
void SUBGAMEN_SobiSetUpWinGetInfo(s32 *info)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    u8 pos[2];
    s32 slot;
    s32 i;

    info[0] = work->result;
    if (work->result == 1) {
        info[1] = work->unk3F0;
        info[2] = work->pieces[work->holdPiece].item;
        info[3] = work->pieces[work->holdPiece].x;
        info[4] = work->pieces[work->holdPiece].y;
    } else if (work->result == 4) {
        info[1] = work->unk3F4;
    } else if (work->result == -1) {
        if (work->selPiece != 0xFF) {
            info[1] = work->unk3EC;
            info[2] = 0xFFFF;
        } else {
            func_0069C090(work->cursorX, work->cursorY, &pos[0], &pos[1]);
            if (pos[0] == 0xFF && pos[1] == 0xFF) {
                if ((u16)work->cursorX >= 6 && (u16)work->cursorX < 0x8B && work->cursorY >= 0x11 && work->cursorY < 0x4F) {
                    info[1] = -3;
                } else if ((u16)work->cursorX >= 0x90 && (u16)work->cursorX < 0xEF && work->cursorY >= 0x11 && work->cursorY < 0x4F) {
                    info[1] = -2;
                } else {
                    info[1] = -4;
                }
            } else {
                slot = -1;
                for (i = 0; i < 6; i++) {
                    if (work->grid[pos[1]][pos[0]].item == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk22[i].part
                        && work->grid[pos[1]][pos[0]].x == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk3A[i].type
                        && work->grid[pos[1]][pos[0]].y == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk3A[i].part) {
                        slot = i;
                        break;
                    }
                }
                if (slot == -1) {
                    info[1] = -4;
                } else {
                    info[1] = slot;
                    info[2] = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk22[slot].part;
                }
            }
        }
    }
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinIsLoadPiece.c */
/* Returns 1 while the selected piece's texture is being loaded (states 4 and 5). */
s32 SUBGAMEN_SobiSetUpWinIsLoadPiece(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;

    return work->state == 4 || work->state == 5;
}

/* from ovl/sub/work/port/SUBGAMEN_SobiSetUpWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SobiSetUpWinReset(void)
{
    if (D_006C53E0 != NULL) {
        if (((InfowWork *)D_006C53E0->state)->state != 0) {
            func_0069C5E0();
        }
        SYS_DelTask(D_006C53E0);
        D_006C53E0 = NULL;
    }
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinHukugen.c */
/* Restores ("fukugen") the equipment set-up window: resets it and opens it again for the same member. */
void SUBGAMEN_SobiSetUpWinHukugen(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    u8 memberNo = work->memberNo;

    SUBGAMEN_SobiSetUpWinReset();
    SUBGAMEN_SobiSetUpWinOpen(memberNo);
}

/* from ovl/sub/work/n042/SUBGAMEN_SobiSetUpWinSetPieceCancel.c */
/* Cancels moving a piece: picks the held piece up from the board again and puts the previously selected one back on its cells. */
void SUBGAMEN_SobiSetUpWinSetPieceCancel(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 found = 0;
    s32 col;
    s32 row;
    u8 oldPiece = work->selPiece;
    u8 shape;
    s32 x;
    s32 y;

    for (row = 0; row < work->rows; row++) {
        for (col = 0; col < work->cols; col++) {
            if (work->grid[row][col].item == work->pieces[work->holdPiece].item
                && work->grid[row][col].x == work->pieces[work->holdPiece].x
                && work->grid[row][col].y == work->pieces[work->holdPiece].y) {
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    func_0069C2A0(col, row);
    work->selPiece = work->holdPiece;
    func_0069C440();
    if (oldPiece != 0xFF) {
        shape = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[work->pieces[oldPiece].item].unk20].unk1C;
        for (row = 0; row < 8 && (y = row + work->pieces[oldPiece].y) < 8; row++) {
            for (col = 0; col < 8 && (x = col + work->pieces[oldPiece].x) < 8; col++) {
                if ((glb_sobiPiece[shape][row] >> (7 - col)) & 1) {
                    work->grid[y][x].item = work->pieces[oldPiece].item;
                    work->grid[y][x].x = work->pieces[oldPiece].x;
                    work->grid[y][x].y = work->pieces[oldPiece].y;
                }
            }
        }
    }
}

/* from ovl/sub/work/n043/SUBGAMEN_SobiSetUpWinDelSobiPiece.c */
/* Removes the piece of one of the unit's equipment slots from the set-up board (cells, piece entry, texture and sprite). */
void SUBGAMEN_SobiSetUpWinDelSobiPiece(s32 idx)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    SobiSetUpPiece *piece;
    u16 item;
    s32 x;
    s32 y;
    s32 pieceNo;
    s32 i;
    s32 j;

    item = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk22[idx].part;
    if (item == 0xFFFF) {
        return;
    }
    x = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk3A[idx].type;
    y = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk3A[idx].part;
    if (x == 0xFFFF || y == 0xFFFF) {
        return;
    }
    if (GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C == 0xFF) {
        return;
    }
    if (work->selPiece != 0xFF) {
        if (work->unk3EC == idx) {
            pieceNo = work->selPiece;
            work->selPiece = 0xFF;
        } else {
            for (i = 0; i < 7; i++) {
                if (work->pieces[i].x == x && work->pieces[i].y == y && work->pieces[i].item == item && i != work->selPiece) {
                    pieceNo = i;
                    break;
                }
            }
            for (i = 0; i < work->rows; i++) {
                for (j = 0; j < work->cols; j++) {
                    if (work->grid[i][j].item == item && work->grid[i][j].x == x && work->grid[i][j].y == y) {
                        work->grid[i][j].item = 0xFFFF;
                        work->grid[i][j].x = 0xFF;
                        work->grid[i][j].y = 0xFF;
                    }
                }
            }
            piece = &work->savePieces[pieceNo];
piece->tex = -1;
piece->prim = 0xFFFF;
piece->item = 0xFFFF;
piece->x = 0xFF;
piece->y = 0xFF;
            for (i = 0; i < work->rows; i++) {
                for (j = 0; j < work->cols; j++) {
                    if (work->saveGrid[i][j].item == item && work->saveGrid[i][j].x == x && work->saveGrid[i][j].y == y) {
                        work->saveGrid[i][j].item = 0xFFFF;
                        work->saveGrid[i][j].x = 0xFF;
                        work->saveGrid[i][j].y = 0xFF;
                    }
                }
            }
        }
    } else {
        for (i = 0; i < 7; i++) {
            if (work->pieces[i].x == x && work->pieces[i].y == y && work->pieces[i].item == item) {
                pieceNo = i;
                break;
            }
        }
        for (i = 0; i < work->rows; i++) {
            for (j = 0; j < work->cols; j++) {
                if (work->grid[i][j].item == item && work->grid[i][j].x == x && work->grid[i][j].y == y) {
                    work->grid[i][j].item = 0xFFFF;
                    work->grid[i][j].x = 0xFF;
                    work->grid[i][j].y = 0xFF;
                }
            }
        }
    }
    work = (SobiSetUpWinWork *)D_006C53E0->state;
    piece = &work->pieces[pieceNo];
    if (piece->tex != -1) {
        B3D_DelTexture(piece->tex);
        piece->tex = -1;
    }
    B3D_Get2DDrawPrim(piece->prim)->unk8 &= 0xFFFE;
piece->prim = 0xFFFF;
piece->item = 0xFFFF;
piece->x = 0xFF;
piece->y = 0xFF;
}

/* from ovl/sub/work/n043/SUBGAMEN_SobiSetUpWinUpdateGetSobiIdx.c */
/* Finds which of the unit's six equipment slots holds the selected piece and remembers its index. */
void SUBGAMEN_SobiSetUpWinUpdateGetSobiIdx(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 i;

    if (work->selPiece != 0xFF && work->unk3EC != -1) {
        for (i = 0; i < 6; i++) {
            if (work->pieces[work->selPiece].item == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk22[i].part
                && work->pieces[work->selPiece].x == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk3A[i].type
                && work->pieces[work->selPiece].y == GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0].unk3A[i].part) {
                work->unk3EC = i;
            }
        }
    }
}

/* from ovl/sub/work/n043/SUBGAMEN_SobiSetUpWinAutoSetSobi.c */
/* Auto-equip: collects the free equipment items by category, sorts each list by value and places the best fitting piece for each of the eight slots on the set-up board (results go to out[8]). */
void SUBGAMEN_SobiSetUpWinAutoSetSobi(u8 mode, u8 memberNo, SobiSetUpCell *out)
{
    s32 order[8] = { -1, -1, 2, 3, 4, 5, 5, 0 };
    u16 list[6][983];
    u16 count[6];
    u8 remain[983];
    SbmEquipResult result;
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 i;
    s32 j;
    s32 x;
    s32 y;
    s32 found;
    s32 left;
    u16 item;
    u8 type;
    SobiPieceSize *size;

    if (mode == 0) {
        order[1] = 0;
        order[0] = 1;
    } else {
        order[0] = 0;
        order[1] = 1;
    }
    for (i = 0; i < 8; i++) {
        out[i].item = 0xFFFF;
        out[i].x = 0xFFFF;
        out[i].y = 0xFFFF;
    }
    for (i = 5; i >= 0; i--) {
        count[i] = 0;
    }
    for (item = 0; item < 983; item++) {
        if ((s8)GLB_DATA->unk7B2[item] != 0 && GLB_DATA->unk22FC[item].unk1F == 1 && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C != 0xFF) {
            left = (s8)GLB_DATA->unk7B2[item] - SUBGAMEN_SelectBusoGetBusoUseNum(item);
            if (left == 0) {
                continue;
            }
            size = &D_006A89F0[GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C];
            if (work->cols >= size->width / 29 && work->rows >= size->height / 29 && SBMF_GlbQueryEquipment(memberNo, item, NULL, NULL) == -1) {
                type = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unkF;
                /* 5..16; written as one unsigned compare: the >=/<= form compiles to the same code but shifts the order of the spilled temporaries */
                if ((u32)(type - 5) < 12) {
                    list[0][count[0]] = item;
                    count[0]++;
                }
                if (type >= 1 && type <= 4) {
                    list[1][count[1]] = item;
                    count[1]++;
                }
                if (type >= 25 && type <= 30) {
                    list[2][count[2]] = item;
                    count[2]++;
                }
                if (type >= 21 && type <= 22) {
                    list[3][count[3]] = item;
                    count[3]++;
                }
                if (type == 28 || type == 30) {
                    list[4][count[4]] = item;
                    count[4]++;
                }
                if (type >= 17 && type <= 20) {
                    list[5][count[5]] = item;
                    count[5]++;
                }
                remain[item] = left;
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (count[i] >= 2) {
            func_006995D0(list[i], 0, count[i] - 1);
        }
    }
    for (i = 0; i < 8; i++) {
        if (count[order[i]] != 0) {
            for (j = 0; j < count[order[i]]; j++) {
                item = list[order[i]][j];
                if (remain[item] != 0) {
                    if (i == 2 || i == 5) {
                        result.slot = 0xFF;
                        if (SBMF_GlbAddEquipment(memberNo, item, 0, 0, 1, NULL, &result, NULL, 1) != -1) {
                            continue;
                        }
                    }
                    if (i == 4 || i == 6) {
                        result.slot = 0xFF;
                        if (SBMF_GlbAddEquipment(memberNo, item, 0, 0, 0, NULL, &result, NULL, 1) != -1) {
                            continue;
                        }
                    }
                    if (i == 5 && out[2].item != 0xFFFF) {
                        continue;
                    }
                    if (i == 6 && out[4].item != 0xFFFF) {
                        continue;
                    }
                    SUBGAMEN_SobiSetUpWinChangeSelectPiece(item);
                    found = 0;
                    for (y = 0; y < work->rows; y++) {
                        for (x = 0; x < work->cols; x++) {
                            if (func_0069C4D8(item, x, y) != 0) {
                                found = 1;
                                func_0069C138(work->pieces[work->selPiece].item, x, y);
                                remain[item]--;
                                out[i].item = item;
                                out[i].x = x;
                                out[i].y = y;
                                break;
                            }
                        }
                        if (found) {
                            break;
                        }
                    }
                    if (found) {
                        break;
                    }
                    func_0069C440();
                }
            }
        }
    }
    SUBGAMEN_SobiSetUpWinReset();
    SUBGAMEN_SobiSetUpWinOpen(memberNo);
    work = (SobiSetUpWinWork *)D_006C53E0->state;
    work->unk20 = 1;
}

/* from ovl/sub/work/port/func_006995D0.c */
/* Quicksorts list[left..right] (item numbers) by item name. */
void func_006995D0(u16 *list, s32 left, s32 right)
{
    s32 mid;

    if (left < right) {
        mid = func_00699648(list, left, right);
        func_006995D0(list, left, mid - 1);
        func_006995D0(list, mid + 1, right);
    }
}

/* from ovl/sub/work/n044/func_00699648.c */
/* Quicksort partition of an item id list, descending by the equipment record's value (pivot = list[hi]); returns the pivot's final index. */
s32 func_00699648(u16 *list, s32 lo, s32 hi)
{
    s32 i = lo - 1;
    s32 j = hi;
    u16 tmp;

    for (;;) {
        while ((s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[list[hi]].unk20].unk2 < (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[list[++i]].unk20].unk2) {
        }
        while (i < --j && (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[list[j]].unk20].unk2 < (s16)GLB_DATA->unkBFA8[GLB_DATA->unk22FC[list[hi]].unk20].unk2) {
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

/* from ovl/sub/work/n044/func_006997C0.c */
/* Sets up the equipment setup window's panel and its frame. */
void func_006997C0(void)
{
    WinDrawInitParam init;
    SobiSetUpWinWork *work;

    work = (SobiSetUpWinWork *)D_006C53E0->state;
    D_006C53A0.unk0 = work->unk3FC;
    D_006C53A0.unk4 = 0x485;
    D_006C53A0.unk8 = 5;
    D_006C53A0.unkC = 0x38;
    D_006C53A0.unk10 = 0xF4;
    D_006C53A0.unk14 = 0x170;
    D_006C53A0.unk1C = 0xFF;
    D_006C53A0.unk18 = 0xFF;
    D_006C53A0.unk20 = 0x94;
    D_006C53A0.unk24 = 0;
    D_006C53A0.unk28 = 0;
    D_006C53A0.unk2C = 0;
    D_006C53A0.unk30 = 0;
    D_006C53A0.unk34 = 0;
    D_006C53A0.unk38 = D_006C5338;
    D_006C53A0.unk3C = D_006C5380;
    WIN_NormalDrawInit(&D_006C53A0);
    init.unk0 = work->unk3FC;
    init.unk4 = 0x48A;
    init.unk8 = 0xF4;
    init.unkC = 0x170;
    init.unk10 = 0xA0;
    init.unk14 = D_006A9B08;
    init.unk18 = (s32)D_006A89C8;
    init.unk1C = D_006A8FA0;
    init.unk20 = (s32)D_006A94C8;
    init.unk24 = (s32)D_006A9650;
    init.unk28 = (s32)D_006A9AD0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n045/func_006998E8.c */
/* Task of the equipment set-up window: loads the piece pictures, moves the cursor and the held piece over the board, handles the buttons and draws the board, the pieces, the cursor and the button guide. */
void func_006998E8(Task *task)
{
    WinDrawParam param;
    u16 warnParts[2];
    u8 col;
    u8 row;
    s32 warnInfo;
    s32 autoOn;
    s32 stockOn;
    SobiSetUpWinWork *work;
    SobiSetUpPiece *piece;
    SobiPieceSize *size;
    B3d2DDrawPrim *prim;
    WinQuadPrim *quad;
    B3dRGBA *colors;
    s32 canAuto;
    s32 alpha;
    s32 bright;
    s32 prevCamera;
    s32 handle;
    s32 ret;
    s32 id;
    s32 i;
    s32 j;
    s16 oldX;
    s16 oldY;
    u16 item;
    u8 c;

    work = (SobiSetUpWinWork *)task->state;
    if (work->memberNo != work->unk2) {
        work->memberNo = work->unk2;
        SUBGAMEN_SobiSetUpWinHukugen();
        return;
    }
    canAuto = func_0069C680();
    switch (work->state) {
    case 0:
        work->selPiece = 0xFF;
        work->cursorX = 0x7A;
        work->cursorY = 0xB8;
        work->cols = SOBI_UNIT(work).unk20;
        work->rows = SOBI_UNIT(work).unk21;
        for (i = 0; i < 7; i++) {
            work->pieces[i].item = 0xFFFF;
            work->pieces[i].x = 0xFF;
            work->pieces[i].y = 0xFF;
            work->pieces[i].prim = 0xFFFF;
            work->pieces[i].tex = -1;
        }
        for (i = 0; i < 8; i++) {
            for (j = 0; j < 8; j++) {
                work->grid[i][j].item = 0xFFFF;
                work->grid[i][j].x = 0xFF;
                work->grid[i][j].y = 0xFF;
            }
        }
        for (i = 0; i < 6; i++) {
            item = SOBI_UNIT(work).unk22[i].part;
            if (item != 0xFFFF && SOBI_PIECE_KIND(item) != 0xFF) {
                work->pieces[i].item = item;
                work->pieces[i].prim = i + 0x4E3;
                work->pieces[i].x = SOBI_UNIT(work).unk3A[i].type;
                work->pieces[i].y = SOBI_UNIT(work).unk3A[i].part;
                func_0069C138(work->pieces[i].item, work->pieces[i].x, work->pieces[i].y);
            }
        }
        work->readId = -1;
        work->state = 1;
        work->loadIdx = 0;
        break;
    case 1:
        for (;;) {
            if (work->loadIdx == 7) {
                if (work->unk20 != 0) {
                    for (i = 0; i < 7; i++) {
                        if (work->pieces[i].item != 0xFFFF) {
                            SNDDRV_StartSound(0x100);
                            break;
                        }
                    }
                    work->unk20 = 0;
                }
                work->loadIdx = 0;
                if (work->canChange != 0) {
                    work->state = 3;
                } else {
                    work->state = 9;
                }
                break;
            }
            if (work->pieces[work->loadIdx].item != 0xFFFF) {
                work->readId = _DISC_RegistReadFile(SOBI_PIECE_KIND(work->pieces[work->loadIdx].item) + 0x210, 4, 0xFFFFFFFF);
                if (work->readId != -1) {
                    work->state = 2;
                }
                break;
            }
            work->loadIdx++;
        }
        break;
    case 2:
        ret = DISC_ReadEndChk(work->readId);
        if (ret == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(SOBI_PIECE_KIND(work->pieces[work->loadIdx].item) + 0x210));
            FIFO_LockMemory(handle);
            work->pieces[work->loadIdx].tex = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, (s32)((u8 *)win_texHTop + (work->loadIdx + 0x4F)));
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 1;
            work->loadIdx++;
        }
        break;
    case 3:
        work->minX = -5;
        work->minY = -0x38;
        work->maxX = 0x1DB;
        work->maxY = 0x168;
        oldX = work->cursorX;
        oldY = work->cursorY;
        if (sys_padL3X[0] != 0) {
            work->cursorX += sys_padL3X[0] / 16;
            if (work->cursorX < work->minX) {
                work->cursorX = work->minX;
            }
            if (work->cursorX > work->maxX) {
                work->cursorX = work->maxX;
            }
        }
        if (sys_padL3Y[0] != 0) {
            work->cursorY += sys_padL3Y[0] / 16;
            if (work->cursorY < work->minY) {
                work->cursorY = work->minY;
            }
            if (work->cursorY > work->maxY) {
                work->cursorY = work->maxY;
            }
        }
        if (sys_pad[0] & 0x1000) {
            work->cursorY -= 6;
            if (work->cursorY < work->minY) {
                work->cursorY = work->minY;
            }
        }
        if (sys_pad[0] & 0x4000) {
            work->cursorY += 6;
            if (work->cursorY > work->maxY) {
                work->cursorY = work->maxY;
            }
        }
        if (sys_pad[0] & 0x8000) {
            work->cursorX -= 6;
            if (work->cursorX < work->minX) {
                work->cursorX = work->minX;
            }
        }
        if (sys_pad[0] & 0x2000) {
            work->cursorX += 6;
            if (work->cursorX > work->maxX) {
                work->cursorX = work->maxX;
            }
        }
        if (sys_padTrig[0] & 0x10) {
            if (work->selPiece == 0xFF) {
                if (canAuto != 0) {
                    SNDDRV_StartSound(0xFD);
                    work->state = 6;
                    work->result = 3;
                    work->unk7 = 1;
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (sys_padTrig[0] & 0x80) {
            if (work->selPiece == 0xFF) {
                func_0069C090(work->cursorX, work->cursorY, &col, &row);
                if (col != 0xFF && row != 0xFF) {
                    func_0069C2A0(col, row);
                    if (work->selPiece != 0xFF) {
                        for (i = 0; i < 6; i++) {
                            if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                work->unk3F4 = i;
                                break;
                            }
                        }
                        func_0069C440();
                        work->state = 6;
                        work->result = 4;
                        SNDDRV_StartSound(0xFE);
                    }
                }
            } else {
                if (work->pieces[work->selPiece].x != 0xFF && work->pieces[work->selPiece].y != 0xFF) {
                    func_0069C440();
                    work->state = 6;
                    work->result = 4;
                    SNDDRV_StartSound(0xFE);
                } else {
                    func_0069C440();
                    SUBGAMEN_TokushuInfoWinChangeItem2(0xFFFF);
                    work->state = 6;
                    work->result = 4;
                    SNDDRV_StartSound(0xFE);
                }
                work->unk3F4 = work->unk3EC;
            }
        } else if (sys_padTrig[0] & 0x20) {
            if (work->selPiece != 0xFF) {
                if (work->pieces[work->selPiece].x != 0xFF && work->pieces[work->selPiece].y != 0xFF) {
                    work->cursorX = oldX;
                    work->cursorY = oldY;
                    work->unk24 = 3.1415927f;
                    func_0069CBE0();
                    oldX = work->cursorX;
                    oldY = work->cursorY;
                    if (work->selPiece != 0xFF) {
                        for (i = 0; i < 6; i++) {
                            if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                if (work->unk3EC != i) {
                                    work->unk3EC = i;
                                    break;
                                }
                            }
                        }
                    }
                } else {
                    func_0069C440();
                    work->state = 6;
                    work->result = 2;
                    work->unk7 = 1;
                }
            } else {
                work->state = 6;
                work->result = 2;
            }
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            if (work->selPiece != 0xFF) {
                func_0069C090(work->pieceX + 0xE, work->pieceY + 0xE, &col, &row);
                if (col != 0xFF && row != 0xFF) {
                    if (func_0069C4D8(work->pieces[work->selPiece].item, col, row) == 1) {
                        if (work->pieces[work->selPiece].x == 0xFF && work->pieces[work->selPiece].y == 0xFF) {
                            if (canAuto > 0) {
                                canAuto--;
                            }
                        }
                        func_0069C138(work->pieces[work->selPiece].item, col, row);
                        work->result = 1;
                        work->unk3F0 = work->unk3EC;
                        work->state = 6;
                    } else if (func_0069C770() == 1) {
                        work->unk3F0 = work->unk3EC;
                        for (i = 0; i < 6; i++) {
                            if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                if (work->unk3EC != i) {
                                    work->unk3EC = i;
                                    break;
                                }
                            }
                        }
                        work->result = 1;
                        work->unk24 = 3.1415927f;
                        work->state = 6;
                        oldX = work->cursorX;
                        oldY = work->cursorY;
                    }
                }
            } else {
                if (work->cursorX >= 6 && work->cursorX <= 0x8A && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
                    if (canAuto != 0) {
                        work->state = 6;
                        work->result = 3;
                        SNDDRV_StartSound(0xFD);
                        work->unk7 = 1;
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else if (work->cursorX >= 0x90 && work->cursorX <= 0xEE && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
                    if (canAuto != 0) {
                        work->state = 6;
                        work->result = 10;
                        SNDDRV_StartSound(0xFD);
                    } else {
                        SNDDRV_StartSound(0xFF);
                    }
                } else {
                    func_0069C090(work->cursorX, work->cursorY, &col, &row);
                    if (col != 0xFF && row != 0xFF) {
                        func_0069CB20();
                        func_0069C2A0(col, row);
                        if (work->selPiece != 0xFF) {
                            SNDDRV_StartSound(0xFD);
                            for (i = 0; i < 6; i++) {
                                if (work->pieces[work->selPiece].item == SOBI_UNIT(work).unk22[i].part && work->pieces[work->selPiece].x == SOBI_UNIT(work).unk3A[i].type && work->pieces[work->selPiece].y == SOBI_UNIT(work).unk3A[i].part) {
                                    if (work->unk3EC != i) {
                                        work->unk3EC = i;
                                        break;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        } else if (sys_padTrig[0] & 0x800) {
            if (work->selPiece == 0xFF) {
                if (canAuto != 0) {
                    work->result = 10;
                    work->state = 6;
                    SNDDRV_StartSound(0xFD);
                } else {
                    SNDDRV_StartSound(0xFF);
                }
            }
        } else if (sys_padTrig[0] & 8) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2 && work->selPiece == 0xFF) {
                SNDDRV_StartSound(0xFC);
                work->result = 6;
                work->state = 6;
            }
        } else if (sys_padTrig[0] & 4) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2 && work->selPiece == 0xFF) {
                SNDDRV_StartSound(0xFC);
                work->result = 5;
                work->state = 6;
            }
        }
        work->pieceX += work->cursorX - oldX;
        work->pieceY += work->cursorY - oldY;
        break;
    case 4:
        work->readId = _DISC_RegistReadFile(SOBI_PIECE_KIND(work->pieces[work->selPiece].item) + 0x210, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 5;
        }
        break;
    case 5:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(SOBI_PIECE_KIND(work->pieces[work->selPiece].item) + 0x210));
            FIFO_LockMemory(handle);
            work->pieces[work->selPiece].tex = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, (s32)((u8 *)win_texHTop + (work->selPiece + 0x4F)));
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            work->state = 6;
        }
        break;
    case 9:
        warnParts[0] = GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0;
        warnParts[1] = 0xFFFF;
        SUBGAMEN_WarningWinOpen(0x17, warnParts);
        SUBGAMEN_SobiSetUpWinSuspendON();
        SUBGAMEN_MSInfoWinSuspendON();
        SUBGAMEN_SobiInfoWinSuspendON();
        SUBGAMEN_TokushuInfoWinSuspendON();
        work->state = 10;
        break;
    case 10:
        SUBGAMEN_WarningWinGetInfo(&warnInfo);
        if (warnInfo == 1 || warnInfo == 2) {
            SUBGAMEN_WarningWinClose();
            SUBGAMEN_SobiSetUpWinBrightON();
            SUBGAMEN_MSInfoWinSuspendOFF();
            SUBGAMEN_SobiInfoWinSuspendOFF();
            SUBGAMEN_TokushuInfoWinSuspendOFF();
            work->state = 6;
            work->result = 2;
        } else if (sys_padTrig[0] & 8) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2) {
                SUBGAMEN_WarningWinClose();
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                SNDDRV_StartSound(0xFC);
                work->result = 6;
                work->state = 6;
            }
        } else if (sys_padTrig[0] & 4) {
            if (WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum() >= 2) {
                SUBGAMEN_WarningWinClose();
                SUBGAMEN_SobiSetUpWinBrightON();
                SUBGAMEN_MSInfoWinSuspendOFF();
                SUBGAMEN_SobiInfoWinSuspendOFF();
                SUBGAMEN_TokushuInfoWinSuspendOFF();
                SNDDRV_StartSound(0xFC);
                work->result = 5;
                work->state = 6;
            }
        }
        break;
    }
    if (work->state == 8) {
        SUBGAMEN_SobiSetUpWinReset();
        return;
    }
    if (work->unk1C == 1) {
        if (work->unk4 > 0) {
            work->unk4--;
        }
        work->unk24 = 0.0f;
        work->unk3 = 0x20;
    } else {
        if (work->unk4 < 4) {
            work->unk4++;
        }
        work->unk3 = (work->unk3 + 1) % 64;
        work->unk24 += 0.06981317f;
        if (work->unk24 > 6.2831855f) {
            work->unk24 -= 6.2831855f;
        }
    }
    alpha = work->unk4 * 127 / 4 + 0x80;
    FSF_SetDispArea(5, 0x38, 0xF4, 0x170, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x98);
    prevCamera = FSF_ChangeCamera(work->unk3FC);
    FSF_SetFontColor(alpha * 0x40 / 255, alpha * 0x40 / 255, alpha * 0xE0 / 255, 0xFF);
    FSF_MoveFocus(1, 9.0f, 343.0f);
    FSF_Print("\201\176"); /* cross mark */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:");
    if (work->unk7 == 0) {
        if (work->selPiece != 0xFF) {
            work->unk6 = 1;
        } else {
            work->unk6 = 0;
        }
    } else if (work->unk7 == 1) {
        if (SUBGAMEN_SelectBusoWinIsEnd() == 0) {
            work->unk7 = 2;
        }
    } else if (work->state == 3) {
        work->unk7 = 0;
        if (work->selPiece == 0xFF) {
            work->unk6 = 0;
        } else {
            work->unk6 = 1;
        }
    }
    if (work->unk6 == 0) {
        FSF_Print("Grab");
    } else {
        FSF_Print("Equip");
    }
    FSF_SetFontColor(alpha * 0xC2 / 255, alpha * 0x83 / 255, alpha * 0xCB / 255, 0xFF);
    FSF_MoveFocus(1, 124.0f, 343.0f);
    FSF_Print("\201\240"); /* square mark */
    FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
    FSF_Print(" button:Remove");
    FSF_SetFont(0);
    FSF_SetCanning(-1);
    if (work->selPiece != 0xFF || canAuto == 0) {
        autoOn = 0;
        bright = alpha / 2;
    } else {
        bright = alpha;
        autoOn = 1;
    }
    FSF_SetFontColor(bright, bright, bright, 0xFF);
    FSF_MoveFocus(1, 150.0f, 30.0f);
    FSF_Print("Auto Equip");
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_MoveFocus(1, 148.0f, 59.0f);
    FSF_Print("START button");
    if (work->selPiece != 0xFF || canAuto == 0) {
        stockOn = 0;
        bright = alpha / 2;
    } else {
        bright = alpha;
        stockOn = 1;
    }
    FSF_SetFont(0);
    c = bright;
    FSF_SetCanning(-1);
    FSF_SetFontColor(c, c, c, 0xFF);
    FSF_MoveFocus(1, 36.0f, 31.0f);
    FSF_Print("Inventory");
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetFontColor(bright * 0x5E / 255, bright * 0xD9 / 255, bright * 0x92 / 255, 0xFF);
    FSF_MoveFocus(1, 41.0f, 59.0f);
    FSF_Print("\201\242"); /* triangle mark */
    FSF_SetFontColor(c, c, c, 0xFF);
    FSF_MoveFocus(1, 57.0f, 59.0f);
    FSF_Print(" button");
    FSF_ChangeCamera(prevCamera);
    alpha = work->unk4 * 127 / 4 + 0x80;
    if (work->state < 3) {
        D_006C53A0.unk18 = alpha;
        WIN_NormalDraw(&D_006C53A0);
        param.unk0 = 0x48A;
        param.unk4 = 0xA0;
        param.unk8 = 5;
        param.unkC = 0x38;
        param.unk10 = 0xF4;
        param.unk14 = 0x170;
        param.unk18 = alpha;
        param.unk1C = 0xFF;
        param.unk20 = 0x94;
        param.unk24 = D_006A8FA0;
        param.unk28 = (s32)D_006A94C8;
        param.unk2C = (s32)D_006A9650;
        param.unk30 = (s32)D_006A9AD0;
        param.unk34 = (s32)D_006A89C8;
        param.unk38 = D_006A9B08;
        WIN_Draw(&param);
        prim = B3D_Get2DDrawPrim(0x4E2);
        prim->unk8 &= ~1;
        for (i = 0; i < 7; i++) {
            prim = B3D_Get2DDrawPrim(i + 0x4E3);
            prim->unk8 &= ~1;
        }
        id = 0x4EA;
        for (row = 0; row < 8; row++) {
            for (col = 0; col < 8; col++) {
                prim = B3D_Get2DDrawPrim(id++);
                prim->unk8 &= ~1;
            }
        }
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x4E1);
        quad->unk8 &= ~1;
        prim = B3D_Get2DDrawPrim(0x4DB);
        prim->unk32 = -(work->cols * 0x1D + -0x74);
        prim->unk34 = 0x5E;
        prim->unk2E = (8 - work->cols) * 0x1D;
        prim->unk30 = work->rows * 0x1D;
        prim = B3D_Get2DDrawPrim(0x4DC);
        prim->unk32 = 0x74;
        prim->unk34 = -(work->rows * 0x1D + -0x5E);
        prim->unk2E = 0xE8;
        prim->unk30 = (8 - work->rows) * 0x1D;
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x492);
        quad->x[2] = quad->x[1] = quad->x[0] + (f32)(work->cols * 0x1D);
        quad->y[3] = quad->y[2] = quad->y[0] + (f32)(work->rows * 0x1D);
        quad->color[0].r = 0;
        quad->color[1].r = 0;
        quad->color[2].r = 0;
        quad->color[3].r = 0;
        quad->color[0].g = 0;
        quad->color[1].g = 0;
        quad->color[2].g = 0;
        quad->color[3].g = 0;
        quad->color[0].b = 0;
        quad->color[1].b = 0;
        quad->color[2].b = 0;
        quad->color[3].b = 0;
        if (stockOn == 0) {
            prim = B3D_Get2DDrawPrim(0x493);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x495);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x497);
            SOBI_HALF_RGB(prim->color);
            quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x496);
            quad->color[0].r >>= 1;
            quad->color[1].r >>= 1;
            quad->color[2].r >>= 1;
            quad->color[3].r >>= 1;
            quad->color[0].g >>= 1;
            quad->color[1].g >>= 1;
            quad->color[2].g >>= 1;
            quad->color[3].g >>= 1;
            quad->color[0].b >>= 1;
            quad->color[1].b >>= 1;
            quad->color[2].b >>= 1;
            quad->color[3].b >>= 1;
        }
        if (autoOn == 0) {
            prim = B3D_Get2DDrawPrim(0x494);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x498);
            SOBI_HALF_RGB(prim->color);
            prim = B3D_Get2DDrawPrim(0x49A);
            SOBI_HALF_RGB(prim->color);
            quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x499);
            quad->color[0].r >>= 1;
            quad->color[1].r >>= 1;
            quad->color[2].r >>= 1;
            quad->color[3].r >>= 1;
            quad->color[0].g >>= 1;
            quad->color[1].g >>= 1;
            quad->color[2].g >>= 1;
            quad->color[3].g >>= 1;
            quad->color[0].b >>= 1;
            quad->color[1].b >>= 1;
            quad->color[2].b >>= 1;
            quad->color[3].b >>= 1;
        }
        return;
    }
    D_006C53A0.unk18 = alpha;
    WIN_NormalDraw(&D_006C53A0);
    param.unk0 = 0x48A;
    param.unk4 = 0xA0;
    param.unk8 = 5;
    param.unkC = 0x38;
    param.unk10 = 0xF4;
    param.unk14 = 0x170;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A8FA0;
    param.unk28 = (s32)D_006A94C8;
    param.unk2C = (s32)D_006A9650;
    param.unk30 = (s32)D_006A9AD0;
    param.unk34 = (s32)D_006A89C8;
    param.unk38 = D_006A9B08;
    if (SUBGAMEN_SelectBusoWinIsEnd() == 0) {
        param.unk18 = alpha / 2;
    } else {
        param.unk18 = alpha;
    }
    WIN_Draw(&param);
    prim = B3D_Get2DDrawPrim(0x4E2);
    prim->unk32 = -(work->cursorX + -0x7A);
    prim->unk34 = -(work->cursorY + -0xB8);
    if (work->state != 3) {
        prim->unk8 &= ~1;
    }
    for (i = 0; i < 7; i++) {
        prim = B3D_Get2DDrawPrim(i + 0x4E3);
        prim->unk8 &= ~1;
    }
    id = 0x4EA;
    for (row = 0; row < 8; row++) {
        for (col = 0; col < 8; col++) {
            prim = B3D_Get2DDrawPrim(id++);
            prim->unk8 &= ~1;
        }
    }
    if (work->selPiece == 0xFF || SUBGAMEN_SelectBusoWinIsEnd() == 0) {
        work->unk24 = 0.0f;
    }
    for (i = 0; i < 7; i++) {
        piece = &work->pieces[i];
        if (piece->item == 0xFFFF) {
            continue;
        }
        prim = B3D_Get2DDrawPrim(piece->prim);
        size = &D_006A89F0[SOBI_PIECE_KIND(piece->item)];
        prim->unk28 = piece->tex;
        prim->unk2A = size->u;
        prim->unk2C = size->v;
        prim->unk2E = size->width;
        prim->unk30 = size->height;
        prim->unk32 = -(piece->x * 0x1D + -0x74);
        prim->unk34 = -(piece->y * 0x1D + -0x5E);
        prim->unk48 = 65535.0f;
        prim->unkE = 0x9C;
        prim->unk8 |= 1;
        if (work->selPiece == i) {
            prim->color.r = alpha;
            prim->color.g = alpha;
            prim->color.b = alpha;
            prim->color.a = (cosf(work->unk24) + 1.0f) * 0.5f * 127.0f + 128.0f;
        }
    }
    if (work->selPiece != 0xFF) {
        prim = B3D_Get2DDrawPrim(work->pieces[work->selPiece].prim);
        if (work->pieces[work->selPiece].tex == -1) {
            prim->unk8 &= ~1;
        } else {
            prim->unk32 = -(work->pieceX + -0x7A);
            prim->unk34 = -(work->pieceY + -0xB8);
            prim->unk48 = 65535.0f;
            prim->unkE = 0x9E;
        }
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x4E1);
        quad->unk8 &= ~1;
    } else {
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x4E1);
        if (work->cursorX >= 6 && work->cursorX <= 0x8A && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
            quad->x[0] = 11.0f;
            quad->y[0] = 73.0f;
            quad->x[1] = 143.0f;
            quad->y[1] = 73.0f;
            quad->x[2] = 143.0f;
            quad->y[2] = 134.0f;
            quad->x[3] = 11.0f;
            quad->y[3] = 134.0f;
            if (stockOn == 0) {
                quad->unk8 &= ~1;
            }
        } else if (work->cursorX >= 0x90 && work->cursorX <= 0xEE && work->cursorY >= 0x11 && work->cursorY <= 0x4E) {
            quad->x[0] = 149.0f;
            quad->y[0] = 73.0f;
            quad->x[1] = 243.0f;
            quad->y[1] = 73.0f;
            quad->x[2] = 243.0f;
            quad->y[2] = 134.0f;
            quad->x[3] = 149.0f;
            quad->y[3] = 134.0f;
            if (autoOn == 0) {
                quad->unk8 &= ~1;
            }
        } else {
            quad->unk8 &= ~1;
        }
    }
    WIN_CursorAnim(0x4E1, (B3dRGBA *)(D_006A94C8 + 0x168), work->unk3, alpha);
    if (stockOn == 0) {
        prim = B3D_Get2DDrawPrim(0x493);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x495);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x497);
        SOBI_HALF_RGB(prim->color);
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x496);
        quad->color[0].r >>= 1;
        quad->color[1].r >>= 1;
        quad->color[2].r >>= 1;
        quad->color[3].r >>= 1;
        quad->color[0].g >>= 1;
        quad->color[1].g >>= 1;
        quad->color[2].g >>= 1;
        quad->color[3].g >>= 1;
        quad->color[0].b >>= 1;
        quad->color[1].b >>= 1;
        quad->color[2].b >>= 1;
        quad->color[3].b >>= 1;
    }
    if (autoOn == 0) {
        prim = B3D_Get2DDrawPrim(0x494);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x498);
        SOBI_HALF_RGB(prim->color);
        prim = B3D_Get2DDrawPrim(0x49A);
        SOBI_HALF_RGB(prim->color);
        quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x499);
        quad->color[0].r >>= 1;
        quad->color[1].r >>= 1;
        quad->color[2].r >>= 1;
        quad->color[3].r >>= 1;
        quad->color[0].g >>= 1;
        quad->color[1].g >>= 1;
        quad->color[2].g >>= 1;
        quad->color[3].g >>= 1;
        quad->color[0].b >>= 1;
        quad->color[1].b >>= 1;
        quad->color[2].b >>= 1;
        quad->color[3].b >>= 1;
    }
    prim = B3D_Get2DDrawPrim(0x4DB);
    colors = (B3dRGBA *)(D_006A94C8 + 0xD2);
    prim->unk32 = -(work->cols * 0x1D + -0x74);
    prim->unk34 = 0x5E;
    prim->unk2E = (8 - work->cols) * 0x1D;
    prim->unk30 = work->rows * 0x1D;
    prim = B3D_Get2DDrawPrim(0x4DC);
    prim->unk32 = 0x74;
    prim->unk34 = -(work->rows * 0x1D + -0x5E);
    prim->unk2E = 0xE8;
    prim->unk30 = (8 - work->rows) * 0x1D;
    quad = (WinQuadPrim *)B3D_Get2DDrawPrim(0x492);
    quad->x[2] = quad->x[1] = quad->x[0] + (f32)(work->cols * 0x1D);
    quad->y[3] = quad->y[2] = quad->y[0] + (f32)(work->rows * 0x1D);
    if (work->unk1C != 0 || SUBGAMEN_SelectBusoWinIsEnd() == 0) {
        work->unk8 = 0;
    } else {
        work->unk8 = (work->unk8 + 1) % 180;
    }
    if (work->unk8 < 90) {
        quad->color[0].r = colors[0].r * work->unk8 / 90 * alpha / 255;
        quad->color[1].r = colors[3].r * work->unk8 / 90 * alpha / 255;
        quad->color[2].r = colors[2].r * work->unk8 / 90 * alpha / 255;
        quad->color[3].r = colors[1].r * work->unk8 / 90 * alpha / 255;
        quad->color[0].g = colors[0].g * work->unk8 / 90 * alpha / 255;
        quad->color[1].g = colors[3].g * work->unk8 / 90 * alpha / 255;
        quad->color[2].g = colors[2].g * work->unk8 / 90 * alpha / 255;
        quad->color[3].g = colors[1].g * work->unk8 / 90 * alpha / 255;
        quad->color[0].b = colors[0].b * work->unk8 / 90 * alpha / 255;
        quad->color[1].b = colors[3].b * work->unk8 / 90 * alpha / 255;
        quad->color[2].b = colors[2].b * work->unk8 / 90 * alpha / 255;
        quad->color[3].b = colors[1].b * work->unk8 / 90 * alpha / 255;
    } else {
        quad->color[0].r = colors[0].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[1].r = colors[3].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[2].r = colors[2].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[3].r = colors[1].r * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[0].g = colors[0].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[1].g = colors[3].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[2].g = colors[2].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[3].g = colors[1].g * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[0].b = colors[0].b * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[1].b = colors[3].b * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[2].b = colors[2].b * (180 - work->unk8) / 90 * alpha / 255;
        quad->color[3].b = colors[1].b * (180 - work->unk8) / 90 * alpha / 255;
    }
}

/* from ovl/sub/work/n046/func_0069C090.c */
/* Converts a screen position to the set-up board's cell (0xFF, 0xFF when it is outside the board). */
void func_0069C090(s16 x, s16 y, u8 *col, u8 *row)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 cellX;
    s32 cellY;

    if (x < 6 || y < 0x5A) {
        *col = 0xFF;
        *row = 0xFF;
        return;
    }
    cellX = (x - 6) / 29;
    cellY = (y - 0x5A) / 29;
    if (cellX < 0 || cellY < 0 || cellX > work->cols - 1 || cellY > work->rows - 1) {
        *col = 0xFF;
        *row = 0xFF;
        return;
    }
    *col = cellX;
    *row = cellY;
}

/* from ovl/sub/work/n046/func_0069C138.c */
/* Puts the held piece on the board at cell (x, y): marks the cells its shape covers and releases it. */
void func_0069C138(s32 item, s32 x, s32 y)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    u8 shape = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C;
    s32 i;
    s32 j;
    s32 cellX;
    s32 cellY;

    for (i = 0; i < 8 && (cellY = i + y) < 8; i++) {
        for (j = 0; j < 8 && (cellX = j + x) < 8; j++) {
            if ((glb_sobiPiece[shape][i] >> (7 - j)) & 1) {
                work->grid[cellY][cellX].item = item;
                work->grid[cellY][cellX].x = x;
                work->grid[cellY][cellX].y = y;
            }
        }
    }
    work->pieces[work->selPiece].x = x;
    work->pieces[work->selPiece].y = y;
    work->holdPiece = work->selPiece;
    work->selPiece = 0xFF;
}

/* from ovl/sub/work/n046/func_0069C2A0.c */
/* Picks up the piece lying on board cell (col, row): selects it, clears its cells and moves the held-piece position there. */
void func_0069C2A0(s32 col, s32 row)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 item;
    s32 x;
    s32 y;
    s32 i;
    s32 j;

    item = work->grid[row][col].item;
    if (item == 0xFFFF) {
        return;
    }
    x = work->grid[row][col].x;
    y = work->grid[row][col].y;
    for (i = 0; i < 7 && (work->pieces[i].x != x || work->pieces[i].y != y || work->pieces[i].item != item || work->selPiece == i); i++) {
    }
    work->selPiece = i;
    for (i = 0; i < work->rows; i++) {
        for (j = 0; j < work->cols; j++) {
            if (work->grid[i][j].item == item && work->grid[i][j].x == x && work->grid[i][j].y == y) {
                work->grid[i][j].item = 0xFFFF;
                work->grid[i][j].x = 0xFF;
                work->grid[i][j].y = 0xFF;
            }
        }
    }
    work->pieceX = x * 29 + 6;
    work->pieceY = y * 29 + 0x5A;
}

/* from ovl/sub/work/n046/func_0069C440.c */
/* Drops the held piece: frees its texture, hides its sprite and clears its entry. */
void func_0069C440(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    SobiSetUpPiece *piece = &work->pieces[work->selPiece];

    if (piece->tex != -1) {
        B3D_DelTexture(piece->tex);
        piece->tex = -1;
    }
    B3D_Get2DDrawPrim(piece->prim)->unk8 &= 0xFFFE;
    piece->y = 0xFF;
    piece->prim = 0xFFFF;
    piece->x = 0xFF;
    piece->item = 0xFFFF;
    work->selPiece = 0xFF;
}

/* from ovl/sub/work/n046/func_0069C4D8.c */
/* Returns 1 when the item's piece fits on the board at cell (x, y): inside the board and on free cells only. */
s32 func_0069C4D8(s32 item, s32 x, s32 y)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    u8 shape = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C;
    s32 i;
    s32 j;
    s32 cellX;
    s32 cellY;

    for (i = 0; i < 8; i++) {
        cellY = i + y;
        for (j = 0; j < 8; j++) {
            cellX = j + x;
            if ((glb_sobiPiece[shape][i] >> (7 - j)) & 1) {
                if (cellX > work->cols - 1 || cellY > work->rows - 1) {
                    return 0;
                }
                if (work->grid[cellY][cellX].item != 0xFFFF) {
                    return 0;
                }
            }
        }
    }
    return 1;
}

/* from ovl/sub/work/n046/func_0069C5E0.c */
/* Releases the set-up window's graphics: cancels the pending read, frees the piece textures and unlinks its sprites. */
void func_0069C5E0(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 i;

    if (work->readId != -1) {
        DISC_ReadCancel(work->readId);
    }
    for (i = 0; i < 7; i++) {
        if (work->pieces[i].tex != -1) {
            B3D_DelTexture(work->pieces[i].tex);
            work->pieces[i].tex = -1;
        }
    }
    for (i = 0x485; i < 0x52A; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/n046/func_0069C680.c */
/* Counts the owned equipment items with a board piece that still have a copy not in use. */
s32 func_0069C680(void)
{
    s32 count = 0;
    s32 i;
    u16 item;

    for (i = 0; i < 983; i++) {
        item = GLB_DATA->unk4[i];
        if (item != 0xFFFF && GLB_DATA->unk22FC[item].unk1F == 1 && GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C != 0xFF) {
            if ((s8)GLB_DATA->unk7B2[item] != SUBGAMEN_SelectBusoGetBusoUseNum(item)) {
                count++;
            }
        }
    }
    return count;
}

/* from ovl/sub/work/n046/func_0069C770.c */
/* Swaps the held piece with the single piece lying under it: returns 0 when it does not fit or covers more than one piece, else puts it down, picks the other one up and returns 1. */
s32 func_0069C770(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    u8 pos[2];
    u16 hitItem;
    u8 hitX;
    u8 hitY;
    u8 shape;
    u8 oldX;
    u8 oldY;
    u8 heldPiece;
    u8 pickedPiece;
    s32 found;
    s32 i;
    s32 j;
    s32 cellX;
    s32 cellY;
    SobiPieceSize *size;

    if (work->selPiece == 0xFF) {
        return 0;
    }
    func_0069C090(work->pieceX + 0xE, work->pieceY + 0xE, &pos[0], &pos[1]);
    if (pos[0] == 0xFF || pos[1] == 0xFF) {
        return 0;
    }
    shape = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[work->pieces[work->selPiece].item].unk20].unk1C;
    hitItem = 0xFFFF;
    hitX = 0xFF;
    hitY = 0xFF;
    for (i = 0; i < 8; i++) {
        cellY = i + pos[1];
        for (j = 0; j < 8; j++) {
            cellX = j + pos[0];
            if ((glb_sobiPiece[shape][i] >> (7 - j)) & 1) {
                if (cellX > work->cols - 1) {
                    return 0;
                }
                if (cellY > work->rows - 1) {
                    return 0;
                }
                if (work->grid[cellY][cellX].item != 0xFFFF) {
                    if (hitItem != 0xFFFF) {
                        if (hitItem != work->grid[cellY][cellX].item || hitX != work->grid[cellY][cellX].x || hitY != work->grid[cellY][cellX].y) {
                            return 0;
                        }
                    } else {
                        hitX = work->grid[cellY][cellX].x;
                        hitY = work->grid[cellY][cellX].y;
                        hitItem = work->grid[cellY][cellX].item;
                    }
                }
            }
        }
    }
    oldX = work->pieces[work->selPiece].x;
    oldY = work->pieces[work->selPiece].y;
    work->pieces[work->selPiece].x = pos[0];
    work->pieces[work->selPiece].y = pos[1];
    func_0069CB20();
    work->pieces[work->selPiece].x = oldX;
    work->pieces[work->selPiece].y = oldY;
    found = 0;
    for (i = 0; i < work->rows; i++) {
        for (j = 0; j < work->cols; j++) {
            if (work->grid[i][j].item == hitItem && work->grid[i][j].x == hitX && work->grid[i][j].y == hitY) {
                found = 1;
                break;
            }
        }
        if (found) {
            break;
        }
    }
    heldPiece = work->selPiece;
    func_0069C2A0(j, i);
    pickedPiece = work->selPiece;
    work->selPiece = heldPiece;
    func_0069C138(work->pieces[heldPiece].item, pos[0], pos[1]);
    work->selPiece = pickedPiece;
    size = &D_006A89F0[GLB_DATA->unkBFA8[GLB_DATA->unk22FC[hitItem].unk20].unk1C];
    work->cursorX = work->pieceX + size->width / 2;
    work->cursorY = work->pieceY + size->height / 2;
    return 1;
}

/* from ovl/sub/work/n047/func_0069CB20.c */
/* Saves the equipment set-up board (grid, pieces, selection and cursor) into the window's backup copy. */
void func_0069CB20(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    s32 i;
    s32 j;
    s32 k;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            work->saveGrid[i][j] = work->grid[i][j];
        }
    }
    for (k = 0; k < 7; k++) {
        work->savePieces[k] = work->pieces[k];
    }
    work->saveSelPiece = work->selPiece;
    work->savePieceX = work->pieceX;
    work->savePieceY = work->pieceY;
    work->saveCursorX = work->cursorX;
    work->saveCursorY = work->cursorY;
}

/* from ovl/sub/work/n047/func_0069CBE0.c */
/* Swaps the equipment set-up board (grid, pieces, selection and cursor) with the window's backup copy. */
void func_0069CBE0(void)
{
    SobiSetUpWinWork *work = (SobiSetUpWinWork *)D_006C53E0->state;
    SobiSetUpPiece piece;
    SobiSetUpCell cell;
    s32 i;
    s32 j;
    s32 k;
    u8 selPiece;
    s16 pieceX;
    s16 pieceY;
    s16 cursorX;
    s16 cursorY;

    for (i = 0; i < 8; i++) {
        for (j = 0; j < 8; j++) {
            cell = work->grid[i][j];
            work->grid[i][j] = work->saveGrid[i][j];
            work->saveGrid[i][j] = cell;
        }
    }
    for (k = 0; k < 7; k++) {
        piece = work->pieces[k];
        work->pieces[k] = work->savePieces[k];
        work->savePieces[k] = piece;
    }
    selPiece = work->selPiece;
    work->selPiece = work->saveSelPiece;
    work->saveSelPiece = selPiece;
    pieceX = work->pieceX;
    work->pieceX = work->savePieceX;
    work->savePieceX = pieceX;
    pieceY = work->pieceY;
    work->pieceY = work->savePieceY;
    work->savePieceY = pieceY;
    cursorX = work->cursorX;
    work->cursorX = work->saveCursorX;
    work->saveCursorX = cursorX;
    cursorY = work->cursorY;
    work->cursorY = work->saveCursorY;
    work->saveCursorY = cursorY;
}

/* from ovl/sub/work/n047/SOBIPIECE_DispStart.c */
/* Starts the task that shows the picture of an equipment piece centred at (x, y). */
void SOBIPIECE_DispStart(u16 item, s32 x, s32 y, u8 layer)
{
    SobiPieceDispWork *work;
    SobiPieceSize *size;
    B3d2DDrawPrim *prim;

    D_006C53E4 = SYS_RgstTask(func_0069D0F0, sizeof(SobiPieceDispWork), 0xFE);
    work = (SobiPieceDispWork *)D_006C53E4->state;
    work->state = 0;
    work->texNo = win_texHTop + 0x4F;
    work->readId = -1;
    work->tex = -1;
    work->item = item;
    work->x = x;
    work->y = y;
    work->prim = 0x4E3;
    size = &D_006A89F0[GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C];
    prim = B3D_Get2DDrawPrim(work->prim);
    prim->unk28 = -1;
    prim->unk38 = 1.0f;
    prim->unk3C = 0;
    prim->unkC = 3;
    prim->unk8 = 0x900;
    prim->unk32 = 0;
    prim->unk34 = 0;
    prim->unk2A = size->u;
    prim->unk2C = size->v;
    prim->unk2E = size->width;
    prim->unk30 = size->height;
    prim->color.r = 0xFF;
    prim->color.g = 0xFF;
    prim->color.b = 0xFF;
    prim->color.a = 0xFF;
    prim->unkD = 1;
    prim->unkF = 3;
    prim->unk3C = 0;
    prim->x = work->x - size->width / 2;
    prim->y = work->y - size->height / 2;
    prim->unk48 = 65535.0f;
    prim->unkE = layer;
    B3D_Link2DDrawPrim(work->prim);
}

/* from ovl/sub/work/n047/SOBIPIECE_DispChange.c */
/* Switches the displayed equipment piece to another item: drops the old picture and starts loading the new one. */
void SOBIPIECE_DispChange(u16 item)
{
    SobiPieceDispWork *work = (SobiPieceDispWork *)D_006C53E4->state;
    SobiPieceSize *size;
    B3d2DDrawPrim *prim;

    if (work->item != item) {
        work->item = item;
        work->state = 0;
        if (work->tex != -1) {
            B3D_DelTexture(work->tex);
            work->tex = -1;
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        size = &D_006A89F0[GLB_DATA->unkBFA8[GLB_DATA->unk22FC[item].unk20].unk1C];
        prim = B3D_Get2DDrawPrim(work->prim);
        prim->unk28 = -1;
        prim->unk8 &= 0xFFFE;
        prim->unk2A = size->u;
        prim->unk2C = size->v;
        prim->unk2E = size->width;
        prim->unk30 = size->height;
        prim->x = work->x - size->width / 2;
        prim->y = work->y - size->height / 2;
    }
}

/* from ovl/sub/work/n047/SOBIPIECE_DispEnd.c */
/* Ends the equipment piece display: frees its picture, cancels a pending read and deletes the task. */
void SOBIPIECE_DispEnd(void)
{
    SobiPieceDispWork *work;

    if (D_006C53E4 != NULL) {
        work = (SobiPieceDispWork *)D_006C53E4->state;
        if (work->tex != -1) {
            B3D_DelTexture(work->tex);
            work->tex = -1;
        }
        if (work->readId != -1) {
            DISC_ReadCancel(work->readId);
            work->readId = -1;
        }
        B3D_UnLink2DDrawPrim(work->prim);
        SYS_DelTask(D_006C53E4);
        D_006C53E4 = NULL;
    }
}

/* from ovl/sub/work/n047/func_0069D0F0.c */
/* Task of the equipment piece display: requests the piece's picture file, then makes its texture and shows the prim. */
void func_0069D0F0(Task *task)
{
    SobiPieceDispWork *work = (SobiPieceDispWork *)task->state;
    B3d2DDrawPrim *prim;
    s32 handle;

    switch (work->state) {
    case 0:
        work->readId = _DISC_RegistReadFile(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[work->item].unk20].unk1C + 0x210, 4, 0xFFFFFFFF);
        if (work->readId != -1) {
            work->state = 1;
        }
        break;
    case 1:
        if (DISC_ReadEndChk(work->readId) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[work->item].unk20].unk1C + 0x210));
            FIFO_LockMemory(handle);
            work->tex = B3D_SetImageTexture(FIFO_GetAddress(handle), 1, 0, -1, work->texNo);
            FIFO_UnLockMemory(handle);
            FIFO_OpenMemory(handle);
            work->readId = -1;
            prim = B3D_Get2DDrawPrim(work->prim);
            prim->unk8 |= 1;
            prim->unk28 = work->tex;
            work->state = 2;
        }
        break;
    case 2:
        break;
    }
}

/* from ovl/sub/work/n047/SUBGAMEN_StatusWinInit.c */
/* Initialises the status screen and all the info windows it uses. */
void SUBGAMEN_StatusWinInit(void)
{
    D_006C53E8 = NULL;
    SUBGAMEN_PilotInfoWinInit();
    SUBGAMEN_MSInfoWinInit();
    SUBGAMEN_SobiInfoWinInit();
    SUBGAMEN_KaizoLvInfoWinInit();
    SUBGAMEN_PartsInfoWinInit();
    SUBGAMEN_MSWinInit();
    SUBGAMEN_MasterTechWinInit();
    SUBGAMEN_MasterChargeWinInit();
}

/* from ovl/sub/work/n047/SUBGAMEN_StatusWinOpen.c */
/* Opens the status screen for a party member (or re-shows it when it is already open). */
void SUBGAMEN_StatusWinOpen(u8 memberNo)
{
    StatusWinWork *work;
    s32 param[8];

    if (D_006C53E8 != NULL) {
        work = (StatusWinWork *)D_006C53E8->state;
        work->state = 2;
        work->unk4 = -1;
        return;
    }
    D_006C53E8 = SYS_RgstTask(func_0069D580, sizeof(StatusWinWork), 0xFF);
    SUBGAMEN_PilotInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0);
    SUBGAMEN_MSInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0, 0x101, 0x38, 0);
    ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0, param, 0);
    SUBGAMEN_MSInfoWinSetDispVal((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
    SUBGAMEN_SobiInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0);
    SUBGAMEN_KaizoLvInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[memberNo]].unk0, 0x101, 0x15D);
    work = (StatusWinWork *)D_006C53E8->state;
    work->memberNo = memberNo;
    work->state = 0;
    work->unk2 = 0;
    work->unk3 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_StatusWinClose.c */
/* Starts closing the status window and the sub-windows of its current page. */
void SUBGAMEN_StatusWinClose(void)
{
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    work->state = 4;
    switch (work->unk2) {
    case 0:
        SUBGAMEN_PilotInfoWinClose();
        SUBGAMEN_MSInfoWinClose();
        SUBGAMEN_SobiInfoWinClose();
        SUBGAMEN_KaizoLvInfoWinClose();
        break;
    case 1:
        SUBGAMEN_MSWinClose();
        SUBGAMEN_MSInfoWinClose();
        SUBGAMEN_PartsInfoWinClose();
        break;
    case 2:
        SUBGAMEN_MasterTechWinClose();
        break;
    case 3:
        SUBGAMEN_MasterChargeWinClose();
        break;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_StatusWinGetInfo.c */
/* Returns the result code, current page and current party member of the status window. */
void SUBGAMEN_StatusWinGetInfo(s32 *info)
{
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    info[0] = work->unk4;
    info[1] = work->unk2;
    info[2] = work->memberNo;
}

/* from ovl/sub/work/port/SUBGAMEN_StatusWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_StatusWinIsEnd(void)
{
    return D_006C53E8 == NULL;
}

/* from ovl/sub/work/n048/SUBGAMEN_StatusWinReset.c */
/* Kills the status window task and all of its sub-windows at once. */
void SUBGAMEN_StatusWinReset(void)
{
    if (D_006C53E8 != NULL) {
        SUBGAMEN_PilotInfoWinReset();
        SUBGAMEN_MSInfoWinReset();
        SUBGAMEN_SobiInfoWinReset();
        SUBGAMEN_KaizoLvInfoWinReset();
        SUBGAMEN_MasterTechWinReset();
        SUBGAMEN_MasterChargeWinReset();
        SYS_DelTask(D_006C53E8);
        D_006C53E8 = NULL;
    }
}

/* from ovl/sub/work/recovered/func_0069D580.c */
/* Status window task: cancel, page change (pad left/right and one button), member change and the parameter display toggle of the MS page. */
void func_0069D580(Task *task)
{
    StatusWinWork *work;
    u8 next;

    work = (StatusWinWork *)task->state;
    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (sys_padTrig[0] & 0x20) {
            work->state = work->unk4 = 2;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padTrig[0] & 0x40) {
            next = (work->unk2 + 1) % 4;
            func_0069D990(work->unk2, next);
            SNDDRV_StartSound(0xFD);
            work->unk2 = next;
        } else if (sys_padTrig2[0] & 0x8000) {
            next = (work->unk2 + 3) % 4;
            func_0069D990(work->unk2, next);
            work->unk2 = next;
            SNDDRV_StartSound(0xFD);
        } else if (sys_padTrig2[0] & 0x2000) {
            next = (work->unk2 + 1) % 4;
            func_0069D990(work->unk2, next);
            work->unk2 = next;
            SNDDRV_StartSound(0xFD);
        } else if (sys_padTrig[0] & 4) {
            next = func_0069DD28(work->memberNo);
            if (next != work->memberNo) {
                func_0069D778(next);
                work->memberNo = next;
                SNDDRV_StartSound(0xFC);
            }
            work->unk4 = 5;
        } else if (sys_padTrig[0] & 8) {
            next = func_0069DCB0(work->memberNo);
            if (next != work->memberNo) {
                func_0069D778(next);
                work->memberNo = next;
                SNDDRV_StartSound(0xFC);
            }
            work->unk4 = 6;
        } else if (sys_padTrig[0] & 0x10) {
            if (work->unk2 == 1) {
                SNDDRV_StartSound(0xFD);
                work->unk3 = 1 - work->unk3;
                SUBGAMEN_PartsInfoWinParamDispON_OFF(work->unk3);
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_StatusWinReset();
    }
}

/* from ovl/sub/work/recovered/func_0069D778.c */
/* Switches the sub-windows of the current status window page to another party member. */
void func_0069D778(u8 member)
{
    s32 param[7];
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    switch (work->unk2) {
    case 0:
        SUBGAMEN_PilotInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        SUBGAMEN_MSInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0, param, 0);
        SUBGAMEN_MSInfoWinSetDispVal((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
        SUBGAMEN_SobiInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        SUBGAMEN_KaizoLvInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        break;
    case 1:
        SUBGAMEN_MSWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        SUBGAMEN_MSInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0, param, 0);
        SUBGAMEN_MSInfoWinSetDispVal((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
        SUBGAMEN_PartsInfoWinChangeChara(GLB_DATA->unkB90[GLB_DATA->unkB89[member]].unk0);
        break;
    case 2:
        SUBGAMEN_MasterTechWinChangeChara(member);
        break;
    case 3:
        SUBGAMEN_MasterChargeWinChangeChara(member);
        break;
    }
    work->memberNo = member;
}

/* from ovl/sub/work/recovered/func_0069D990.c */
/* Changes the status window page: closes the sub-windows of oldPage and opens those of newPage. */
void func_0069D990(u8 oldPage, u8 newPage)
{
    s32 param[7];
    StatusWinWork *work;

    work = (StatusWinWork *)D_006C53E8->state;
    switch (oldPage) {
    case 0:
        SUBGAMEN_PilotInfoWinClose();
        SUBGAMEN_MSInfoWinClose();
        SUBGAMEN_SobiInfoWinClose();
        SUBGAMEN_KaizoLvInfoWinClose();
        break;
    case 1:
        SUBGAMEN_MSWinClose();
        SUBGAMEN_MSInfoWinClose();
        SUBGAMEN_PartsInfoWinClose();
        break;
    case 2:
        SUBGAMEN_MasterTechWinClose();
        break;
    case 3:
        SUBGAMEN_MasterChargeWinClose();
        break;
    }
    switch (newPage) {
    case 0:
        SUBGAMEN_PilotInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0);
        SUBGAMEN_MSInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0, 0x101, 0x38, 0);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0, param, 0);
        SUBGAMEN_MSInfoWinSetDispVal((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
        SUBGAMEN_SobiInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0);
        SUBGAMEN_KaizoLvInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0, 0x101, 0x15D);
        break;
    case 1:
        SUBGAMEN_MSWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0);
        SUBGAMEN_MSInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0, 0x101, 0x38, 0);
        ComonNaibu_GetMsParam(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0, param, 0);
        SUBGAMEN_MSInfoWinSetDispVal((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
        SUBGAMEN_PartsInfoWinOpen(GLB_DATA->unkB90[GLB_DATA->unkB89[work->memberNo]].unk0, 0x101, 0xB1, 0);
        SUBGAMEN_PartsInfoWinParamDispON_OFF(work->unk3);
        break;
    case 2:
        SUBGAMEN_MasterTechWinOpen(work->memberNo);
        break;
    case 3:
        SUBGAMEN_MasterChargeWinOpen(work->memberNo);
        break;
    }
}

/* from ovl/sub/work/n048/func_0069DCB0.c */
/* Returns the next occupied party slot after member (wrapping around), or 0xFF if there is none. */
u8 func_0069DCB0(s32 member)
{
    s32 i;

    member = (member + 1) % 6;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[member] != 0xFF) {
            return member;
        }
        member = (member + 1) % 6;
    }
    return 0xFF;
}

/* from ovl/sub/work/n048/func_0069DD28.c */
/* Returns the previous occupied party slot before member (wrapping around), or 0xFF if there is none. */
u8 func_0069DD28(u8 member)
{
    s32 i;
    s32 slot;

    slot = (member + 5) % 6;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[slot] != 0xFF) {
            return slot;
        }
        slot = (slot + 5) % 6;
    }
    return 0xFF;
}

/* from ovl/sub/work/port/SUBGAMEN_BGInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_BGInit(void)
{
    D_006C53EC = NULL;
}

/* from ovl/sub/work/n049/SUBGAMEN_BGOpen.c */
/* Starts the sub screen's background task. */
void SUBGAMEN_BGOpen(void)
{
    SubBgWork *work;

    D_006C53EC = SYS_RgstTask(func_0069DE88, 8, 0xFE);
    if (D_006C53EC == NULL) {
        PS2_SysError2("SUBGAMEN_BGOPEN::RGST TASK FAILED\n");
    }
    work = (SubBgWork *)D_006C53EC->state;
    work->camera = 3;
    work->state = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_BGClose.c */
void SUBGAMEN_BGClose(void)
{
    SubBgWork *work = (SubBgWork *)D_006C53EC->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_BGIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_BGIsEnd(void)
{
    return D_006C53EC == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_BGReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_BGReset(void)
{
    if (D_006C53EC != NULL) {
        if (((InfowWork *)D_006C53EC->state)->state != 0) {
            func_0069DFE0();
        }
        SYS_DelTask(D_006C53EC);
        D_006C53EC = NULL;
    }
}

/* from ovl/sub/work/n049/func_0069DE88.c */
/* Background task of the sub screen: sets up and draws the full-screen background panel once, and frees it on close. */
void func_0069DE88(Task *task)
{
    WinDrawInitParam init;
    WinDrawParam param;
    SubBgWork *work;

    work = (SubBgWork *)task->state;
    switch (work->state) {
    case 0:
        init.unk0 = work->camera;
        init.unk4 = 0x2E7;
        init.unk8 = 0x200;
        init.unkC = 0x1C0;
        init.unk10 = 2;
        init.unk14 = D_006A9BF0;
        init.unk18 = (s32)D_006A9BA8;
        init.unk1C = D_006A9BB8;
        init.unk20 = 0;
        init.unk24 = 0;
        init.unk28 = (s32)D_006A9BD0;
        WIN_DrawInit(&init);
        param.unk0 = 0x2E7;
        param.unk4 = 2;
        param.unk8 = 0;
        param.unkC = 0;
        param.unk10 = 0x200;
        param.unk14 = 0x1C0;
        param.unk18 = 0xFF;
        param.unk1C = 0xFF;
        param.unk20 = 0x80;
        param.unk24 = D_006A9BB8;
        param.unk28 = 0;
        param.unk2C = 0;
        param.unk30 = (s32)D_006A9BD0;
        param.unk38 = D_006A9BF0;
        param.unk34 = (s32)D_006A9BA8;
        WIN_Draw(&param);
        work->state = 2;
        break;
    case 2:
        break;
    case 4:
        SUBGAMEN_BGReset();
        break;
    }
}

/* from ovl/sub/work/n049/func_0069DFE0.c */
/* Unlinks the background panel's 2D prims. */
void func_0069DFE0(void)
{
    s32 i;

    for (i = 0x2E7; i < 0x2E9; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SelectItemWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectItemWinInit(void)
{
    D_006C6448 = NULL;
}

/* from ovl/sub/work/n049/SUBGAMEN_SelectItemWinRefreshForSort.c */
/* Asks the item select window to rebuild its list after a sort. */
void SUBGAMEN_SelectItemWinRefreshForSort(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->flags |= 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectItemWinRefreshForUse.c */
void SUBGAMEN_SelectItemWinRefreshForUse(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->flags |= 2;
}

/* from ovl/sub/work/n049/SUBGAMEN_SelectItemWinOpen.c */
/* Opens the item select window (or resumes it): lists the owned items that are not all equipped and restores the saved cursor. */
void SUBGAMEN_SelectItemWinOpen(void)
{
    s32 top;
    s32 cursor;
    SelectItemWinWork *work;
    s32 i;
    u16 itemNo;
    s32 num;
    s32 rows;

    if (D_006C6448 != NULL) {
        work = (SelectItemWinWork *)D_006C6448->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    D_006C6448 = SYS_RgstTask(func_0069E720, 0x20, 0xFE);
    work = (SelectItemWinWork *)D_006C6448->state;
    work->fade = 4;
    work->result = -1;
    work->camera = 3;
    work->state = 0;
    work->cursorAnim = 0;
    work->closing = 0;
    work->flags = 0;
    work->itemCount = 0;
    for (i = 0; i < 983; i++) {
        itemNo = GLB_DATA->unk4[i];
        if (itemNo != 0xFFFF && (s8)GLB_DATA->unk7B2[itemNo] != 0) {
            num = (s8)GLB_DATA->unk7B2[itemNo];
            switch (GLB_DATA->unk22FC[itemNo].unk1F) {
            case 1:
                num -= SUBGAMEN_SelectBusoGetBusoUseNum(itemNo);
                break;
            case 2:
                num -= func_0069F1B0(itemNo);
                break;
            }
            if (num != 0) {
                D_006C54E8[work->itemCount] = GLB_DATA->unk4[i];
                D_006C5C98[work->itemCount] = num;
                D_006C6070[work->itemCount] = SubWinNaibu_ItemUseChk(GLB_DATA->unk4[i]);
                work->itemCount++;
            }
        }
    }
    if (work->itemCount == 0) {
        work->pad.unk0 = 1;
        work->pad.unk2 = 1;
    } else {
        rows = (work->itemCount + 1) / 2;
        if (rows >= 14) {
            work->pad.unk2 = rows;
            work->pad.unk0 = 13;
        } else {
            work->pad.unk0 = rows;
            work->pad.unk2 = rows;
        }
    }
    for (i = work->itemCount; i < 983; i++) {
        D_006C54E8[i] = 0xFFFF;
        D_006C5C98[i] = 0;
        D_006C6070[i] = -1;
    }
    if (GLB_DATA->unk22577 == 0) {
        work->pad.unk4 = work->pad.unk6 = 0;
        work->pad.unk8 = work->pad.cursor = 0;
    } else {
        top = (s16)GLB_DATA->unk22CEC[0];
        cursor = (s16)GLB_DATA->unk22CEC[1];
        WINCMN_CursorPosShusei2(&top, &cursor, work->pad.unk0, work->pad.unk2);
        GLB_DATA->unk22CEC[0] = top;
        GLB_DATA->unk22CEC[1] = cursor;
        work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22CEC[0];
        work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22CEC[1];
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectItemWinSuspendON.c */
void SUBGAMEN_SelectItemWinSuspendON(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->closing = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectItemWinSuspendOFF.c */
void SUBGAMEN_SelectItemWinSuspendOFF(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->state = 1;
    work->closing = 0;
    work->result = -1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectItemWinDispOff.c */
void SUBGAMEN_SelectItemWinDispOff(void)
{
    D_006C6490 = 1;
    ((SelectItemWinWork *)D_006C6448->state)->state = 2;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectItemWinDispOn.c */
void SUBGAMEN_SelectItemWinDispOn(void)
{
    D_006C6490 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectItemWinClose.c */
void SUBGAMEN_SelectItemWinClose(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;

    work->state = 4;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22CEC[0] = work->pad.unk6;
        GLB_DATA->unk22CEC[1] = work->pad.cursor;
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SelectItemWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SelectItemWinIsEnd(void)
{
    return D_006C6448 == NULL;
}

/* from ovl/sub/work/n049/SUBGAMEN_SelectItemWinGetInfo.c */
/* Returns the item select window's result, the item under the cursor (0xFFFF when none is left) and the cursor's column. */
void SUBGAMEN_SelectItemWinGetInfo(s32 *info)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;
    s32 index;
    u16 *item;

    info[0] = work->result;
    index = work->pad.unk6 + work->pad.cursor;
    item = &D_006C54E8[index];
    if (*item != 0xFFFF && D_006C5C98[index] == 0) {
        info[1] = 0xFFFF;
    } else {
        info[1] = *item;
    }
    info[2] = (u16)work->pad.cursor & 1;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectItemWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectItemWinReset(void)
{
    if (D_006C6448 != NULL) {
        if (((InfowWork *)D_006C6448->state)->state != 0) {
            func_0069EE60();
        }
        SYS_DelTask(D_006C6448);
        D_006C6448 = NULL;
    }
}

/* from ovl/sub/work/n049/func_0069E4C8.c */
/* Refreshes the item list: re-reads the stock of plain items and re-checks which entries can be used. */
void func_0069E4C8(void)
{
    SelectItemWinWork *work = (SelectItemWinWork *)D_006C6448->state;
    s32 i;

    for (i = 0; i < work->itemCount; i++) {
        if (GLB_DATA->unk22FC[D_006C54E8[i]].unk1F == 0) {
            D_006C5C98[i] = GLB_DATA->unk7B2[D_006C54E8[i]];
        }
        if (D_006C54E8[i] == 0xFFFF || D_006C5C98[i] == 0) {
            D_006C6070[i] = -1;
        } else {
            D_006C6070[i] = SubWinNaibu_ItemUseChk(D_006C54E8[i]);
        }
    }
}

/* from ovl/sub/work/n049/func_0069E5E0.c */
/* Sets up the item select window's scrolling list panel and its frame. */
void func_0069E5E0(void)
{
    WinDrawInitParam init;
    SelectItemWinWork *work;

    work = (SelectItemWinWork *)D_006C6448->state;
    D_006C6450.unk0 = work->camera;
    D_006C6450.unk4 = 0x41B;
    D_006C6450.unk8 = 8;
    D_006C6450.unkC = 0x38;
    D_006C6450.unk10 = 0x1F0;
    D_006C6450.unk14 = 0x178 - (0xD - work->pad.unk0) * 0x18;
    D_006C6450.unk1C = 0xFF;
    D_006C6450.unk18 = 0xFF;
    D_006C6450.unk20 = 0x94;
    D_006C6450.unk24 = 0x27;
    D_006C6450.unk28 = 0x142;
    D_006C6450.unk2C = work->pad.unk0;
    D_006C6450.unk30 = work->pad.unk2;
    D_006C6450.unk34 = 0;
    D_006C6450.unk38 = D_006C53F0;
    D_006C6450.unk3C = D_006C5470;
    WIN_TitleScrollDrawInit(&D_006C6450);
    init.unk0 = work->camera;
    init.unk4 = 0x426;
    init.unk8 = 0x1F0;
    init.unkC = 0x178;
    init.unk10 = 0x1B;
    init.unk14 = D_006A9DC8;
    init.unk18 = (s32)D_006A9BF8;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A9DA8;
    init.unk24 = (s32)D_006A9C08;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n050/func_0069E720.c */
/* Task of the item selection window: handles the list input, fades the window and draws the two-column item list. */
void func_0069E720(Task *task)
{
    WincmnFT4Param ft4;
    WinCursorParam cursor;
    WinDrawParam param;
    SelectItemWinWork *work;
    B3d2DDrawPrim *prim;
    B3d2DDrawPrim *hidePrim;
    s32 ret;
    s32 alpha;
    s32 primId;
    s32 i;
    s32 j;
    s32 odd;
    s32 row;
    s32 last;
    s32 count;
    s32 prevCamera;
    f32 x;
    f32 y;

    work = (SelectItemWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_0069E5E0();
        work->state = 1;
        break;
    case 1:
        ret = WIN_PadNyuryoku2(&work->pad);
        if (ret == 1) {
            if (D_006C6070[work->pad.unk6 + work->pad.cursor] == 0) {
                work->result = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (ret == 2) {
            work->state = 2;
            work->result = 2;
            SNDDRV_StartSound(0xFE);
        } else if (ret == 3) {
            work->state = 2;
            work->result = 3;
            SNDDRV_StartSound(0xFD);
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectItemWinReset();
        return;
    }
    if (work->flags & 1) {
        func_0069EE98();
        work->flags &= 0xFFFFFFFE;
    }
    if (work->flags & 2) {
        func_0069E4C8();
        work->flags &= 0xFFFFFFFD;
    }
    if (work->closing == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->cursorAnim = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->cursorAnim = (work->cursorAnim + 1) % 64;
    }
    if (D_006C6490 == 0) {
        alpha = work->fade * 127 / 4 + 0x80;
        FSF_SetDispArea(8, 0x38, 0x1F0, 0x178, 0);
        count = 0;
        FSF_SetFont(1);
        row = 0;
        FSF_SetCanning(-1);
        FSF_SetPriority(0x98);
        prevCamera = FSF_ChangeCamera(work->camera);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_MoveFocus(1, 30.0f, 9.0f);
        FSF_Print("Item");
        FSF_SetFontColor(alpha * 0x5E / 255, alpha * 0xD9 / 255, alpha * 0x92 / 255, 0xFF);
        FSF_MoveFocus(1, 239.0f, 9.0f);
        FSF_Print("\201\242"); /* triangle button mark */
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        FSF_MoveFocus(1, 255.0f, 9.0f);
        FSF_Print(" button: Sort items");
        primId = 0x427;
        last = work->pad.unk6 + (work->pad.unk0 * 2 - 1);
        i = work->pad.unk6;
        ft4.unk1C = 1.0f;
        ft4.alpha = 0xFF;
        ft4.x = 0x100;
        ft4.y = 0xF4;
        ft4.prio = 0x95;
        ft4.bright = alpha;
        for (; i <= last; i++) {
            if (D_006C54E8[i] == 0xFFFF || D_006C5C98[i] == 0) {
                /* empty slot: hide its icon */
                count++;
                B3D_Get2DDrawPrim(primId++)->unk8 &= ~1;
                row += i & 1;
            } else {
                if (D_006C6070[i] == 0) {
                    ft4.bright = alpha;
                } else {
                    ft4.bright = alpha / 2;
                }
                ft4.data = (WincmnFT4Data *)D_006A9C08 + count;
                ft4.primId = primId;
                prim = B3D_Get2DDrawPrim(primId);
                count++;
                primId++;
                odd = i & 1;
                prim->unk28 = win_texHList[win_texHIdxList[GLB_DATA->unk22FC[D_006C54E8[i]].unk1E + 0xC]];
                WINCMN_DrawFT4(&ft4);
                FSF_SetFontColor(ft4.bright, ft4.bright, ft4.bright, 0xFF);
                x = odd ? 271.0f : 31.0f;
                y = row * 0x18 + 0x2A;
                FSF_MoveFocus(1, x, y);
                FSF_Print("%s", (char *)&GLB_DATA->unk22FC[D_006C54E8[i]]);
                FSF_FlagOn(0x8000);
                FSF_SetRegion(odd ? 0x1BE : 0xCE, 0x1E, 1);
                x = odd ? 446.0f : 206.0f;
                row += odd;
                FSF_MoveFocus(1, x, y);
                FSF_PrintNum(D_006C5C98[i], 0x4000);
                FSF_SetRegion(0, 0, 0);
                FSF_FlagOff(0x8000);
            }
        }
        FSF_ChangeCamera(prevCamera);
        D_006C6450.unk34 = work->pad.unk6 / 2;
        D_006C6450.unk18 = alpha;
        WIN_TitleScrollDraw(&D_006C6450);
        param.unk0 = 0x426;
        param.unk4 = 1;
        param.unk8 = 8;
        param.unkC = 0x38;
        param.unk10 = 0x1F0;
        param.unk14 = 0x178;
        param.unk18 = alpha;
        param.unk1C = 0xFF;
        param.unk20 = 0x94;
        param.unk24 = 0;
        param.unk28 = (s32)D_006A9DA8;
        param.unk2C = 0;
        param.unk30 = 0;
        param.unk34 = 0;
        param.unk38 = D_006A9DC8;
        WIN_Draw(&param);
        cursor.prim = 0x426;
        cursor.x = 8;
        cursor.y = 0x38;
        cursor.w = 0x1F0;
        cursor.h = 0x178;
        cursor.alpha = alpha;
        cursor.cursor = work->pad.cursor;
        cursor.lineHeight = 0x18;
        cursor.anim = work->cursorAnim;
        cursor.unk24 = D_006A9DA8;
        WIN_DrawCursor2(&cursor);
    } else {
        for (j = 0x426; j < 0x441; j++) {
            hidePrim = B3D_Get2DDrawPrim(j);
            hidePrim->unk8 &= ~1;
        }
        for (j = 0; j < 11; j++) {
            hidePrim = B3D_Get2DDrawPrim(j + 0x41B);
            hidePrim->unk8 &= ~1;
        }
    }
}

/* from ovl/sub/work/n050/func_0069EE60.c */
/* Releases all 2D prims of the item selection window (frame 0x41B.. and the item icons up to 0x440). */
void func_0069EE60(void)
{
    s32 i;

    for (i = 0x41B; i < 0x441; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/n050/func_0069EE98.c */
/* Rebuilds the item selection window's list (items in stock minus the ones in use) and re-creates its frame. */
void func_0069EE98(void)
{
    s32 top;
    s32 cursor;
    SelectItemWinWork *work;
    s32 i;
    u16 itemNo;
    s32 num;
    u16 *list;
    s32 rows;

    work = (SelectItemWinWork *)D_006C6448->state;
    work->itemCount = 0;
    for (i = 0; i < 0x3D7; i++) {
        itemNo = GLB_DATA->unk4[i];
        if (itemNo != 0xFFFF && (s8)GLB_DATA->unk7B2[itemNo] != 0) {
            num = (s8)GLB_DATA->unk7B2[itemNo];
            switch (GLB_DATA->unk22FC[itemNo].unk1F) {
            case 1:
                num -= SUBGAMEN_SelectBusoGetBusoUseNum(itemNo);
                break;
            case 2:
                num -= func_0069F1B0(itemNo);
                break;
            }
            if (num != 0) {
                D_006C54E8[work->itemCount] = itemNo;
                D_006C5C98[work->itemCount] = num;
                D_006C6070[work->itemCount] = SubWinNaibu_ItemUseChk(itemNo);
                work->itemCount++;
            }
        }
    }
    if (work->itemCount == 0) {
        work->pad.unk0 = 1;
        work->pad.unk2 = 1;
    } else {
        rows = (work->itemCount + 1) / 2;
        if (rows >= 14) {
            work->pad.unk2 = rows;
            work->pad.unk0 = 13;
        } else {
            work->pad.unk0 = rows;
            work->pad.unk2 = rows;
        }
    }
    for (i = work->itemCount; i < 0x3D7; i++) {
        D_006C54E8[i] = 0xFFFF;
        D_006C5C98[i] = 0;
        D_006C6070[i] = -1;
    }
    for (i = 0; i < 11; i++) {
        B3D_UnLink2DDrawPrim(i + 0x41B);
    }
    D_006C6450.unk0 = work->camera;
    D_006C6450.unk4 = 0x41B;
    D_006C6450.unk8 = 8;
    D_006C6450.unkC = 0x38;
    D_006C6450.unk10 = 0x1F0;
    D_006C6450.unk14 = 0x178 - (13 - work->pad.unk0) * 0x18;
    D_006C6450.unk1C = 0xFF;
    D_006C6450.unk18 = 0xFF;
    D_006C6450.unk20 = 0x94;
    D_006C6450.unk24 = 0x27;
    D_006C6450.unk28 = 0x142;
    D_006C6450.unk2C = work->pad.unk0;
    D_006C6450.unk30 = work->pad.unk2;
    D_006C6450.unk38 = D_006C53F0;
    D_006C6450.unk3C = D_006C5470;
    D_006C6450.unk34 = 0;
    WIN_TitleScrollDrawInit(&D_006C6450);
    for (i = 0x427; i < 0x441; i++) {
        B3D_Get2DDrawPrim(i)->unk8 &= ~1;
    }
    top = work->pad.unk6;
    cursor = work->pad.cursor;
    WINCMN_CursorPosShusei2(&top, &cursor, work->pad.unk0, work->pad.unk2);
    work->pad.unk4 = work->pad.unk6 = top;
    work->pad.unk8 = work->pad.cursor = cursor;
}

/* from ovl/sub/work/n051/func_0069F1B0.c */
/* Counts how many copies of an item are fitted in the ten slots of the party members' units and of all stocked units. */
s32 func_0069F1B0(s32 itemNo)
{
    s32 count;
    u32 i;
    u32 j;
    GlbRec1DA8 *chara;
    GlbRecBD8 *stock;

    count = 0;
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB90[i].unk0 != 0xFF) {
            chara = &GLB_DATA->unk1DA8[GLB_DATA->unkB90[i].unk0];
            if (chara->unk52[0] == itemNo) count++;
            if (chara->unk52[1] == itemNo) count++;
            if (chara->unk52[2] == itemNo) count++;
            if (chara->unk52[3] == itemNo) count++;
            if (chara->unk52[4] == itemNo) count++;
            if (chara->unk52[5] == itemNo) count++;
            for (j = 0; j < 4; j++) {
                if (chara->unk52[6 + j] == itemNo) count++;
            }
        }
    }
    for (i = 0; (s32)i < 45; i++) {
        stock = &GLB_DATA->unkBD8[i];
        if (stock->unk20[0] != 0xFFFF) {
            if (stock->unk20[0] == itemNo) count++;
            if (stock->unk20[1] == itemNo) count++;
            if (stock->unk20[2] == itemNo) count++;
            if (stock->unk20[3] == itemNo) count++;
            if (stock->unk20[4] == itemNo) count++;
            if (stock->unk20[5] == itemNo) count++;
            for (j = 0; j < 4; j++) {
                if (stock->unk20[6 + j] == itemNo) count++;
            }
        }
    }
    return count;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectTechWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_SelectTechWinInit(void)
{
    D_006C65E4 = NULL;
}

/* from ovl/sub/work/n051/SUBGAMEN_SelectTechWinOpen.c */
/* Opens the technique select window for a party member: builds the technique list and restores that character's last cursor position. */
void SUBGAMEN_SelectTechWinOpen(u8 chara)
{
    s32 top;
    s32 cursor;
    SelectTechWinWork *work;
    s32 lines;

    if (D_006C65E4 != NULL) {
        work = (SelectTechWinWork *)D_006C65E4->state;
        work->state = 1;
        work->result = -1;
        return;
    }
    D_006C65E4 = SYS_RgstTask(func_0069FA08, sizeof(SelectTechWinWork), 0xFF);
    work = (SelectTechWinWork *)D_006C65E4->state;
    work->state = 0;
    work->unk3 = 0;
    work->unk2 = 0;
    work->chara = chara;
    work->unk5 = chara;
    work->unk6 = 0;
    work->fade = 4;
    work->result = -1;
    work->camera = 3;
    work->charaNum = WINCMN_GetZeneiNum() + WINCMN_GetKoeiNum();
    SUBGAMEN_SelectTechWinUpdate(chara);
    if (work->techNum == 0) {
        work->pad.unk0 = 1;
        work->pad.unk2 = 1;
    } else {
        lines = (work->techNum + 1) / 2;
        if (lines > 10) {
            work->pad.unk2 = lines;
            work->pad.unk0 = 10;
        } else {
            work->pad.unk0 = lines;
            work->pad.unk2 = lines;
        }
    }
    if (GLB_DATA->unk22577 == 0) {
        work->pad.unk6 = 0;
        work->pad.unk4 = 0;
        work->pad.cursor = 0;
        work->pad.unk8 = 0;
    } else {
        top = (s16)GLB_DATA->unk22CF0[GLB_DATA->unkB89[chara]][0];
        cursor = (s16)GLB_DATA->unk22CF0[GLB_DATA->unkB89[chara]][1];
        WINCMN_CursorPosShusei2(&top, &cursor, work->pad.unk0, work->pad.unk2);
        GLB_DATA->unk22CF0[GLB_DATA->unkB89[chara]][0] = top;
        GLB_DATA->unk22CF0[GLB_DATA->unkB89[chara]][1] = cursor;
        work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22CF0[GLB_DATA->unkB89[chara]][0];
        work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22CF0[GLB_DATA->unkB89[chara]][1];
    }
    func_0069F858();
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectTechWinSuspendON.c */
void SUBGAMEN_SelectTechWinSuspendON(void)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    work->unk2 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectTechWinSuspendOFF.c */
void SUBGAMEN_SelectTechWinSuspendOFF(void)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    work->state = 1;
    work->unk2 = 0;
    work->result = -1;
}

/* from ovl/sub/work/n051/SUBGAMEN_SelectTechWinClose.c */
/* Closes the technique select window and remembers the character's cursor position. */
void SUBGAMEN_SelectTechWinClose(void)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    work->state = 4;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0] = work->pad.unk6;
        GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1] = work->pad.cursor;
    }
}

/* from ovl/sub/work/port/SUBGAMEN_SelectTechWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_SelectTechWinIsEnd(void)
{
    return D_006C65E4 == NULL;
}

/* from ovl/sub/work/n051/SUBGAMEN_SelectTechWinGetInfo.c */
/* Returns the window's result, the technique under the cursor and the cursor's column. */
void SUBGAMEN_SelectTechWinGetInfo(s32 *info)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    info[0] = work->result;
    info[1] = D_006C6590[work->pad.unk6 + work->pad.cursor];
    info[2] = work->pad.cursor & 1;
}

/* from ovl/sub/work/port/SUBGAMEN_SelectTechWinReset.c */
/* Removes the confirmation window: unlinks its primitives and deletes its task. */
void SUBGAMEN_SelectTechWinReset(void)
{
    if (D_006C65E4 != NULL) {
        func_006A0298();
        SYS_DelTask(D_006C65E4);
        D_006C65E4 = NULL;
    }
}

/* from ovl/sub/work/n051/SUBGAMEN_SelectTechWinUpdate.c */
/* Rebuilds the technique list of a party member: sorted technique numbers and whether each one can be used now. */
void SUBGAMEN_SelectTechWinUpdate(u8 chara)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;
    s32 i;
    u16 id;

    id = 0xFFFF;
    for (i = 27; i >= 0; i--) {
        D_006C6590[i] = id;
    }
    work->techNum = 0;
    for (i = 0; i < 28; i++) {
        id = GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk20[i];
        if (id != 0xFFFF) {
            D_006C6590[i] = id;
            work->techNum++;
        }
    }
    WINCMN_GetTechnicSortList(D_006C6590, work->techNum);
    for (i = 0; i < work->techNum; i++) {
        D_006C65C8[i] = SubWinNaibu_TechUseChk(chara, D_006C6590[i]);
    }
    for (i = work->techNum; i < 20; i++) {
        D_006C65C8[i] = -1;
        work->techNum++;
    }
    for (i = work->techNum; i < 28; i++) {
        D_006C65C8[i] = -1;
    }
}

/* from ovl/sub/work/recovered/SUBGAMEN_SelectTechWinChangeChara.c */
void SUBGAMEN_SelectTechWinChangeChara(u8 chara)
{
    SelectTechWinWork *work = (SelectTechWinWork *)D_006C65E4->state;

    work->unk5 = chara;
}

/* from ovl/sub/work/n051/func_0069F858.c */
/* Sets up the technique select window's scrolling list panel, the character panel, the screen frame and the list frame. */
void func_0069F858(void)
{
    WinDrawInitParam init;
    SelectTechWinWork *work;

    work = (SelectTechWinWork *)D_006C65E4->state;
    D_006C65E8.unk0 = work->camera;
    D_006C65E8.unk4 = 0x441;
    D_006C65E8.unk8 = 8;
    D_006C65E8.unkC = 0x7B;
    D_006C65E8.unk10 = 0x1F0;
    D_006C65E8.unk14 = 0x130 - (10 - work->pad.unk0) * 0x18;
    D_006C65E8.unk1C = 0xFF;
    D_006C65E8.unk18 = 0xFF;
    D_006C65E8.unk20 = 0x94;
    D_006C65E8.unk24 = 0x27;
    D_006C65E8.unk28 = 0xF0;
    D_006C65E8.unk2C = work->pad.unk0;
    D_006C65E8.unk30 = work->pad.unk2;
    D_006C65E8.unk34 = 0;
    D_006C65E8.unk38 = D_006C6498;
    D_006C65E8.unk3C = D_006C6518;
    WIN_TitleScrollDrawInit(&D_006C65E8);
    SUBGAMEN_CharaPanelDrawInit(work->camera, 0x44C, 0, work->chara);
    init.unk0 = work->camera;
    init.unk4 = 0x479;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 5;
    init.unk14 = D_006A9E80;
    init.unk18 = (s32)D_006A9DE8;
    init.unk1C = D_006A9E08;
    init.unk20 = 0;
    init.unk24 = (s32)D_006A9E20;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = work->camera;
    init.unk4 = 0x47E;
    init.unk8 = 0x1F0;
    init.unkC = 0x130;
    init.unk10 = 1;
    init.unk14 = D_006A9E88;
    init.unk18 = 0;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006A9E60;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n052/func_0069FA08.c */
/* Task of the technique select window: switches the shown character, handles the pad, fades and draws the technique list with its TP costs, the frame and the cursor. */
void func_0069FA08(Task *task)
{
    WinCursorParam cursorParam;
    CharaPanelZeneiArg panel;
    WinDrawParam param;
    s32 top;
    s32 cursor;
    SelectTechWinWork *work;
    s32 lines;
    s32 result;
    s32 color;
    s32 row;
    s32 oldCamera;
    s32 i;
    s32 last;
    s32 column;
    u16 id;
    f32 x;
    f32 y;

    work = (SelectTechWinWork *)task->state;
    if (work->unk5 != work->chara) {
        if (GLB_DATA->unk22577 != 0) {
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0] = work->pad.unk6;
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1] = work->pad.cursor;
        }
        work->chara = work->unk5;
        SUBGAMEN_CharaPanelDrawDataUnlink(0x44C, 0);
        SUBGAMEN_CharaPanelDrawInit(work->camera, 0x44C, 0, work->chara);
        SUBGAMEN_SelectTechWinUpdate(work->chara);
        if (work->techNum == 0) {
            work->pad.unk0 = 1;
            work->pad.unk2 = 1;
        } else {
            lines = (work->techNum + 1) / 2;
            if (lines > 10) {
                work->pad.unk2 = lines;
                work->pad.unk0 = 10;
            } else {
                work->pad.unk0 = lines;
                work->pad.unk2 = lines;
            }
        }
        if (GLB_DATA->unk22577 == 0) {
            work->pad.unk4 = work->pad.unk6 = 0;
            work->pad.unk8 = work->pad.cursor = 0;
        } else {
            top = (s16)GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0];
            cursor = (s16)GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1];
            WINCMN_CursorPosShusei2(&top, &cursor, work->pad.unk0, work->pad.unk2);
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0] = top;
            GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1] = cursor;
            work->pad.unk4 = work->pad.unk6 = GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][0];
            work->pad.unk8 = work->pad.cursor = GLB_DATA->unk22CF0[GLB_DATA->unkB89[work->chara]][1];
        }
        for (i = 0x441; i < 0x44C; i++) {
            B3D_UnLink2DDrawPrim(i);
        }
        D_006C65E8.unk0 = work->camera;
        D_006C65E8.unk4 = 0x441;
        D_006C65E8.unk8 = 8;
        D_006C65E8.unkC = 0x7B;
        D_006C65E8.unk10 = 0x1F0;
        D_006C65E8.unk14 = 0x130 - (10 - work->pad.unk0) * 0x18;
        D_006C65E8.unk1C = 0xFF;
        D_006C65E8.unk18 = 0xFF;
        D_006C65E8.unk20 = 0x94;
        D_006C65E8.unk24 = 0x27;
        D_006C65E8.unk28 = 0xF0;
        D_006C65E8.unk2C = work->pad.unk0;
        D_006C65E8.unk30 = work->pad.unk2;
        D_006C65E8.unk34 = 0;
        D_006C65E8.unk38 = D_006C6498;
        D_006C65E8.unk3C = D_006C6518;
        WIN_TitleScrollDrawInit(&D_006C65E8);
    }
    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        result = WIN_PadNyuryoku2(&work->pad);
        if (result == 1) {
            if (D_006C65C8[work->pad.unk6 + work->pad.cursor] == 0) {
                work->result = result;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (result == 2) {
            work->state = 2;
            work->result = result;
            SNDDRV_StartSound(0xFE);
        } else if (result == 5) {
            if (work->charaNum >= 2) {
                work->state = 2;
                work->result = result;
                SNDDRV_StartSound(0xFC);
            }
        } else if (result == 6) {
            if (work->charaNum >= 2) {
                work->state = 2;
                work->result = result;
                SNDDRV_StartSound(0xFC);
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_SelectTechWinReset();
        return;
    }
    if ((s8)work->unk2 == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->unk3 = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->unk3 = ((s8)work->unk3 + 1) % 64;
    }
    SUBGAMEN_SelectTechWinUpdate(work->chara);
    color = work->fade * 0x7F / 4 + 0x80;
    param.unk0 = 0x479;
    param.unk4 = 5;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = color;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = D_006A9E08;
    param.unk28 = 0;
    param.unk2C = (s32)D_006A9E20;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A9E80;
    WIN_Draw(&param);
    panel.prim = 0x44C;
    panel.x = 0x33;
    panel.y = 0x2A;
    panel.alpha = 0xFF;
    if (Naibu_MsJyotaiChk(work->chara, 6) != 1) {
        panel.color = color;
    } else {
        panel.color = color * 4 / 10;
    }
    panel.priority = 0x93;
    panel.no = work->chara;
    panel.camera = work->camera;
    SUBGAMEN_CharaPanelDrawZenei(&panel);
    FSF_SetDispArea(8, 0x7B, 0x1F0, 0x130, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x97);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(color, color, color, 0xFF);
    FSF_MoveFocus(1, 30.0f, 9.0f);
    FSF_Print("Technique");
    row = 0;
    last = work->pad.unk6 + (work->pad.unk0 * 2 - 1);
    i = work->pad.unk6;
    for (; i <= last; i++) {
        id = D_006C6590[i];
        if (id != 0xFFFF) {
            if (D_006C65C8[i] == 0) {
                FSF_SetFontColor(color, color, color, 0xFF);
            } else {
                FSF_SetFontColor(color / 2, color / 2, color / 2, 0xFF);
            }
            column = i & 1;
            x = column ? 261.0f : 21.0f;
            y = row * 0x18 + 0x2A;
            FSF_MoveFocus(1, x, y);
            FSF_Print("%s", &GLB_DATA->unk116D8[id]);
            FSF_FlagOn(0x8000);
            FSF_SetRegion(column ? 0x1BE : 0xCE, 0x1E, 1);
            FSF_MoveFocus(1, column ? 446.0f : 206.0f, y);
            row += column;
            FSF_PrintNum(GLB_DATA->unk116D8[id].unk18, 0x4000);
            FSF_SetRegion(0, 0, 0);
            FSF_FlagOff(0x8000);
        }
    }
    FSF_ChangeCamera(oldCamera);
    D_006C65E8.unk34 = work->pad.unk6 / 2;
    D_006C65E8.unk18 = color;
    WIN_TitleScrollDraw(&D_006C65E8);
    param.unk0 = 0x47E;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x7B;
    param.unk10 = 0x1F0;
    param.unk14 = 0x130;
    param.unk18 = color;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006A9E60;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006A9E88;
    WIN_Draw(&param);
    cursorParam.prim = 0x47E;
    cursorParam.x = 8;
    cursorParam.y = 0x7B;
    cursorParam.w = 0x1F0;
    cursorParam.h = 0x130;
    cursorParam.alpha = color;
    cursorParam.cursor = work->pad.cursor;
    cursorParam.lineHeight = 0x18;
    cursorParam.anim = (s8)work->unk3;
    cursorParam.unk24 = D_006A9E60;
    WIN_DrawCursor2(&cursorParam);
}

/* from ovl/sub/work/n052/func_006A0298.c */
/* Unlinks all 2D draw prims of the technique select window. */
void func_006A0298(void)
{
    s32 prim;

    for (prim = 0x441; prim < 0x47F; prim++) {
        B3D_UnLink2DDrawPrim(prim);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_TimePanelInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_TimePanelInit(void)
{
    D_006C6628 = NULL;
}

/* from ovl/sub/work/n052/SUBGAMEN_TimePanelOpen.c */
/* Opens the play time panel: starts its task, or reopens the panel when the task already runs. */
void SUBGAMEN_TimePanelOpen(void)
{
    TimePanelWork *work;

    if (D_006C6628 != NULL) {
        work = (TimePanelWork *)D_006C6628->state;
        work->state = 2;
        return;
    }
    D_006C6628 = SYS_RgstTask(func_006A0410, sizeof(TimePanelWork), 0);
    if (D_006C6628 == NULL) {
        PS2_SysError2("SUBGAMEN_TIMEPANLEOPEN::RGST TASK FAILED\n");
    }
    work = (TimePanelWork *)D_006C6628->state;
    work->fade = 4;
    work->state = 0;
    work->unk4 = 0;
    work->unk2 = 0;
    work->camera = 3;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TimePanelSuspendON.c */
void SUBGAMEN_TimePanelSuspendON(void)
{
    TimePanelWork *work = (TimePanelWork *)D_006C6628->state;

    work->unk4 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TimePanelSuspendOFF.c */
void SUBGAMEN_TimePanelSuspendOFF(void)
{
    TimePanelWork *work = (TimePanelWork *)D_006C6628->state;

    work->unk4 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TimePanelClose.c */
void SUBGAMEN_TimePanelClose(void)
{
    TimePanelWork *work = (TimePanelWork *)D_006C6628->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_TimePanelIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_TimePanelIsEnd(void)
{
    return D_006C6628 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_TimePanelReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_TimePanelReset(void)
{
    if (D_006C6628 != NULL) {
        if (((InfowWork *)D_006C6628->state)->state != 0) {
            func_006A0838();
        }
        SYS_DelTask(D_006C6628);
        D_006C6628 = NULL;
    }
}

/* from ovl/sub/work/n053/func_006A0410.c */
/* Play time / money panel task: sets up the window prims, then draws the frame, the hour and minute digits, the money and the "TIME" label. */
void func_006A0410(Task *task)
{
    WinDrawParam param;
    WinDrawInitParam init;
    TimePanelWork *work;
    B3d2DDrawPrim *prim;
    WinNoUvwh *digit;
    s32 oldCamera;
    s32 alpha;
    s32 primId;

    work = (TimePanelWork *)task->state;
    switch (work->state) {
    case 0:
        init.unk0 = work->camera;
        init.unk4 = 0x2F8;
        init.unk8 = 0x68;
        init.unkC = 0x42;
        init.unk10 = 0x12;
        init.unk14 = D_006AA058;
        init.unk18 = (s32)D_006A9E90;
        init.unk1C = D_006A9F18;
        init.unk24 = (s32)D_006A9F50;
        init.unk28 = (s32)D_006AA020;
        init.unk20 = 0;
        WIN_DrawInit(&init);
        work->state = 2;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_TimePanelReset();
        return;
    }
    if (work->unk4 == 1) {
        if ((s8)work->fade > 0) {
            work->fade--;
        }
    } else if ((s8)work->fade < 4) {
        work->fade++;
    }
    alpha = 0xFF;
    primId = 0x2F8;

    param.unk0 = primId;
    param.unk4 = 0x12;
    param.unk8 = 8;
    param.unkC = 0x172;
    param.unk10 = 0x68;
    param.unk14 = 0x42;
    param.unk18 = alpha;
    param.unk1C = alpha;
    param.unk20 = 0x8A;
    param.unk24 = D_006A9F18;
    param.unk28 = 0;
    param.unk2C = (s32)D_006A9F50;
    param.unk30 = (s32)D_006AA020;
    param.unk38 = D_006AA058;
    param.unk34 = (s32)D_006A9E90;
    WIN_Draw(&param);

    prim = B3D_Get2DDrawPrim(0x2FD);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playHour / 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    if (GLB_DATA->playHour / 10 == 0) {
        prim->unk8 &= 0xFFFE;
    }
    prim = B3D_Get2DDrawPrim(0x2FE);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playHour % 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    prim = B3D_Get2DDrawPrim(0x300);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playMinute / 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    prim = B3D_Get2DDrawPrim(0x301);
    digit = &((WinNoUvwh *)D_006A9E90)[GLB_DATA->playMinute % 10 + 1];
    prim->unk28 = win_texHList[digit->tex];
    prim->unk2A = digit->u;
    prim->unk2C = digit->v;
    prim->unk2E = digit->w;
    prim->unk30 = digit->h;
    prim = B3D_Get2DDrawPrim(0x2FF);
    prim->unk8 |= 1;
    WINCMN_SetUVWH_NO((WinNoUvwh *)D_006A9E90 + 1, 0x302, GLB_DATA->unk0, 7);

    FSF_SetDispArea(8, 0x172, 0x68, 0x42, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x8F);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_MoveFocus(1, 9.0f, 45.0f);
    FSF_SetFontColor(alpha * 0 / 0xFF, alpha * 0xAC / 0xFF, alpha * 0x64 / 0xFF, 0xFF);
    FSF_Print("TIME");
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n053/func_006A0838.c */
/* Releases the 2D draw prims of the play time / money panel. */
void func_006A0838(void)
{
    s32 i;

    for (i = 0x2F8; i < 0x30A; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_TokushuInfoWinInit.c */
/* Clears the info window task pointer. */
void SUBGAMEN_TokushuInfoWinInit(void)
{
    D_006C66D8 = NULL;
}

/* from ovl/sub/work/n053/SUBGAMEN_TokushuInfoWinOpen.c */
/* Opens the special-ability info window for a party slot (or re-shows it if its task already exists). */
void SUBGAMEN_TokushuInfoWinOpen(u8 slot)
{
    TokushuInfoWinWork *work;

    if (D_006C66D8 != NULL) {
        work = (TokushuInfoWinWork *)D_006C66D8->state;
        work->state = 2;
        return;
    }
    D_006C66D8 = SYS_RgstTask(func_006A0B98, 0x10, 0xFE);
    if (D_006C66D8 == NULL) {
        PS2_SysError2("SUBGAMEN_TOKUSHUINFOWIN_OPEN::RGST TASK FAILED\n");
    }
    work = (TokushuInfoWinWork *)D_006C66D8->state;
    work->unk1 = 4;
    work->item = 0xFF;
    work->part = 0xFFFF;
    work->slot = slot;
    work->state = 0;
    work->unk8 = 0;
    work->unkC = 3;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TokushuInfoWinChangeChara.c */
void SUBGAMEN_TokushuInfoWinChangeChara(u8 memberNo)
{
    TokushuInfoWinWork *work = (TokushuInfoWinWork *)D_006C66D8->state;

    work->slot = memberNo;
}

/* from ovl/sub/work/n053/SUBGAMEN_TokushuInfoWinChangeItem.c */
/* Selects which of the six equipment slots of the window's unit is described (anything else clears it). */
void SUBGAMEN_TokushuInfoWinChangeItem(s32 item)
{
    TokushuInfoWinWork *work;

    work = (TokushuInfoWinWork *)D_006C66D8->state;
    if ((u32)item < 6) {
        work->item = item;
        work->part = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0].unk22[work->item].part;
    } else {
        work->item = 0xFF;
        work->part = 0xFFFF;
    }
}

/* from ovl/sub/work/n053/SUBGAMEN_TokushuInfoWinChangeItem2.c */
/* Shows the given part in the special-ability info window without selecting an equipment slot. */
void SUBGAMEN_TokushuInfoWinChangeItem2(u16 part)
{
    TokushuInfoWinWork *work;

    work = (TokushuInfoWinWork *)D_006C66D8->state;
    work->part = part;
    work->item = 0xFF;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TokushuInfoWinSuspendON.c */
void SUBGAMEN_TokushuInfoWinSuspendON(void)
{
    TokushuInfoWinWork *work = (TokushuInfoWinWork *)D_006C66D8->state;

    work->unk8 = 1;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TokushuInfoWinSuspendOFF.c */
void SUBGAMEN_TokushuInfoWinSuspendOFF(void)
{
    TokushuInfoWinWork *work = (TokushuInfoWinWork *)D_006C66D8->state;

    work->unk8 = 0;
}

/* from ovl/sub/work/recovered/SUBGAMEN_TokushuInfoWinClose.c */
void SUBGAMEN_TokushuInfoWinClose(void)
{
    TokushuInfoWinWork *work = (TokushuInfoWinWork *)D_006C66D8->state;

    work->state = 4;
}

/* from ovl/sub/work/port/SUBGAMEN_TokushuInfoWinIsEnd.c */
/* Returns 1 when the info window task is gone. */
s32 SUBGAMEN_TokushuInfoWinIsEnd(void)
{
    return D_006C66D8 == NULL;
}

/* from ovl/sub/work/port/SUBGAMEN_TokushuInfoWinReset.c */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_TokushuInfoWinReset(void)
{
    if (D_006C66D8 != NULL) {
        if (((InfowWork *)D_006C66D8->state)->state != 0) {
            func_006A15F8();
        }
        SYS_DelTask(D_006C66D8);
        D_006C66D8 = NULL;
    }
}

/* from ovl/sub/work/recovered/func_006A0A88.c */
void func_006A0A88(void)
{
    WinDrawInitParam init;
    TokushuInfoWinWork *work;

    work = (TokushuInfoWinWork *)D_006C66D8->state;
    D_006C6698.unk0 = work->unkC;
    D_006C6698.unk4 = 0x47F;
    D_006C6698.unk8 = 0x101;
    D_006C6698.unkC = 0x15D;
    D_006C6698.unk10 = 0xF7;
    D_006C6698.unk14 = 0x4B;
    D_006C6698.unk1C = 0xFF;
    D_006C6698.unk18 = 0xFF;
    D_006C6698.unk20 = 0x94;
    D_006C6698.unk24 = 0;
    D_006C6698.unk28 = 0;
    D_006C6698.unk2C = 6;
    D_006C6698.unk30 = 6;
    D_006C6698.unk34 = 0;
    D_006C6698.unk38 = D_006C6630;
    D_006C6698.unk3C = D_006C6678;
    WIN_NormalDrawInit(&D_006C6698);
    init.unk0 = work->unkC;
    init.unk4 = 0x484;
    init.unk8 = 0xF7;
    init.unkC = 0x4B;
    init.unk10 = 1;
    init.unk14 = D_006AA090;
    init.unk18 = 0;
    init.unk1C = 0;
    init.unk20 = (s32)D_006AA070;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n054/func_006A0B98.c */
/* Special-ability info window task: fades the frame in/out and prints the selected part's slot, name, power, hit count and special effect. */
void func_006A0B98(Task *task)
{
    char *slotNames[6] = { "MEL", "RNG", "SDR", "RGT", "LFT", "EX" };
    char *typeNames[6] = { "MEL", "RNG", "SDR", "ARM", "ARM", "EX" };
    WinDrawParam param;
    TokushuInfoWinWork *work;
    s32 alpha;
    s32 oldCamera;
    s32 part;
    s32 power;
    s32 pos;
    B3d2DDrawPrim *prim;
    u8 pilot;

    work = (TokushuInfoWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_006A0A88();
        work->state = 2;
    case 2:
        break;
    case 4:
        break;
    }
    if (work->state == 4) {
        SUBGAMEN_TokushuInfoWinReset();
        return;
    }
    if (work->unk8 == 1) {
        if ((s8)work->unk1 > 0) {
            work->unk1--;
        }
    } else if ((s8)work->unk1 < 4) {
        work->unk1++;
    }
    alpha = (s8)work->unk1 * 127 / 4 + 0x80;
    D_006C6698.unk18 = alpha;
    WIN_NormalDraw(&D_006C6698);
    param.unk0 = 0x484;
    param.unk4 = 1;
    param.unk8 = 0x101;
    param.unkC = 0x15D;
    param.unk10 = 0xF7;
    param.unk14 = 0x4B;
    param.unk18 = alpha;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006AA070;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006AA090;
    WIN_Draw(&param);
    if (work->item == 0xFF) {
        if (work->part != 0xFFFF) {
            FSF_SetDispArea(0x101, 0x15D, 0xF7, 0x4B, 0);
            FSF_SetFont(1);
            FSF_SetPriority(0x97);
            FSF_SetCanning(-1);
            oldCamera = FSF_ChangeCamera(work->unkC);
            FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
            FSF_MoveFocus(1, 5.0f, 10.0f);
            FSF_Print("%s", typeNames[TOKUSHU_WEAPON(work->part).unkE]);
            part = work->part;
            FSF_MoveFocus(1, 38.0f, 10.0f);
            FSF_Print("%s", (char *)&GLB_DATA->unk22FC[part]);
            pilot = GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0;
            if ((TOKUSHU_WEAPON(part).unkF >= 5 && TOKUSHU_WEAPON(part).unkF <= 26) || (TOKUSHU_WEAPON(part).unkF >= 31 && TOKUSHU_WEAPON(part).unkF <= 34) || TOKUSHU_WEAPON(part).unkF == 36) {
                if ((s16)GLB_DATA->unk1DA8[pilot].unk16[2] >= 0) {
                    power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[2];
                } else {
                    power = (s16)TOKUSHU_WEAPON(part).unk2;
                }
            } else if ((TOKUSHU_WEAPON(part).unkF >= 1 && TOKUSHU_WEAPON(part).unkF <= 4) || TOKUSHU_WEAPON(part).unkF == 35) {
                if ((s16)GLB_DATA->unk1DA8[pilot].unk16[1] >= 0) {
                    power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[1];
                } else {
                    power = (s16)TOKUSHU_WEAPON(part).unk2;
                }
            } else {
                power = (s16)TOKUSHU_WEAPON(part).unk2;
            }
            if (power > 9999) {
                power = 9999;
            }
            if (power > 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, 10.0f);
                FSF_PrintNum(power, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else if (power < 0) {
                FSF_SetRegion(0xC2, 0x1C, 1);
                FSF_MoveFocus(1, 194.0f, 10.0f);
                FSF_PrintNum(0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 206.0f, 10.0f);
                FSF_Print("\201\174"); /* SJIS dash */
            }
            if (TOKUSHU_WEAPON(part).unk0 != 0) {
                FSF_SetRegion(0xE3, 0xE, 1);
                FSF_MoveFocus(1, 227.0f, 10.0f);
                FSF_PrintNum(TOKUSHU_WEAPON(part).unk0, 0x4000);
                FSF_SetRegion(0, 0, 0);
            } else {
                FSF_MoveFocus(1, 227.0f, 10.0f);
                FSF_Print("\201\174"); /* SJIS dash */
            }
            FSF_MoveFocus(1, 6.0f, 34.0f);
            FSF_Print("SP  :");
            if (TOKUSHU_WEAPON(part).unk6 != 0) {
                FSF_MoveFocus(1, 54.0f, 34.0f);
                FSF_Print("%s", D_006AA098[TOKUSHU_WEAPON(part).unk6 - 1]);
            }
            FSF_ChangeCamera(oldCamera);
        } else {
            prim = B3D_Get2DDrawPrim(0x484);
            prim->unk8 &= ~1;
        }
    } else {
        FSF_SetDispArea(0x101, 0x15D, 0xF7, 0x4B, 0);
        FSF_SetFont(1);
        FSF_SetPriority(0x97);
        FSF_SetCanning(-1);
        oldCamera = FSF_ChangeCamera(work->unkC);
        FSF_SetFontColor(alpha, alpha, alpha, 0xFF);
        pos = ComonNaibu_GetSobiPos(work->slot, work->item);
        FSF_MoveFocus(1, 5.0f, 10.0f);
        FSF_Print("%s", slotNames[pos]);
        part = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0].unk22[work->item].part;
        FSF_MoveFocus(1, 30.0f, 10.0f);
        FSF_Print("%s", (char *)&GLB_DATA->unk22FC[part]);
        pilot = GLB_DATA->unkB90[GLB_DATA->unkB89[work->slot]].unk0;
        if ((TOKUSHU_WEAPON(part).unkF >= 5 && TOKUSHU_WEAPON(part).unkF <= 26) || (TOKUSHU_WEAPON(part).unkF >= 31 && TOKUSHU_WEAPON(part).unkF <= 34) || TOKUSHU_WEAPON(part).unkF == 36) {
            if ((s16)GLB_DATA->unk1DA8[pilot].unk16[2] >= 0) {
                power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[2];
            } else {
                power = (s16)TOKUSHU_WEAPON(part).unk2;
            }
        } else if ((TOKUSHU_WEAPON(part).unkF >= 1 && TOKUSHU_WEAPON(part).unkF <= 4) || TOKUSHU_WEAPON(part).unkF == 35) {
            if ((s16)GLB_DATA->unk1DA8[pilot].unk16[1] >= 0) {
                power = (s16)TOKUSHU_WEAPON(part).unk2 + (s16)GLB_DATA->unk1DA8[pilot].unk16[1];
            } else {
                power = (s16)TOKUSHU_WEAPON(part).unk2;
            }
        } else {
            power = (s16)TOKUSHU_WEAPON(part).unk2;
        }
        if (power > 9999) {
            power = 9999;
        }
        if (power > 0) {
            FSF_SetRegion(0xC2, 0x1C, 1);
            FSF_MoveFocus(1, 194.0f, 10.0f);
            FSF_PrintNum(power, 0x4000);
            FSF_SetRegion(0, 0, 0);
        } else if (power < 0) {
            FSF_SetRegion(0xC2, 0x1C, 1);
            FSF_MoveFocus(1, 194.0f, 10.0f);
            FSF_PrintNum(0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        } else {
            FSF_MoveFocus(1, 206.0f, 10.0f);
            FSF_Print("\201\174"); /* SJIS dash */
        }
        if (TOKUSHU_WEAPON(part).unk0 != 0) {
            FSF_SetRegion(0xE3, 0xE, 1);
            FSF_MoveFocus(1, 227.0f, 10.0f);
            FSF_PrintNum(TOKUSHU_WEAPON(part).unk0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        } else {
            FSF_MoveFocus(1, 227.0f, 10.0f);
            FSF_Print("\201\174"); /* SJIS dash */
        }
        FSF_MoveFocus(1, 6.0f, 34.0f);
        FSF_Print("SP:");
        if (TOKUSHU_WEAPON(part).unk6 != 0) {
            FSF_MoveFocus(1, 54.0f, 34.0f);
            FSF_Print("%s", D_006AA098[TOKUSHU_WEAPON(part).unk6 - 1]);
        }
        FSF_ChangeCamera(oldCamera);
    }
}

/* from ovl/sub/work/n054/func_006A15F8.c */
/* Releases the 2D draw prims of the special-ability info window. */
void func_006A15F8(void)
{
    s32 i;

    for (i = 0x47F; i < 0x485; i++) {
        B3D_UnLink2DDrawPrim(i);
    }
}

/* from ovl/sub/work/port/SUBGAMEN_WarningWinInit.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_WarningWinInit(void)
{
    SUBGAMEN_KakuninWinInit();
}

/* from ovl/sub/work/n054/SUBGAMEN_WarningWinOpen.c */
/* Opens a warning window (confirmation window without choices); message 0x1F picks its text by the length of the 0xFFFF-terminated list. */
void SUBGAMEN_WarningWinOpen(s32 msgNo, u16 *msg)
{
    KakuninWinParam param;
    s32 count;
    u16 *p;

    if (msgNo == 0x1F) {
        count = 0;
        while (msg[count] != 0xFFFF) {
            count++;
        }
        msgNo = msgNo + count - 2;
    }
    param.unk0 = kakuninMsgStr[msgNo];
    param.msg16 = msg;
    param.choiceCount = 0;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/sub/work/port/SUBGAMEN_WarningWinClose.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_WarningWinClose(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/sub/work/n054/SUBGAMEN_WarningWinGetInfo.c */
/* Gets the warning window's result. */
void SUBGAMEN_WarningWinGetInfo(s32 *result)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    *result = info.result;
}

/* from ovl/sub/work/port/SUBGAMEN_WarningWinIsEnd.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_WarningWinIsEnd(void)
{
    SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/sub/work/port/SUBGAMEN_WarningWinReset.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_WarningWinReset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/sub/work/port/SUBGAMEN_DelSobiSelectWinInit.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_DelSobiSelectWinInit(void)
{
    SUBGAMEN_KakuninWinInit();
}

/* from ovl/sub/work/n055/SUBGAMEN_DelSobiSelectWinOpen.c */
/* Opens the "remove which equipment" window: one choice per given slot (ordered by part) plus cancel. */
void SUBGAMEN_DelSobiSelectWinOpen(s32 msgNo, u8 chara, s32 slotA, s32 slotB)
{
    KakuninWinParam param;
    s32 count;
    s32 i;
    s32 *choice;
    s32 n;

    count = 1;
    if (slotA != -1) {
        count = 2;
    }
    if (slotB != -1) {
        count++;
    }
    param.unk0 = kakuninMsgStr[msgNo];
    param.msg16 = NULL;
    param.msg32 = NULL;
    param.choiceCount = count;
    if (count < 3) {
        if (slotA != -1) {
            D_006C6720[0] = slotA;
        } else {
            D_006C6720[0] = slotB;
        }
        D_006C6720[1] = -1;
    } else {
        if (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk3A[slotA].part < GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk3A[slotB].part) {
            D_006C6720[0] = slotA;
            D_006C6720[1] = slotB;
        } else if (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk3A[slotA].part > GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk3A[slotB].part) {
            D_006C6720[0] = slotB;
            D_006C6720[1] = slotA;
        } else if (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk3A[slotA].type < GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk3A[slotB].type) {
            D_006C6720[0] = slotA;
            D_006C6720[1] = slotB;
        } else {
            D_006C6720[0] = slotB;
            D_006C6720[1] = slotA;
        }
    }
    param.choice[count - 1] = (s32)D_006AA0C0;
    D_006C6728 = count;
    n = 0;
    for (i = 0; i < 2; i++) {
        if (D_006C6720[i] != -1) {
            memcpy(D_006C66E0[i], D_006B3130, 8);
            strcat(D_006C66E0[i], (char *)&GLB_DATA->unk22FC[GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[chara]].unk0].unk22[D_006C6720[i]].part]);
            param.choice[n] = (s32)D_006C66E0[i];
            n++;
        }
    }
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/sub/work/port/SUBGAMEN_DelSobiSelectWinClose.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_DelSobiSelectWinClose(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/sub/work/n055/SUBGAMEN_DelSobiSelectWinGetInfo.c */
/* Gets the remove-equipment window's result: info[0] = 1 chosen / 2 cancelled / -1 none, info[1] = the chosen slot. */
void SUBGAMEN_DelSobiSelectWinGetInfo(s32 *info)
{
    KakuninWinInfo win;

    SUBGAMEN_KakuninWinGetInfo(&win);
    if (win.result == 1) {
        if (win.type == D_006C6728 - 1) {
            info[0] = 2;
            info[1] = -1;
        } else {
            info[0] = win.result;
            info[1] = D_006C6720[win.type];
        }
    } else if (win.result == 2) {
        info[0] = win.result;
        info[1] = -1;
    } else {
        info[0] = -1;
        info[1] = -1;
    }
}

/* from ovl/sub/work/port/SUBGAMEN_DelSobiSelectWinIsEnd.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_DelSobiSelectWinIsEnd(void)
{
    SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/sub/work/port/SUBGAMEN_DelSobiSelectWinReset.c */
/* Removes the fade task and its resources. */
void SUBGAMEN_DelSobiSelectWinReset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/sub/work/port/YESNOMESW_Init.c */
/* Removes the fade task and its resources. */
void YESNOMESW_Init(void)
{
    SUBGAMEN_KakuninWinInit();
}

/* from ovl/sub/work/port/YESNOMESW_Open.c */
/* Opens the yes/no window for a message; messages 0x23 and 0x24 have their own pair of answers. */
void YESNOMESW_Open(s32 msgNo, s32 *msg)
{
    KakuninWinParam param;
    s32 choice;

    if (msgNo == 0x23) {
        choice = 0;
        *(s32 *)&param.type = 0;
    } else if (msgNo == 0x24) {
        choice = 2;
        *(s32 *)&param.type = 0;
    } else {
        choice = 4;
        *(s32 *)&param.type = 1;
    }
    param.unk0 = kakuninMsgStr[msgNo];
    param.choice[0] = D_006AA0C8[choice];
    param.choice[1] = D_006AA0C8[choice + 1];
    param.choiceCount = 2;
    param.msg32 = msg;
    param.msg16 = NULL;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/sub/work/port/YESNOMESW_Close.c */
/* Removes the fade task and its resources. */
void YESNOMESW_Close(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/sub/work/port/YESNOMESW_GetInfo.c */
/* Gets the yes/no window's result; "no" picked in a type 1 window is reported as 2. */
void YESNOMESW_GetInfo(s32 *result)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 1) {
        info.result = 2;
    }
    *result = info.result;
}

/* from ovl/sub/work/port/YESNOMESW_IsEnd.c */
/* Removes the fade task and its resources. */
void YESNOMESW_IsEnd(void)
{
    SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/sub/work/port/YESNOMESW_Reset.c */
/* Removes the fade task and its resources. */
void YESNOMESW_Reset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/sub/work/port/AUTOSOBI_WinOpen.c */
/* Opens the auto-equip window: a confirmation window with three choices. */
void AUTOSOBI_WinOpen(void)
{
    KakuninWinParam param;

    param.unk0 = D_006A7EF4;
    param.choice[0] = D_006AA0E8[0];
    param.choice[1] = D_006AA0E8[1];
    param.choice[2] = D_006AA0E8[2];
    param.choiceCount = 3;
    param.msg16 = NULL;
    param.msg32 = NULL;
    *(s32 *)&param.type = 0;
    SUBGAMEN_KakuninWinOpen(&param);
}

/* from ovl/sub/work/port/AUTOSOBI_WinClose.c */
/* Removes the fade task and its resources. */
void AUTOSOBI_WinClose(void)
{
    SUBGAMEN_KakuninWinClose();
}

/* from ovl/sub/work/port/AUTOSOBI_WinGetInfo.c */
/* Gets the auto-equip window's result and type; result 1 in a type 2 window is reported as 2. */
void AUTOSOBI_WinGetInfo(KakuninWinInfo *out)
{
    KakuninWinInfo info;

    SUBGAMEN_KakuninWinGetInfo(&info);
    if (info.result == 1 && info.type == 2) {
        info.result = 2;
    }
    out->result = info.result;
    out->type = info.type;
}

/* from ovl/sub/work/port/AUTOSOBI_WinIsEnd.c */
/* Removes the fade task and its resources. */
void AUTOSOBI_WinIsEnd(void)
{
    SUBGAMEN_KakuninWinIsEnd();
}

/* from ovl/sub/work/port/AUTOSOBI_WinReset.c */
/* Removes the fade task and its resources. */
void AUTOSOBI_WinReset(void)
{
    SUBGAMEN_KakuninWinReset();
}

/* from ovl/sub/work/n055/ZUKAN_Init.c */
/* Clears the enemy encyclopedia's state: tasks, selected enemy and main state. */
void ZUKAN_Init(void)
{
    D_006C6C30 = NULL;
    D_006C6C34 = NULL;
    D_006C6D98 = 0;
    D_006C6D9C = 0;
    D_006C6C78 = 0;
    D_006C6C7C = 0;
    D_006C6C80 = 0;
}

/* from ovl/sub/work/n055/ZUKAN_Main.c */
/* Enemy encyclopedia main: enemy list, then the enemy's data window and model viewer (L1/R1 step to the previous/next known enemy); returns 1 when left. */
s32 ZUKAN_Main(void)
{
    ZukanListWinResult win;
    s32 old;
    s32 id;
    s32 kind;

    if (D_006C6C78 == 0) {
        if (D_006C6C34 != NULL) {
            PS2_SysError2("zukan:task error 1 (ZUKAN_Start)\n");
        }
        if (D_006C6C30 != NULL) {
            PS2_SysError2("zukan:task error 2 (ZUKAN_Start)\n");
        }
        func_006A20D0(D_006C6D98);
        D_006C6C78 = 1;
    } else if (D_006C6C78 == 1) {
        func_006A4110(&win);
        if (win.result == 2) {
            func_006A39D0();
            func_006A2268();
            return 1;
        }
        if (win.result == 1) {
            func_006A40F8();
            D_006C6D98 = win.index;
            func_006A2078(win.index);
            D_006C6C78 = 2;
        }
    } else if (D_006C6C78 == 2) {
        if (func_006A3598() == 2) {
            func_006A4148(D_006C6D98);
            D_006C6C78 = 3;
        }
    } else if (D_006C6C78 == 3) {
        if (func_006A4148(D_006C6D98) != 0) {
            func_006A35C0();
            func_517EF8(2);
            D_006C6C78 = 4;
        } else {
            if (sys_padTrig[0] & 4) {
                old = D_006C6D98;
                do {
                    D_006C6D98--;
                    if (D_006C6D98 < 0) {
                        D_006C6D98 = 0x10D;
                    }
                    id = D_006ACD00[D_006C6D98].id;
                    kind = 0x67;
                    if (id >= 0x100) {
                        id -= 0x100;
                        kind = 0x68;
                    }
                } while (EvtGetHairetsu(kind, id) == 0);
                if (old != D_006C6D98) {
                    ((Sub6A2358Work *)D_006C6C34->state)->unk2 = D_006C6D98;
                    func_517EF8(2);
                    B3D_DelAnimation(0x16);
                    SNDDRV_StartSound(0xFC);
                }
            } else if (sys_padTrig[0] & 8) {
                old = D_006C6D98;
                do {
                    D_006C6D98++;
                    if (D_006C6D98 >= 0x10E) {
                        D_006C6D98 = 0;
                    }
                    id = D_006ACD00[D_006C6D98].id;
                    kind = 0x67;
                    if (id >= 0x100) {
                        id -= 0x100;
                        kind = 0x68;
                    }
                } while (EvtGetHairetsu(kind, id) == 0);
                if (old != D_006C6D98) {
                    ((Sub6A2358Work *)D_006C6C34->state)->unk2 = D_006C6D98;
                    func_517EF8(2);
                    B3D_DelAnimation(0x16);
                    SNDDRV_StartSound(0xFC);
                }
            }
        }
    } else if (D_006C6C78 == 4) {
        D_006C6C78 = 1;
        B3D_DelAnimation(0x16);
        func_006A20D0(D_006C6D98);
    }
    return 0;
}

/* from ovl/sub/work/n055/func_006A2078.c */
/* Opens the enemy data window for one enemy (TEKIDATA_Start). */
void func_006A2078(u32 enemyNo)
{
    if (enemyNo >= 0x10E) {
        PS2_SysError2("tekidata:enemyNo error [%d] (TEKIDATA_Start)\n", enemyNo);
    }
    func_006A22B8(enemyNo, 0x60);
    ((Sub6A2358Work *)D_006C6C34->state)->unk1 = 0;
}

/* from ovl/sub/work/n055/func_006A20D0.c */
/* Opens the encyclopedia's enemy list window with the cursor on the given entry; marks which enemies are known. */
void func_006A20D0(s32 cursor)
{
    ZukanListWinWork *work;
    s32 i;
    s32 kind;
    s32 id;

    if (D_006C6C30 != NULL) {
        work = (ZukanListWinWork *)D_006C6C30->state;
        work->state = 1;
        work->result = -1;
    } else {
        D_006C6C30 = SYS_RgstTask(func_006A3B48, 0x20, 0xFE);
        work = (ZukanListWinWork *)D_006C6C30->state;
        for (i = 0; i < 0x10E; i++) {
            if (D_006ACD00[i].id < 0x100) {
                kind = 0x67;
                id = D_006ACD00[i].id;
            } else {
                kind = 0x68;
                id = D_006ACD00[i].id - 0x100;
            }
            if (EvtGetHairetsu(kind, id) != 0) {
                D_006C6C88[i] = 1;
            } else {
                D_006C6C88[i] = 0;
            }
        }
        work->fade = 4;
        work->result = -1;
        work->camera = 3;
        work->pad.unk0 = 0xD;
        work->pad.unk2 = 0x87;
        work->state = 0;
        work->unk3 = 0;
        work->unk2 = 0;
        work->unk1C = 0;
        if (0x87 - cursor / 2 >= 0xD) {
            if (cursor & 1) {
                work->pad.unk6 = cursor - 1;
                work->pad.cursor = 1;
                work->pad.unk4 = cursor - 1;
                work->pad.unk8 = 1;
            } else {
                work->pad.unk6 = cursor;
                work->pad.cursor = 0;
                work->pad.unk4 = cursor;
                work->pad.unk8 = 0;
            }
        } else {
            work->pad.unk6 = 0xF4;
            work->pad.cursor = cursor - 0xF4;
            work->pad.unk4 = 0xF4;
            work->pad.unk8 = cursor - 0xF4;
        }
        INFOW_ChangeMessage(0x1A, NULL);
    }
}

/* from ovl/sub/work/port/func_006A2268.c */
/* Removes the info window task and its draw prims. */
void func_006A2268(void)
{
    if (D_006C6C30 != NULL) {
        if (((InfowWork *)D_006C6C30->state)->state != 0) {
            func_006A40F8();
        }
        SYS_DelTask(D_006C6C30);
        D_006C6C30 = NULL;
    }
}

/* from ovl/sub/work/n055/func_006A22B8.c */
/* Opens the enemy data window (or reopens the existing one) for the given enemy. */
void func_006A22B8(s32 enemyNo, s32 arg1)
{
    Sub6A2358Work *work;

    if (D_006C6C34 != NULL) {
        work = (Sub6A2358Work *)D_006C6C34->state;
        work->state = 2;
        work->unk8 = -1;
    } else {
        D_006C6C34 = SYS_RgstTask(func_006A2580, 0x18, 0xFE);
        work = (Sub6A2358Work *)D_006C6C34->state;
        work->unk2 = enemyNo;
        work->unk8 = -1;
        work->unk10 = arg1;
        work->unkC = 3;
        work->state = 0;
        work->fade = 0;
        work->unk1 = 1;
    }
}

/* from ovl/sub/work/n055/func_006A2358.c */
/* Sets up the panels of the enemy data window (frame, four small panels and the contents panel). */
void func_006A2358(void)
{
    WinDrawInitParam init;
    Sub6A2358Work *work = (Sub6A2358Work *)D_006C6C34->state;

    init.unk0 = 0x12;
    init.unk4 = 0x297;
    init.unk8 = 0x1F0;
    init.unkC = 0x3C;
    init.unk10 = 9;
    init.unk14 = D_006AD868;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A0;
    init.unk8 = 0xF6;
    init.unkC = 0xD3;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xA;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xA2;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A1;
    init.unk8 = 0xB6;
    init.unkC = 0x14;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xB;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xB4;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A2;
    init.unk8 = 0xB6;
    init.unkC = 0x14;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xC;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xC6;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = 0x12;
    init.unk4 = 0x2A3;
    init.unk8 = 0x136;
    init.unkC = 0x28;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xD;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xD8;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    init.unk0 = work->unkC;
    init.unk4 = 0x2A4;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 1;
    init.unk14 = D_006AD868 + 0xE;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = D_006AD588 + 0xEA;
    init.unk20 = 0;
    init.unk24 = 0;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n056/func_006A2580.c */
/* Task of the screen set up by func_006A2358: fades it in (8 steps), waits, fades out and deletes itself. */
void func_006A2580(Task *task)
{
    Sub6A2358Work *work = (Sub6A2358Work *)task->state;
    s32 i;
    s32 frames;
    u32 rest;

    switch (work->state) {
    case 0:
        func_006A2358();
        work->lastVsync = SYS_GetVsyncCnt();
        work->state = 1;
        B3D_CreateCamera(0x12);
        ((B3dCameraParam *)B3D_GetCamera(0x12))->flags |= 3;
        break;
    case 1:
        if (work->fade >= 8) {
            work->state = 2;
        }
        break;
    case 2:
        break;
    case 3:
        work->unk8 = 2;
        work->state = 4;
        SNDDRV_StartSound(0xFE);
        break;
    case 4:
        break;
    case 5:
        for (i = 0; i < 9; i++) {
            B3D_UnLink2DDrawPrim(i + 0x297);
        }
        B3D_UnLink2DDrawPrim(0x2A0);
        B3D_UnLink2DDrawPrim(0x2A1);
        B3D_UnLink2DDrawPrim(0x2A2);
        B3D_UnLink2DDrawPrim(0x2A3);
        B3D_UnLink2DDrawPrim(0x2A4);
        break;
    }
    frames = func_006A35D8(work);
    for (i = 0; i < frames; i++) {
        if (work->state < 3) {
            if (work->fade < 8) {
                work->fade++;
            }
        } else if (work->state == 4) {
            if (work->fade > 0) {
                work->fade--;
            }
            if (work->fade == 0) {
                work->state = 5;
            }
        }
        if (work->state == 5) {
            break;
        }
    }
    /* Both arms are the same in the original (probably a wrap-around macro); the compare survives as dead code. */
    rest = SYS_GetVsyncCnt() < work->lastVsync
        ? (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal()
        : (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal();
    if (rest == 0) {
        work->lastVsync = SYS_GetVsyncCnt();
    } else {
        work->lastVsync = SYS_GetVsyncCnt() - rest;
    }
    if (work->state == 5) {
        SYS_DelTask(D_006C6C34);
        B3D_DelCamera(0x12);
        D_006C6C34 = NULL;
    } else {
        func_006A27B0(work);
    }
}

/* from ovl/sub/work/n057/func_006A27B0.c */
/* Draws the enemy data window: frame and panels, the enemy's summary line, its weapons (melee, ranged), boost and technique lists with their values, and the experience, credit and salvage rewards. */
void func_006A27B0(Sub6A2358Work *work)
{
    WinDrawParam param;
    s16 slideX[8] = { 0, 65, 121, 167, 202, 227, 242, 248 };
    s32 ids[32];
    s32 values[32];
    s32 sorted[32];
    u16 items[8];
    u16 counts[8];
    s32 i;
    s32 id;
    GlbRec144C8 *pilot;
    s32 oldCamera;
    s32 color = 0xFF;
    GlbRec1BAE8 *ms;
    s32 weaponNum;
    u8 kind;
    f32 lineY;
    s32 num;
    s32 alpha;
    s32 y;

    alpha = work->fade * 0xFF / 8;
    param.unk0 = 0x297;
    param.unk4 = 9;
    param.unk8 = 8;
    param.unkC = 0;
    param.unk10 = 0x1F0;
    param.unk14 = 0x3C;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD588;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD868;
    WIN_Draw(&param);

    param.unk0 = 0x2A0;
    param.unk4 = 1;
    param.unk8 = work->unk1 ? slideX[work->fade - 1] - 0xF0 : 8;
    param.unkC = 0x42;
    param.unk10 = 0xF6;
    param.unk14 = 0xD3;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872;
    WIN_Draw(&param);

    param.unk0 = 0x2A1;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x18A;
    param.unk10 = 0xB6;
    param.unk14 = 0x14;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x12;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 1;
    WIN_Draw(&param);

    param.unk0 = 0x2A2;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x18A;
    param.unk10 = 0xB6;
    param.unk14 = 0x14;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x24;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 2;
    WIN_Draw(&param);

    param.unk0 = 0x2A3;
    param.unk4 = 1;
    param.unk8 = 0xC2;
    param.unkC = 0x18A;
    param.unk10 = 0x136;
    param.unk14 = 0x28;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x36;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 3;
    WIN_Draw(&param);

    param.unk0 = 0x2A4;
    param.unk4 = 1;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = color;
    param.unk1C = alpha;
    param.unk20 = 0x94;
    param.unk24 = D_006AD62A + 0x48;
    param.unk28 = 0;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = (s32)D_006AD570;
    param.unk38 = D_006AD872 + 4;
    WIN_Draw(&param);

    FSF_SetDispArea(8, 0, 0x1F0, 0x3C, 0);
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(color, color, color, alpha);
    oldCamera = FSF_ChangeCamera(0x12);
    func_006A3668(work->unk2, 2.0f, 16.0f);
    FSF_ChangeCamera(oldCamera);

    FSF_SetDispArea(work->unk1 ? slideX[work->fade - 1] - 0xF0 : 8, 0x42, 0xF6, 0xD3, 0);
    y = 8;
    weaponNum = 0;
    FSF_SetFont(1);
    FSF_SetCanning(-1);
    FSF_SetPriority(0x96);
    FSF_SetFontColor(color, color, color, alpha);
    oldCamera = FSF_ChangeCamera(0x12);

    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk2];
    for (; weaponNum < 6 && ms->unk22[weaponNum].type != 0xFFFF; weaponNum++) {
    }
    for (i = 0; i < weaponNum; i++) {
        kind = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF;
        if (kind < 5 || kind == 0x23) {
            lineY = y;
            y += 0x14;
            FSF_MoveFocus(1, 6.0f, lineY);
            FSF_Print("MEL");
            FSF_MoveFocus(1, 38.0f, lineY);
            FSF_Print("%s", &GLB_DATA->unk22FC[ms->unk22[i].part]);
            FSF_SetRegion(0xD6, 0x15, 1);
            FSF_MoveFocus(1, 214.0f, lineY);
            FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unk0, 0x4000);
            FSF_SetRegion(0, 0, 0);
        }
    }

    num = 0;
    for (i = 0; i < weaponNum; i++) {
        kind = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unkF;
        if ((kind >= 5 && kind < 0x1B) || (kind >= 0x1F && kind < 0x23) || kind == 0x24) {
            ids[num] = ms->unk22[i].part;
            values[num] = GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20].unk0;
            num++;
        }
    }
    func_006A4950(ids, values, sorted, num);
    for (i = 0; i < num; i++) {
        lineY = y;
        y += 0x14;
        FSF_MoveFocus(1, 6.0f, lineY);
        FSF_Print("RNG");
        FSF_MoveFocus(1, 38.0f, lineY);
        FSF_Print("%s", &GLB_DATA->unk22FC[sorted[i]]);
        FSF_SetRegion(0xD6, 0x15, 1);
        FSF_MoveFocus(1, 214.0f, lineY);
        FSF_PrintNum(GLB_DATA->unkBFA8[GLB_DATA->unk22FC[sorted[i]].unk20].unk0, 0x4000);
        FSF_SetRegion(0, 0, 0);
    }

    pilot = &GLB_DATA->unk144C8[GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk4];
    num = 0;
    for (i = 0; i < 14 && (id = pilot->unk54[i]) != 0xFFFF; i++) {
        ids[num] = id;
        values[num] = GLB_DATA->unk12024[id].unk18;
        num++;
    }
    func_006A4950(ids, values, sorted, num);
    for (i = 0; i < num; i++) {
        lineY = y;
        y += 0x14;
        FSF_MoveFocus(1, 6.0f, lineY);
        FSF_Print("BST");
        FSF_MoveFocus(1, 38.0f, lineY);
        FSF_Print("%s", &GLB_DATA->unk12024[sorted[i]]);
        FSF_SetRegion(0xD6, 0x15, 1);
        FSF_MoveFocus(1, 214.0f, lineY);
        FSF_PrintNum(GLB_DATA->unk12024[sorted[i]].unk18, 0x4000);
        FSF_SetRegion(0, 0, 0);
    }

    num = 0;
    for (i = 0; i < 28 && (id = pilot->unk1C[i]) != 0xFFFF; i++) {
        ids[num] = id;
        values[num] = GLB_DATA->unk116D8[id].unk18;
        num++;
    }
    func_006A4950(ids, values, sorted, num);
    for (i = 0; i < num; i++) {
        lineY = y;
        y += 0x14;
        FSF_MoveFocus(1, 6.0f, lineY);
        FSF_Print("TEC");
        FSF_MoveFocus(1, 38.0f, lineY);
        FSF_Print("%s", &GLB_DATA->unk116D8[sorted[i]]);
        FSF_SetRegion(0xD6, 0x15, 1);
        FSF_MoveFocus(1, 214.0f, lineY);
        FSF_PrintNum(GLB_DATA->unk116D8[sorted[i]].unk18, 0x4000);
        FSF_SetRegion(0, 0, 0);
    }

    FSF_SetDispArea(0xE, 0x18C, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("Experience");
    FSF_SetRegion(0x5C, 0x30, 1);
    FSF_PrintRegion("%d", GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unkC);
    FSF_SetDispArea(0xA0, 0x18C, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("EXP");

    FSF_SetDispArea(0xE, 0x1A0, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("CREDIT");
    FSF_SetRegion(0x5C, 0x30, 1);
    FSF_PrintRegion("%d", GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unkE);
    FSF_SetDispArea(0xA0, 0x1A0, 0xC8, 0x20, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("Ct");

    FSF_SetDispArea(0xC8, 0x18C, 0xC8, 0x10, 0);
    FSF_SetFont(1);
    FSF_SetPriority(0xFE);
    FSF_ChangeCamera(0x12);
    FSF_Print("Salvage");
    if (GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk6 != 0xFFFF) {
        items[0] = GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk6;
        items[1] = GLB_DATA->unk12FB0[D_006ACD00[work->unk2].id].unk8;
        items[2] = 0xFFFF;
        counts[0] = 1;
        counts[1] = 1;
        counts[2] = 0;
        func_006A4A28(items, counts);
        if (items[0] != 0xFFFF && counts[0] != 0) {
            FSF_SetDispArea(0x10A, 0x18C, 0xC8, 0x10, 0);
            FSF_SetFont(1);
            FSF_SetPriority(0xFE);
            FSF_ChangeCamera(0x12);
            FSF_Print("%s", &GLB_DATA->unk22FC[items[0]]);
        }
        if (items[1] != 0xFFFF && counts[1] != 0) {
            FSF_SetDispArea(0x10A, 0x1A0, 0xC8, 0x10, 0);
            FSF_SetFont(1);
            FSF_SetPriority(0xFE);
            FSF_ChangeCamera(0x12);
            FSF_Print("%s", &GLB_DATA->unk22FC[items[1]]);
        }
    }
    FSF_ChangeCamera(oldCamera);
}

/* from ovl/sub/work/n058/func_006A3598.c */
/* Returns the state byte of the task in D_006C6C34 (0 when that task does not exist). */
u8 func_006A3598(void)
{
    if (D_006C6C34 == NULL) {
        return 0;
    }
    return D_006C6C34->state[0];
}

/* from ovl/sub/work/recovered/func_006A35C0.c */
void func_006A35C0(void)
{
    Sub6A2358Work *work = (Sub6A2358Work *)D_006C6C34->state;

    work->state = 5;
}

/* from ovl/sub/work/n058/func_006A35D8.c */
/* Returns the number of frames that passed since work->lastVsync. */
s32 func_006A35D8(Sub6A2358Work *work)
{
    if ((u32)SYS_GetVsyncCnt() >= work->lastVsync) {
        return (SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
    }
    return (s32)(SYS_GetVsyncCnt() - work->lastVsync) / SYS_GetVsyncVal();
}

/* from ovl/sub/work/n058/func_006A3668.c */
/* tdwDrawFontEnemyInfo: prints one enemy's data line at (x, y): name, HP, EN, status and special abilities. */
void func_006A3668(u32 enemyNo, f32 x, f32 y)
{
    ZukanEnemyEntry *entry;
    GlbRec1BAE8 *ms;
    f32 column;
    f32 right;
    f32 line1;
    f32 line2;
    char buf[16]; /* unused in the retail build; still reserves its stack slot */

    if (enemyNo >= 0x10E) {
        PS2_SysError2("tekidata:enemyNo error [%d] (tdwDrawFontEnemyInfo)\n", enemyNo);
    }
    column = 120.0f;
    FSF_SetFont(1);
    entry = &D_006ACD00[enemyNo];
    ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[entry->id].unk2];
    line1 = y + 2.0f;
    FSF_MoveFocus(1, x + 1.0f + 4.0f, line1);
    FSF_Print("%s", entry->name);
    FSF_MoveFocus(1, x + 125.0f + column, line1);
    FSF_Print("HP");
    FSF_SetRegion(0x10B, 0x20, 1);
    FSF_MoveFocus(1, x + 147.0f + column, line1);
    FSF_PrintNum(ms->unk14, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, x + 184.0f + column, line1);
    FSF_Print("/");
    FSF_SetRegion(0x13E, 0x20, 1);
    FSF_MoveFocus(1, x + 198.0f + column, line1);
    FSF_PrintNum(ms->unk14, 0x4000);
    FSF_SetRegion(0, 0, 0);
    right = x + 466.0f;
    FSF_MoveFocus(1, right, line1);
    FSF_Print("EN");
    FSF_SetRegion(0x1D2, 0x10, 1);
    line2 = y + 22.0f;
    FSF_MoveFocus(1, right, line2);
    FSF_PrintNum((s8)ms->unk13, 0x4000);
    FSF_SetRegion(0, 0, 0);
    FSF_MoveFocus(1, x + 352.0f, line1);
    if (ms->unk5C & 2) {
        FSF_Print("%s", sntwin_msStatusStr[0]);
    }
    if (ms->unk5C & 8) {
        FSF_Print("%s", sntwin_msStatusStr[1]);
    }
    if (ms->unk5C & 0x20) {
        FSF_Print("%s", sntwin_msStatusStr[2]);
    }
    FSF_MoveFocus(1, x + 6.0f, line2);
    FSF_Print("SP");
    FSF_MoveFocus(1, x + 53.0f, line2);
    if (ms->unk60 & 0x10) {
        FSF_Print("BeamPrf ");
    }
    if (ms->unk60 & 0x20) {
        FSF_Print("BltPrf ");
    }
    if (ms->unk60 & 0x40) {
        FSF_Print("MelPrf ");
    }
    if (ms->unk60 & 0x1C00) {
        FSF_Print("Slf-Rcvr");
    }
}

/* from ovl/sub/work/recovered/func_006A39D0.c */
void func_006A39D0(void)
{
    s32 id;

    for (id = 0x41B; id < 0x441; id++) {
        B3D_UnLink2DDrawPrim(id);
    }
}

/* from ovl/sub/work/recovered/func_006A3A08.c */
void func_006A3A08(void)
{
    WinDrawInitParam init;
    ZukanListWinWork *work;

    work = (ZukanListWinWork *)D_006C6C30->state;
    D_006C6C38.unk0 = work->camera;
    D_006C6C38.unk4 = 0x41B;
    D_006C6C38.unk8 = 8;
    D_006C6C38.unkC = 0x38;
    D_006C6C38.unk10 = 0x1F0;
    D_006C6C38.unk14 = 0x178 - (0xD - work->pad.unk0) * 0x18;
    D_006C6C38.unk1C = 0xFF;
    D_006C6C38.unk18 = 0xFF;
    D_006C6C38.unk20 = 0x94;
    D_006C6C38.unk24 = 0x27;
    D_006C6C38.unk28 = 0x142;
    D_006C6C38.unk2C = work->pad.unk0;
    D_006C6C38.unk30 = work->pad.unk2;
    D_006C6C38.unk34 = 0;
    D_006C6C38.unk38 = D_006C6760;
    D_006C6C38.unk3C = D_006C67E0;
    WIN_TitleScrollDrawInit(&D_006C6C38);
    init.unk0 = work->camera;
    init.unk4 = 0x426;
    init.unk8 = 0x1F0;
    init.unkC = 0x178;
    init.unk10 = 0x1B;
    init.unk14 = D_006AD688;
    init.unk18 = (s32)D_006AD570;
    init.unk1C = NULL;
    init.unk20 = (s32)D_006AD848;
    init.unk24 = (s32)D_006AD6A8;
    init.unk28 = 0;
    WIN_DrawInit(&init);
}

/* from ovl/sub/work/n058/func_006A3B48.c */
/* Task of the enemy list window of the encyclopedia: handles the pad, fades and draws the list of enemy names (unknown ones as a dash line), the frame and the cursor. */
void func_006A3B48(Task *task)
{
    ZukanListMarkParam mark;
    WinCursorParam cursorParam;
    WinDrawParam param;
    ZukanListWinWork *work;
    s32 result;
    s32 color;
    s32 row;
    s32 oldCamera;
    s32 i;
    s32 last;
    s32 top;
    s32 beforeTop;
    s32 column;
    s32 prim;
    s32 n;
    s32 id;
    s32 flag;

    work = (ZukanListWinWork *)task->state;
    switch (work->state) {
    case 0:
        func_006A3A08();
        work->state = 1;
        break;
    case 1:
        result = WIN_PadNyuryoku2(&work->pad);
        if (result == 1) {
            id = D_006ACD00[work->pad.unk6 + work->pad.cursor].id;
            if (id < 0x100) {
                flag = 0x67;
            } else {
                id -= 0x100;
                flag = 0x68;
            }
            if (EvtGetHairetsu(flag, id) != 0) {
                work->result = result;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        } else if (result == 2) {
            work->state = 2;
            work->result = result;
            SNDDRV_StartSound(0xFE);
        }
        break;
    case 2:
        break;
    case 5:
        for (prim = 0x41B; prim < 0x441; prim++) {
            B3D_UnLink2DDrawPrim(prim);
        }
        SYS_DelTask(D_006C6C30);
        D_006C6C30 = NULL;
        return;
    }
    if (work->unk2 == 1) {
        if (work->fade > 0) {
            work->fade--;
        }
        work->unk3 = 0x20;
    } else {
        if (work->fade < 4) {
            work->fade++;
        }
        work->unk3 = (work->unk3 + 1) % 64;
    }
    color = work->fade * 0x7F / 4 + 0x80;
    FSF_SetDispArea(8, 0x38, 0x1F0, 0x178, 0);
    FSF_SetFont(1);
    prim = 0x427;
    row = 0;
    FSF_SetCanning(-1);
    FSF_SetPriority(0x98);
    oldCamera = FSF_ChangeCamera(work->camera);
    FSF_SetFontColor(color, color, color, 0xFF);
    FSF_MoveFocus(1, 30.0f, 9.0f);
    FSF_SetFontColor(color * 0x5E / 255, color * 0xD9 / 255, color * 0x92 / 255, 0xFF);
    FSF_MoveFocus(1, 239.0f, 9.0f);
    FSF_SetFontColor(color, color, color, 0xFF);
    FSF_MoveFocus(1, 255.0f, 9.0f);
    top = work->pad.unk6;
    beforeTop = top - 1;
    last = beforeTop + work->pad.unk0 * 2;
    mark.scale = 1.0f;
    mark.alpha = 0xFF;
    mark.unk8 = 0x100;
    mark.unkC = 0xF4;
    mark.priority = 0x95;
    mark.color = color;
    for (i = top, n = 0; i <= last; i++) {
        if (D_006C6858[i] == 0) {
            mark.color = color;
        } else {
            mark.color = color / 2;
        }
        mark.unk0 = D_006AD6A8[n];
        n++;
        mark.prim = prim;
        if (D_006C6C88[i] != 0) {
            FSF_SetFontColor(mark.color, mark.color, mark.color, 0xFF);
            column = i & 1;
            FSF_MoveFocus(1, column ? 249.0f : 9.0f, row * 0x18 + 0x2A);
            FSF_Print("%s", D_006ACD00[i].name);
        } else {
            FSF_SetFontColor(mark.color / 2, mark.color / 2, mark.color / 2, 0xFF);
            column = i & 1;
            FSF_MoveFocus(1, column ? 249.0f : 9.0f, row * 0x18 + 0x2A);
            /* "―――――――――――――――" */
            FSF_Print("\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174\201\174");
        }
        row += column;
    }
    FSF_ChangeCamera(oldCamera);
    D_006C6C38.unk34 = work->pad.unk6 / 2;
    D_006C6C38.unk18 = color;
    WIN_TitleScrollDraw(&D_006C6C38);
    param.unk0 = 0x426;
    param.unk4 = 1;
    param.unk8 = 8;
    param.unkC = 0x38;
    param.unk10 = 0x1F0;
    param.unk14 = 0x178;
    param.unk18 = color;
    param.unk1C = 0xFF;
    param.unk20 = 0x94;
    param.unk24 = NULL;
    param.unk28 = (s32)D_006AD848;
    param.unk2C = 0;
    param.unk30 = 0;
    param.unk34 = 0;
    param.unk38 = D_006AD688;
    WIN_Draw(&param);
    cursorParam.prim = 0x426;
    cursorParam.x = 8;
    cursorParam.y = 0x38;
    cursorParam.w = 0x1F0;
    cursorParam.h = 0x178;
    cursorParam.alpha = color;
    cursorParam.cursor = work->pad.cursor;
    cursorParam.lineHeight = 0x18;
    cursorParam.anim = work->unk3;
    cursorParam.unk24 = D_006AD848;
    WIN_DrawCursor2(&cursorParam);
}

/* from ovl/sub/work/recovered/func_006A40F8.c */
void func_006A40F8(void)
{
    ZukanListWinWork *work = (ZukanListWinWork *)D_006C6C30->state;

    work->state = 5;
}

/* from ovl/sub/work/n058/func_006A4110.c */
/* Reports the result of the enemy list window: pad result, selected entry and its column. */
void func_006A4110(ZukanListWinResult *out)
{
    ZukanListWinWork *work = (ZukanListWinWork *)D_006C6C30->state;

    out->result = work->result;
    out->index = work->pad.unk6 + work->pad.cursor;
    out->column = (u16)work->pad.cursor & 1;
}

/* from ovl/sub/work/n059/func_006A4148.c */
/* Encyclopedia enemy model viewer: makes the sub raster and scene, sets the camera, loads the model and its motion, lets the right stick turn it; returns 1 once closed. */
s32 func_006A4148(u32 enemyNo)
{
    B3dCameraParam *camera;
    ZukanCameraData *data;
    f32 pos[3]; /* unused, but the original frame has room for both */
    f32 rot[3];

    if (enemyNo >= 0x10E) {
        PS2_SysError2("tekidata:enemyNo error [%d] (MsYomikomiSegyo)\n", enemyNo);
    }
    if (D_006C6758 != enemyNo && D_006C6C7C != 0) {
        camera = B3D_GetCamera(0x12);
        camera->flags |= 1;
        D_006C6C7C = 1;
        D_006C6758 = enemyNo;
    }
    switch (D_006C6C7C) {
    case 0:
        D_006C674C = B3D_MakeSubRaster(0, 0, 0x200, 0x1C0, win_texHTop + 0x52);
        if (D_006C674C == -1) {
            PS2_SysError2("MsYomikomiSegyo::Make subraster failed\n");
        }
        D_006C6758 = enemyNo;
        D_006C6754 = 0;
        D_006C6C84 = func_517748(1, win_texHTop + 0x52, 0.75f);
        D_006C6C7C = 1;
        break;
    case 1:
        camera = B3D_GetCamera(D_006C6C84);
        camera->texture = D_006C674C;
        camera->flags &= ~1;
        data = &D_006ACA58[D_006ACD00[enemyNo].unk6];
        B3D_QuatConvertToMatrix(camera->matrix, data->quat[0], data->quat[1], data->quat[2], data->quat[3]);
        camera->matrix->pos.x = data->pos[0];
        camera->matrix->pos.y = data->pos[1];
        camera->matrix->pos.z = data->pos[2];
        B3D_MatrixUpdate(camera->matrix);
        B3D_AngleToViewWindow(&camera->viewWindow.x, &camera->viewWindow.y, data->angle, 1.3333334f);
        camera->nearPlane = data->nearPlane;
        camera->farPlane = data->farPlane;
        D_006C6C7C = 3;
        break;
    case 3:
        D_006C6750 = func_517DA8(2, D_006ACD00[enemyNo].id + 0x2EE, D_006C6C84);
        D_006C6730[0] = 0.0f;
        D_006C6730[1] = 2.617994f;
        D_006C6740[0] = 0.0f;
        D_006C6730[2] = 0.0f;
        D_006C6740[1] = 0.0f;
        D_006C6740[2] = 0.0f;
        func_517F48(D_006C6750, D_006C6740, D_006C6730);
        D_006C6C7C = 4;
        break;
    case 4:
        if (func_517E00(D_006C6750) == 1) {
            D_006C6C7C = 2;
        }
        break;
    case 2:
        if (func_006A45F0(enemyNo) != 0) {
            D_006C6C7C = 5;
            camera = B3D_GetCamera(D_006C6C84);
            camera->flags |= 1;
        }
        break;
    case 5:
        if (sys_padTrig[0] & 0x10) {
            camera = B3D_GetCamera(0x12);
            if (camera->flags & 1) {
                camera->flags &= ~1;
                camera = B3D_GetCamera(D_006C6C84);
                camera->matrix->pos.x = 0.0f;
            } else {
                camera->flags |= 1;
                camera = B3D_GetCamera(D_006C6C84);
                data = &D_006ACA58[D_006ACD00[enemyNo].unk6];
                camera->matrix->pos.x = data->pos[0];
            }
            B3D_MatrixUpdate(camera->matrix);
        } else if (sys_padTrig[0] & 0x20) {
            D_006C6C7C = 7;
            SNDDRV_StartSound(0xFE);
        } else if (sys_padR3X[0] != 0) {
            D_006C6730[1] += (f32)sys_padR3X[0] * 0.03125f * 3.1415927f / 180.0f;
            if (D_006C6730[1] < -3.1415927f) {
                D_006C6730[1] += 6.2831855f;
            }
            if (D_006C6730[1] > 3.1415927f) {
                D_006C6730[1] -= 6.2831855f;
            }
            func_517F48(D_006C6750, D_006C6740, D_006C6730);
        }
        break;
    case 7:
        func_517EF8(D_006C6750);
        func_517AB8();
        B3D_DelTexture(win_texHTop + 0x52);
        D_006C6C7C = 0;
        return 1;
    }
    return 0;
}

/* from ovl/sub/work/n059/func_006A45F0.c */
/* Loads the idle motion that fits the enemy's weapon (or its fixed motion for a non-MS enemy) and starts it on the encyclopedia model; returns 1 when done. */
s32 func_006A45F0(s32 enemyNo)
{
    ZukanEnemyEntry *entry;
    GlbRec1BAE8 *ms;
    GlbRecBFA8 *weapon;
    ZukanModelAnim *model;
    u8 *data;
    s32 handle;
    s32 anim;
    s32 best;
    u32 kind;
    s32 i;
    if (D_006AD8C8 != enemyNo && D_006C6C80 != 0) {
        DISC_ReadCancel(D_006AD8CC);
        D_006C6C80 = 0;
    }
    if (D_006C6C80 == 0) {
        entry = &D_006ACD00[enemyNo];
        D_006AD8C8 = enemyNo;
        best = -1;
        kind = LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[entry->id].unk2);
        ms = &GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[entry->id].unk2];
        if (kind < 2) {
            D_006AD8CE = 0x43C6;
            for (i = 0; i < 6; i++) {
                if (ms->unk22[i].type != 0xFFFF) {
                    weapon = &GLB_DATA->unkBFA8[GLB_DATA->unk22FC[ms->unk22[i].part].unk20];
                    if (weapon->unkE == 1 && best < (s16)weapon->unk2) {
                        switch (weapon->unkF) {
                        case 5:
                        case 6:
                        case 7:
                        case 8:
                        case 9:
                        case 10:
                            D_006AD8CE = 0x43C7;
                            break;
                        case 11:
                        case 12:
                            D_006AD8CE = 0x43C8;
                            break;
                        case 13:
                        case 14:
                            D_006AD8CE = 0x43C9;
                            break;
                        case 15:
                        case 16:
                            D_006AD8CE = 0x43CA;
                            break;
                        default:
                            continue;
                        }
                        best = (s16)weapon->unk2;
                    }
                }
            }
        } else if (kind == 2) {
            D_006AD8CE = D_006AAEA8[D_006AAE50[ms->unk3A[0] - 0x10C]];
        }
        D_006AD8CC = _DISC_RegistReadFile(D_006AD8CE, 4, 0xFFFFFFFF);
        if (D_006AD8CC >= 0) {
            D_006C6C80 = 1;
        }
    } else if (D_006C6C80 == 1) {
        if (DISC_ReadEndChk(D_006AD8CC) == 1) {
            handle = FIFO_GetHandle(DISC_GetFifoId(D_006AD8CE));
            data = FIFO_GetAddress(handle);
            if (LDMS_CheckEnemyMS(GLB_DATA->unk12FB0[D_006ACD00[enemyNo].id].unk2) != 2) {
                anim = B3D_SetAnimation((B3dChunkHeader *)(data + data[0xC]), 0x16);
            } else {
                anim = B3D_SetAnimation((B3dChunkHeader *)data, 0x16);
            }
            FIFO_OpenMemory(handle);
            model = (ZukanModelAnim *)B3D_GetModel(3);
            model->anim = anim;
            model->nextAnim = -1;
            model->unk2C = 0;
            model->unkE |= 2;
            model->duration = B3D_GetAnimationDuration(model->anim);
            model->speed = 1.0f;
            model->unk34 = 0;
            D_006AD8CE = 0xFFFF;
            D_006AD8CC = -1;
            D_006C6C80 = 0;
            return 1;
        }
    }
    return 0;
}

/* from ovl/sub/work/n059/func_006A4950.c */
/* Insertion-sorts the ids by ascending key (both arrays in place) and copies the sorted ids to out. */
void func_006A4950(s32 *ids, s32 *keys, s32 *out, s32 count)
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

/* from ovl/sub/work/n059/func_006A4A28.c */
/* Normalizes a list of up to 3 ids (0xFFFF ends it): sets each count (5 for ids 0x3B0..0x3D6, which are remapped), merges duplicates and closes the gap. */
void func_006A4A28(u16 *ids, u16 *counts)
{
    s32 n;

    for (n = 0; n < 3 && ids[n] != 0xFFFF; n++) {
        if ((u32)(ids[n] - 0x3B0) < 0x27) {
            ids[n] -= 0x33;
            counts[n] = 5;
        } else {
            counts[n] = 1;
        }
    }
    if (n == 0) {
        return;
    }
    if (n == 2) {
        if (ids[0] == ids[1]) {
            counts[0] += counts[1];
            counts[1] = 0;
            ids[1] = 0xFFFF;
        }
    } else if (n == 3) {
        if (ids[0] == ids[1]) {
            counts[0] += counts[1];
            counts[1] = 0;
            ids[1] = 0xFFFF;
        }
        if (ids[0] == ids[2]) {
            counts[0] += counts[2];
            counts[2] = 0;
            ids[2] = 0xFFFF;
        }
        if (ids[1] == ids[2] && ids[1] != 0xFFFF) {
            counts[1] += counts[2];
            counts[2] = 0;
            ids[2] = 0xFFFF;
        }
    }
    if (ids[1] == 0xFFFF && ids[2] != 0xFFFF) {
        ids[1] = ids[2];
        counts[1] = counts[2];
        ids[2] = 0xFFFF;
        counts[2] = 0;
    }
}
