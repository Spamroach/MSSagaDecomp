#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsSlot {
    u8 unk0;
    u8 unk1;
    u16 unk2[3][16];
    u8 unk62[16];
    s8 unk72[16];
    u16 unk82[3][16];
    u8 unkE2[16];
    s16 unkF2[16];
    s8 unk112[16];
} LdmsSlot;
typedef struct LdmsSetTaskState { u16 mode[3]; u16 modelId[3]; u8 busy[3]; u8 loadMode[3]; u8 flags[3]; } LdmsSetTaskState;
typedef struct LdmsPartFile { s16 fileId; u16 txdFileId; } LdmsPartFile;
typedef struct LdmsSubPart { u16 kind; u16 id; } LdmsSubPart;
typedef struct LdmsUnitModel {
    u8 pad0[0x22];
    LdmsSubPart sub[6];
    u8 pad3A[0x18];
    u16 parts[6];
    u16 weapons[4];
    u8 partCol[6];
    u8 weaponCol[2];
    u8 subCol[3];
    u8 pad71[0xB];
} LdmsUnitModel;
typedef struct LdmsMsModel {
    u8 pad0[0x20];
    u16 parts[6];
    u16 weapons[4];
    u8 partCol[6];
    u8 weaponCol[2];
    u8 pad3C[0xC];
} LdmsMsModel;
typedef struct LdmsEnemyModel {
    u8 pad0[0x22];
    LdmsSubPart sub[6];
    u16 parts[6];
    u16 weapons[4];
    u8 partCol[6];
    u8 weaponCol[2];
    u8 subCol[3];
    u8 pad59[0xB];
} LdmsEnemyModel;
typedef struct LdmsCharaInfo { u8 msNo; u8 pad1[0xB]; } LdmsCharaInfo;
typedef struct LdmsItemInfo { u16 infoNo; u8 pad2[0x26]; } LdmsItemInfo;
typedef struct LdmsEquipInfo { u8 pad0[2]; u16 level; u8 pad4[0xB]; u8 type; u8 pad10[0x10]; } LdmsEquipInfo;
typedef struct LdmsWeaponInfo { u8 type; u8 pad1[0x13]; } LdmsWeaponInfo;
typedef struct LdmsFixedData {
    u8 pad0[0xB89];
    u8 charaNo[7];
    LdmsCharaInfo chara[502];
    u8 pad2318[4];
    LdmsItemInfo item[1001];
    u8 padBF84[0x24];
    LdmsEquipInfo equip[440];
    LdmsWeaponInfo weapon[1];
} LdmsFixedData;
#define LDMS_FIXED ((LdmsFixedData *)0x01FDD000)
static inline LdmsFixedData *LDMS_GetFixedData(void) { return LDMS_FIXED; }
extern u8 D_004EF788[3];
extern LdmsSlot D_004EF790[3];
extern Task *D_00287BCC;
extern u8 D_002874D8[];
extern LdmsPartFile D_00286080[];
extern LdmsPartFile D_00286780[];
extern LdmsPartFile D_00286878[];
extern s32 boneModelHandle;
extern s32 B3D_CloneModel(s32 handle, s32 no);
extern s32 LDMS_RemoveModel(u8 no, u8 flags);
extern s32 DISC_GetFifoId(u16 fileId);
extern s32 FIFO_CheckID(s32 fifoId, s32 mode);
extern s32 FIFO_GetHandle(s32 fifoId);
extern void FIFO_UnLockMemory(s32 handle);
extern void FIFO_OpenMemory(s32 handle);
/* code */
/* Sets up loader slot `no` with the part, weapon and sub-part models of unit/MS/enemy `modelId` and queues the load. */
s32 LDMS_SetModel(u8 no, u16 modelId, u8 mode, u8 flags)
{
    u8 idx;
    u32 kind;
    s32 bestLevel;
    u16 noPart;
    LdmsUnitModel *unit;
    LdmsSlot *slot;
    s32 ret;
    LdmsSetTaskState *state;
    LdmsEnemyModel *enemy;
    LdmsMsModel *ms;
    LdmsEquipInfo *equip;
    u8 *cloned;
    u32 type;
    s32 i;
    s32 fifo;
    u32 col;
    s32 handle;
    u16 ofs;
    u32 cur;
    LdmsWeaponInfo *weapon;

    idx = (u8)(no - 1);
    bestLevel = -1;
    ret = 0;
    if (modelId < 6) {
        unit = (LdmsUnitModel *)0x01FDEDA8 + (&LDMS_GetFixedData()->chara[0])[LDMS_GetFixedData()->charaNo[modelId]].msNo;
    } else if (modelId < 0x1A) {
        unit = (LdmsUnitModel *)0x01FDEAC0 + modelId;
    } else if (modelId < 0x47) {
        ms = (LdmsMsModel *)0x01FDD488 + modelId;
    } else {
        enemy = (LdmsEnemyModel *)0x01FF6F2C + modelId;
        if (enemy->parts[5] != 0xFFFF && enemy->parts[4] != 0xFFFF && enemy->parts[3] != 0xFFFF) {
            kind = 0;
        } else if (D_002874D8[enemy->parts[0] - 0x10C] != 0xFF) {
            ret = 0;
            kind = 1;
        } else {
            kind = 2;
            ret = 1;
        }
    }

    slot = &D_004EF790[idx];
    state = (LdmsSetTaskState *)D_00287BCC->state;
    if (mode == 0 && state->loadMode[idx] == 1) {
        return -1;
    }

    if (mode == 1) {
        noPart = 0xFFFF;
        if (D_004EF788[idx] == mode) {
            LDMS_RemoveModel(no, 7);
        }
        for (i = 0; i < 16; i++) {
            if (slot->unk62[i] != 1 && slot->unk2[1][i] != noPart) {
                if (i < 6) {
                    fifo = DISC_GetFifoId(D_00286080[slot->unk2[1][i]].fileId);
                } else if (i < 12) {
                    fifo = DISC_GetFifoId(D_00286878[slot->unk2[1][i] - 0x19C].fileId);
                } else {
                    fifo = DISC_GetFifoId(D_00286780[slot->unk2[1][i] - 0x15F].fileId);
                }
                if (FIFO_CheckID(fifo, 0) == 1) {
                    handle = FIFO_GetHandle(fifo);
                    FIFO_UnLockMemory(handle);
                    FIFO_OpenMemory(handle);
                }
                slot->unk2[1][i] = 0xFFFF;
            }
            if (slot->unkE2[i] != 1 && slot->unk82[1][i] != 0xFFFF) {
                fifo = DISC_GetFifoId(slot->unk82[1][i]);
                if (FIFO_CheckID(fifo, 0) == 1) {
                    FIFO_UnLockMemory(FIFO_GetHandle(fifo));
                    FIFO_OpenMemory(FIFO_GetHandle(fifo));
                }
                slot->unk82[1][i] = 0xFFFF;
            }
        }
    }

    if (modelId < 0x1A) {
        if (flags & 1) {
            cloned = &D_004EF788[idx];
            if (*cloned == 0 && mode == 1) {
                B3D_CloneModel(boneModelHandle, no);
                *cloned = mode;
            }
            slot->unk2[2][0] = unit->parts[0];
            slot->unk82[2][0] = D_00286080[unit->parts[0]].txdFileId + unit->partCol[0];
            slot->unk2[2][1] = unit->parts[5];
            slot->unk82[2][1] = D_00286080[unit->parts[5]].txdFileId + unit->partCol[5];
            slot->unk2[2][2] = unit->parts[4];
            slot->unk82[2][2] = D_00286080[unit->parts[4]].txdFileId + unit->partCol[4];
            slot->unk2[2][3] = unit->parts[3];
            slot->unk82[2][3] = D_00286080[unit->parts[3]].txdFileId + unit->partCol[3];
            if (unit->parts[2] != 0xFFFF) {
                slot->unk2[2][4] = unit->parts[2];
                slot->unk82[2][4] = D_00286080[unit->parts[2]].txdFileId + unit->partCol[2];
            } else if (slot->unk2[0][4] != 0xFFFF && mode == 1) {
                slot->unk2[2][4] = 0xFFFE;
            }
            if (unit->parts[1] != 0xFFFF) {
                slot->unk2[2][5] = unit->parts[1];
                slot->unk82[2][5] = D_00286080[unit->parts[1]].txdFileId + unit->partCol[1];
            } else if (slot->unk2[0][5] != 0xFFFF && mode == 1) {
                slot->unk2[2][5] = 0xFFFE;
            }
        }
        for (i = 0; i < 4; i++) {
            if (unit->weapons[i] == 0xFFFF) {
                continue;
            }
            if (flags & 2) {
                if (D_00286780[unit->weapons[i] - 0x15F].fileId != -1) {
                    weapon = &LDMS_FIXED->weapon[(&LDMS_GetFixedData()->item[0])[unit->weapons[i]].infoNo];
                    type = weapon->type;
                    col = (type != 8 && type != 10) ? unit->weaponCol[0] : unit->weaponCol[1];
                    slot->unk2[2][12 + i] = unit->weapons[i];
                    slot->unk82[2][12 + i] = D_00286780[unit->weapons[i] - 0x15F].txdFileId + col;
                }
            } else if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                slot->unk2[2][12 + i] = 0xFFFE;
            }
        }
        if (flags & 0x20) {
            for (i = 0; i < 6; i++) {
                if (unit->sub[i].id != 0xFFFF && unit->sub[i].kind == 1) {
                    flags |= 0x10;
                    slot->unk0 &= ~2;
                    break;
                }
            }
            if (i == 6) {
                slot->unk0 |= 2;
            }
        } else {
            slot->unk0 &= ~2;
        }
        for (i = 0; i < 6; i++) {
            if (unit->sub[i].id == 0xFFFF || unit->sub[i].kind == 5) {
                continue;
            }
            if (flags & 4) {
                ofs = 0;
                col = 0;
                switch (unit->sub[i].kind) {
                case 0:
                    if (slot->unk0 & 2) {
                        s16 subFile = D_00286878[unit->sub[i].id - 0x19C].fileId;
                        if (subFile == -1 || subFile == 0x3E53) {
                            continue;
                        }
                        slot->unk1 = i;
                        break;
                    }
                    if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                        slot->unk2[2][6 + i] = 0xFFFE;
                    }
                    continue;
                case 1:
                    if (flags & 0x10) {
                        equip = &LDMS_FIXED->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo];
                        if (bestLevel < (s16)equip->level) {
                            if (slot->unk1 != 0xFF) {
                                cur = slot->unk2[0][6 + slot->unk1];
                                if (cur != 0xFFFF) {
                                    slot->unk2[2][6 + slot->unk1] = 0xFFFE;
                                } else {
                                    slot->unk2[2][6 + slot->unk1] = cur;
                                    slot->unk82[2][6 + slot->unk1] = cur;
                                }
                            }
                            bestLevel = (s16)equip->level;
                            slot->unk1 = i;
                            slot->unk0 |= 1;
                            break;
                        }
                        continue;
                    }
                    if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                        slot->unk2[2][6 + i] = 0xFFFE;
                    }
                    continue;
                case 2:
                    col = unit->subCol[0];
                    break;
                case 3:
                    if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo].type - 0x1F) < 4) {
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    }
                    col = unit->subCol[1];
                    break;
                case 4:
                    if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[unit->sub[i].id].infoNo].type - 0x1F) < 4) {
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    }
                    ofs = (unit->sub[i].id < 0x1B3) ? 0 : 0x1A1;
                    col = unit->subCol[2];
                    break;
                }
                slot->unk2[2][6 + i] = unit->sub[i].id + ofs;
                slot->unk82[2][6 + i] = D_00286878[unit->sub[i].id + ofs - 0x19C].txdFileId + col;
            } else if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                slot->unk2[2][6 + i] = 0xFFFE;
            }
        }
    } else if (modelId < 0x47) {
        if (flags & 1) {
            cloned = &D_004EF788[idx];
            if (*cloned == 0 && mode == 1) {
                B3D_CloneModel(boneModelHandle, no);
                *cloned = mode;
            }
            slot->unk2[2][0] = ms->parts[0];
            slot->unk82[2][0] = D_00286080[ms->parts[0]].txdFileId + ms->partCol[0];
            if (ms->parts[5] != 0xFFFF) {
                slot->unk2[2][1] = ms->parts[5];
                slot->unk82[2][1] = D_00286080[ms->parts[5]].txdFileId + ms->partCol[5];
            } else if (slot->unk2[0][1] != 0xFFFF && mode == 1) {
                slot->unk2[2][1] = 0xFFFE;
            }
            if (ms->parts[4] != 0xFFFF) {
                slot->unk2[2][2] = ms->parts[4];
                slot->unk82[2][2] = D_00286080[ms->parts[4]].txdFileId + ms->partCol[4];
            } else if (slot->unk2[0][2] != 0xFFFF && mode == 1) {
                slot->unk2[2][2] = 0xFFFE;
            }
            if (ms->parts[3] != 0xFFFF) {
                slot->unk2[2][3] = ms->parts[3];
                slot->unk82[2][3] = D_00286080[ms->parts[3]].txdFileId + ms->partCol[3];
            } else if (slot->unk2[0][3] != 0xFFFF && mode == 1) {
                slot->unk2[2][3] = 0xFFFE;
            }
            if (ms->parts[2] != 0xFFFF) {
                slot->unk2[2][4] = ms->parts[2];
                slot->unk82[2][4] = D_00286080[ms->parts[2]].txdFileId + ms->partCol[2];
            } else if (slot->unk2[0][4] != 0xFFFF && mode == 1) {
                slot->unk2[2][4] = 0xFFFE;
            }
            if (ms->parts[1] != 0xFFFF) {
                slot->unk2[2][5] = ms->parts[1];
                slot->unk82[2][5] = D_00286080[ms->parts[1]].txdFileId + ms->partCol[1];
            } else if (slot->unk2[0][5] != 0xFFFF && mode == 1) {
                slot->unk2[2][5] = 0xFFFE;
            }
        }
        for (i = 0; i < 4; i++) {
            if (ms->weapons[i] == 0xFFFF) {
                continue;
            }
            if (flags & 2) {
                if (D_00286780[ms->weapons[i] - 0x15F].fileId != -1) {
                    weapon = &LDMS_FIXED->weapon[(&LDMS_GetFixedData()->item[0])[ms->weapons[i]].infoNo];
                    type = weapon->type;
                    col = (type != 8 && type != 10) ? ms->weaponCol[0] : ms->weaponCol[1];
                    slot->unk2[2][12 + i] = ms->weapons[i];
                    slot->unk82[2][12 + i] = D_00286780[ms->weapons[i] - 0x15F].txdFileId + col;
                }
            } else if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                slot->unk2[2][12 + i] = 0xFFFE;
            }
        }
    } else {
        if (flags & 1) {
            cloned = &D_004EF788[idx];
            if (*cloned == 0 && mode == 1 && kind != 2) {
                B3D_CloneModel(boneModelHandle, no);
                *cloned = mode;
            }
            slot->unk2[2][0] = enemy->parts[0];
            slot->unk82[2][0] = D_00286080[enemy->parts[0]].txdFileId + enemy->partCol[0];
            if (enemy->parts[5] != 0xFFFF) {
                slot->unk2[2][1] = enemy->parts[5];
                slot->unk82[2][1] = D_00286080[enemy->parts[5]].txdFileId + enemy->partCol[5];
            } else if (slot->unk2[0][1] != 0xFFFF && mode == 1) {
                slot->unk2[2][1] = 0xFFFE;
            }
            if (enemy->parts[4] != 0xFFFF) {
                slot->unk2[2][2] = enemy->parts[4];
                slot->unk82[2][2] = D_00286080[enemy->parts[4]].txdFileId + enemy->partCol[4];
            } else if (slot->unk2[0][2] != 0xFFFF && mode == 1) {
                slot->unk2[2][2] = 0xFFFE;
            }
            if (enemy->parts[3] != 0xFFFF) {
                slot->unk2[2][3] = enemy->parts[3];
                slot->unk82[2][3] = D_00286080[enemy->parts[3]].txdFileId + enemy->partCol[3];
            } else if (slot->unk2[0][3] != 0xFFFF && mode == 1) {
                slot->unk2[2][3] = 0xFFFE;
            }
            if (enemy->parts[2] != 0xFFFF) {
                slot->unk2[2][4] = enemy->parts[2];
                slot->unk82[2][4] = D_00286080[enemy->parts[2]].txdFileId + enemy->partCol[2];
            } else if (slot->unk2[0][4] != 0xFFFF && mode == 1) {
                slot->unk2[2][4] = 0xFFFE;
            }
            if (enemy->parts[1] != 0xFFFF) {
                slot->unk2[2][5] = enemy->parts[1];
                slot->unk82[2][5] = D_00286080[enemy->parts[1]].txdFileId + enemy->partCol[1];
            } else if (slot->unk2[0][5] != 0xFFFF && mode == 1) {
                slot->unk2[2][5] = 0xFFFE;
            }
        }
        if (kind == 0) {
            for (i = 0; i < 4; i++) {
                if (enemy->weapons[i] == 0xFFFF) {
                    continue;
                }
                if (flags & 2) {
                    if (D_00286780[enemy->weapons[i] - 0x15F].fileId != -1) {
                        weapon = &LDMS_FIXED->weapon[(&LDMS_GetFixedData()->item[0])[enemy->weapons[i]].infoNo];
                        type = weapon->type;
                        col = (type != 8 && type != 10) ? enemy->weaponCol[0] : enemy->weaponCol[1];
                        slot->unk2[2][12 + i] = enemy->weapons[i];
                        slot->unk82[2][12 + i] = D_00286780[enemy->weapons[i] - 0x15F].txdFileId + col;
                    }
                } else if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][12 + i] = 0xFFFE;
                }
            }
        } else {
            for (i = 0; i < 4; i++) {
                if (slot->unk2[0][12 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][12 + i] = 0xFFFE;
                }
            }
        }
        if (kind < 2) {
            if (flags & 0x20) {
                for (i = 0; i < 6; i++) {
                    if (enemy->sub[i].id != 0xFFFF && enemy->sub[i].kind == 1) {
                        flags |= 0x10;
                        slot->unk0 &= ~2;
                        break;
                    }
                }
                if (i == 6) {
                    slot->unk0 |= 2;
                }
            } else {
                slot->unk0 &= ~2;
            }
            for (i = 0; i < 6; i++) {
                if (enemy->sub[i].id == 0xFFFF || enemy->sub[i].kind == 5) {
                    continue;
                }
                if (flags & 4) {
                    ofs = 0;
                    col = 0;
                    switch (enemy->sub[i].kind) {
                    case 0:
                        if (slot->unk0 & 2) {
                            s16 subFile = D_00286878[enemy->sub[i].id - 0x19C].fileId;
                            if (subFile == -1 || subFile == 0x3E53) {
                                continue;
                            }
                            slot->unk1 = i;
                            break;
                        }
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    case 1:
                        if (flags & 0x10) {
                            equip = &LDMS_FIXED->equip[(&LDMS_GetFixedData()->item[0])[enemy->sub[i].id].infoNo];
                            if (bestLevel < (s16)equip->level) {
                                if (slot->unk1 != 0xFF) {
                                    cur = slot->unk2[0][6 + slot->unk1];
                                    if (cur != 0xFFFF) {
                                        slot->unk2[2][6 + slot->unk1] = 0xFFFE;
                                    } else {
                                        slot->unk2[2][6 + slot->unk1] = cur;
                                        slot->unk82[2][6 + slot->unk1] = cur;
                                    }
                                }
                                bestLevel = (s16)equip->level;
                                slot->unk1 = i;
                                slot->unk0 |= 1;
                                break;
                            }
                            continue;
                        }
                        if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                            slot->unk2[2][6 + i] = 0xFFFE;
                        }
                        continue;
                    case 2:
                        if (kind == 1) {
                            continue;
                        }
                        col = enemy->subCol[0];
                        break;
                    case 3:
                        if (kind == 1) {
                            continue;
                        }
                        if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[enemy->sub[i].id].infoNo].type - 0x1F) < 4) {
                            if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                                slot->unk2[2][6 + i] = 0xFFFE;
                            }
                            continue;
                        }
                        col = enemy->subCol[1];
                        break;
                    case 4:
                        if (kind == 1) {
                            continue;
                        }
                        if ((u8)(LDMS_GetFixedData()->equip[(&LDMS_GetFixedData()->item[0])[enemy->sub[i].id].infoNo].type - 0x1F) < 4) {
                            if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                                slot->unk2[2][6 + i] = 0xFFFE;
                            }
                            continue;
                        }
                        ofs = (enemy->sub[i].id < 0x1B3) ? 0 : 0x1A1;
                        col = enemy->subCol[2];
                        break;
                    }
                    slot->unk2[2][6 + i] = enemy->sub[i].id + ofs;
                    slot->unk82[2][6 + i] = D_00286878[enemy->sub[i].id + ofs - 0x19C].txdFileId + col;
                } else if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][6 + i] = 0xFFFE;
                }
            }
        } else {
            for (i = 0; i < 6; i++) {
                if (slot->unk2[0][6 + i] != 0xFFFF && mode == 1) {
                    slot->unk2[2][6 + i] = 0xFFFE;
                }
            }
        }
        modelId |= kind << 14;
    }

    for (i = 0; i < 16; i++) {
        if (slot->unkE2[i] == 0) {
            slot->unkF2[i] = -1;
        }
    }
    state->modelId[idx] = modelId;
    state->busy[idx] = 1;
    state->loadMode[idx] = mode;
    state->flags[idx] = flags;
    state->mode[idx] = 1;
    return ret;
}
