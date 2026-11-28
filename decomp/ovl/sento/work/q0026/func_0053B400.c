#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesModelEntry { s32 modelID; s32 unk4; s32 txdFile[16]; s32 modelFile[16]; s32 txdHandle[16]; s32 modelHandle[16]; u8 unk108; u8 pad109[0x1F]; } SesModelEntry;
typedef struct SesModelState { u8 active; u8 unk1; u8 partCount; } SesModelState;
extern SesModelEntry D_005DF058[11];
extern SesModelState D_005DF028[11];
extern u8 D_00593AC8[3];
extern u8 D_00593AD0[][3];
extern s32 D_003C98AC;
extern void func_0053A940(u8 slot, u8 part);
extern B3dChunkHeader *func_00553510(void *pack, s32 index);
/* code */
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
