#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GlbRec1DA8 { u8 unk0; u8 pad1[0x11]; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u8 unk20; u8 unk21; GlbPartEntry unk22[6]; GlbPartEntry unk3A[6]; u16 unk52[6]; u16 unk5E[4]; u8 unk66[11]; u8 pad71[3]; s32 unk74; s32 unk78; } GlbRec1DA8;
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x11]; s8 unk12; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[6]; u16 unk46[4]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct SesLoadWork { u8 unk0; u8 unk1; u8 fileNo; u8 unk3; u8 unk4; u8 done; u8 unk6; u8 pad7; s8 readId[2][4]; u16 animFile[2][4]; } SesLoadWork;
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
typedef struct SesModelState { u8 active; u8 unk1; u8 partCount; } SesModelState;
typedef struct SesPartFile { s16 fileId; s16 txdFileId; } SesPartFile;
typedef struct SesLoadSlot { u16 unk0; u8 unk2; u8 unk3; } SesLoadSlot;
typedef struct SesLink { u16 unk0; u16 unk2; } SesLink;
typedef struct SesAnimSlot { u8 unk0; u8 pad1; u16 fileNo; } SesAnimSlot;
extern u16 D_005DEC90[200];
extern s8 D_005DEE20[200];
extern s8 D_005DEEE8[200];
extern SesModelEntry D_005DF058[11];
extern SesModelState D_005DF028[11];
extern SesLoadSlot D_005DEFB0[2];
extern SesLink D_005E0FF8;
extern s32 D_005DEFB8[11];
extern s32 D_005DEFE8[11];
extern s32 D_005DF018[2];
extern s32 D_005DF020[2];
extern SesAnimSlot D_005E0EE0[];
extern SesPartFile D_00593548[];
extern SesPartFile D_00593C48[];
extern u8 D_00593AC8[3];
extern u8 D_00593AD0[][3];
extern u8 D_00593B48[][3];
extern u8 D_005960F0[];
extern s16 D_00596178[][4];
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern s32 func_0053D8D8(u8 id);
extern void func_0053A940(u8 unit, u8 part);
extern void func_0053B2C8(u8 unit);
extern B3dChunkHeader *func_00553510(void *pack, s32 index);
#define SES_WEAPON_INFO ((GlbRecF6A8 *)0x01FEC6A8)
/* code */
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
