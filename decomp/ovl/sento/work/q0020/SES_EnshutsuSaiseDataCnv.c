#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesEnshutsuEntry { u8 unk0; u8 unit; u8 target; u8 unk3; u16 kind; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s16 unk10; u8 unk12; u8 pad13; s32 unk14; s16 unk18; u8 charge; u8 pad1B; s32 unk1C; s32 unk20; u32 unk24; } SesEnshutsuEntry;
extern u16 D_005DFD10[];
extern SesEnshutsuEntry D_005DFD28[];
typedef struct SentoActHit { u8 result; u8 pad1[0xB]; } SentoActHit;
typedef struct SentoActResult { u8 chara[0xD]; u8 kind; u16 waza; u8 pad10[0x59]; SentoActHit hit[11]; u8 padED[0xB5B]; } SentoActResult;
extern SentoActResult actionResult[];
typedef struct SesActResult { u8 unit; u8 target[0xC]; u8 kind; u16 waza; u16 unk10; u8 hitNum[0xB]; u8 counter[0xB]; u8 unk28; u8 pad29[3]; s32 unk2C; u16 unk30; u8 unk32; u8 pad33; s32 unk34; u16 unk38; u8 pad3A[2]; s32 unk3C[11]; u8 unk68; u8 result[11][12]; u8 unkED[11][12]; u8 pad171[3]; s32 unk174[11][12]; u16 unk384[11][12]; u8 unk48C[11][12]; s32 unk510[11][12]; u16 unk720[11][12]; s32 unk828[11][12]; s32 unkA38[11][12]; } SesActResult;
extern SesActResult counterResult[8][8];
extern u8 counterUser[8];
extern u16 skCounterShotWeapon[];
extern u8 D_005E0CD0[];
extern u8 D_00595DC0[];
typedef struct SesSkillAnim { u16 kind; u16 slot; } SesSkillAnim;
extern u8 D_0059AFA0[];
extern SesSkillAnim D_0059AFA8[];
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
extern SesAnimSlot D_005E1084[];
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern s32 SK_ChargeTypeCheck(u16 skill, u16 weapon, u8 kind);
extern void SK_WeaponTypeSet(u8 unit, u16 *weapons);
extern s32 func_00553460(u8 unit, u8 kind);
/* code */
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
