#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesLoadWork { u8 unk0; u8 unk1; u8 fileNo; u8 unk3; u8 unk4; u8 done; u8 unk6; } SesLoadWork;
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
typedef struct SesModelState { u8 active; u8 unk1; u8 partCount; } SesModelState;
typedef struct SesPartFile { s16 fileId; s16 txdFileId; } SesPartFile;
extern u16 D_005DEC90[200];
extern s8 D_005DEE20[200];
extern s8 D_005DEEE8[200];
extern SesModelEntry D_005DF058[11];
extern SesModelState D_005DF028[11];
extern s32 D_005DF050;
extern u8 D_005E0CC8;
extern u8 D_005E0CC9;
extern SesPartFile D_00593548[];
extern SesPartFile D_00593C48[];
typedef struct SesSeFile { u16 unk0; u16 unk2; } SesSeFile;
extern SesSeFile D_00593D40[];
extern u8 D_00593AC8[3];
extern u8 D_00593AD0[][3];
#define GLB_WEAPON ((GlbRecF6A8 *)0x01FEC6A8)
extern s32 SES_KakutoFileLoadCheck(u16 itemNo);
extern B3dChunkHeader *func_00553510(void *pack, s32 index);
/* code */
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
