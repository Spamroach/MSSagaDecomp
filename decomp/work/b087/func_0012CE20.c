#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsModelFile {
    u16 fileId;
    u16 unk2;
} LdmsModelFile;
/* 12-byte rows of the work area at 0x1FDD000; the unit table is read through a row pointer with a
   constant column (byte 0xB90 of the area for row 0), which keeps 0xB90 as the load displacement. */
typedef struct LdmsWorkRow {
    u8 data[12];
} LdmsWorkRow;
typedef struct LdmsPartParam {
    u16 unk0;
    u16 unk2;
} LdmsPartParam;
typedef struct LdmsPartTableA {
    LdmsPartParam part[31];
} LdmsPartTableA;
typedef struct LdmsPartTableB {
    LdmsPartParam part[25];
} LdmsPartTableB;
typedef struct LdmsGameWork {
    u8 pad0[0xB89];
    u8 unitIndex[6];
    u8 padB8F[0x123B];
    LdmsPartTableA tblA[1];
    u8 pad1E46[0x19CC4];
    LdmsPartTableB tblB[1];
} LdmsGameWork;
#define LDMS_WORK ((LdmsGameWork *)0x1FDD000)
extern LdmsModelFile D_00286080[];
extern LdmsModelFile D_00286780[];
extern LdmsModelFile D_00286878[];
extern void func_0012D4D0(UnitEquipInfo *info, u8 unit, u8 slot);
extern void func_0012DC68(u8 slot, u8 part);
/* code */
/* ldms_PartsRegist: registers the texture dictionary and model(s) of one mobile-suit part (plus its light models for part 0) from its loaded files. */
void func_0012CE20(UnitEquipInfo *info, u8 slot, u8 part)
{
    s32 alt;
    s32 txdHandle;
    LdmsSlot *ent;
    LdmsSlotFlags *cnt;
    s32 modelId;
    s32 modelHandle;
    B3dChunkHeader *txd;
    B3dChunkHeader *model;
    s32 texDict;
    u32 type;
    u32 lightType;
    u32 darkType;
    u16 flags;
    u16 kind;
    u16 id;
    u32 idx;
    u16 val;
    s32 i;
    u8 sub0;
    s32 modelNo;

    ent = &D_004EF790[slot];
    cnt = &D_004EFB00[slot];
    modelId = ent->unk2[1][part];
    if (ent->unk2[0][part] == 0xFFFF) {
        if (part < 6) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286080[modelId].fileId));
        } else if (part < 12) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286878[modelId - 0x19C].fileId));
        } else {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286780[modelId - 0x15F].fileId));
        }
    } else {
        func_0012DD58(info, slot, part);
        if (part < 6) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286080[modelId].fileId));
        } else if (part < 12) {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286878[modelId - 0x19C].fileId));
        } else {
            modelHandle = FIFO_GetHandle(DISC_GetFifoId(D_00286780[modelId - 0x15F].fileId));
        }
    }
    txdHandle = FIFO_GetHandle(DISC_GetFifoId(ent->unk82[1][part]));
    txd = FIFO_GetAddress(txdHandle);
    if (B3D_StreamGetType((B3dStreamData *)txd, &type) == 1) {
        if (type != 0x16) {
            PS2_SysError2("ldms_PartsRegist: Not Txd Data ( %d, %d )\n", modelId, ent->unk82[1][part]);
        }
    } else {
        PS2_SysError2("ldms_PartsRegist: B3D_StreamGetType error\n");
    }
    if (part == 0) {
        model = func_0012E288(FIFO_GetAddress(modelHandle), 0);
    } else {
        model = FIFO_GetAddress(modelHandle);
    }
    texDict = slot * 22 + part;
    B3D_SetTextureDictionary(txd, texDict);
    flags = info->unk6[slot];
    kind = flags >> 14;
    if (kind != 2) {
        alt = 0;
        if ((u8)(part - 6) < 6) {
            id = flags & 0x3FFF;
            if (id < 0x1A) {
                if (id < 6) {
                    idx = ((LdmsWorkRow *)LDMS_WORK)[LDMS_WORK->unitIndex[id]].data[0xB90];
                } else {
                    idx = (u8)(id - 6);
                }
                val = LDMS_WORK->tblA[idx].part[part - 6].unk0;
            } else if (id >= 0x47 && kind == 0) {
                val = LDMS_WORK->tblB[id - 0x47].part[part - 6].unk0;
            } else if (id >= 0x47 && kind == 1) {
                val = LDMS_WORK->tblB[id - 0x47].part[part - 6].unk0;
                if (val < 2) {
                    alt = 1;
                } else {
                    val = 5;
                }
            } else {
                val = 5;
            }
            if (val < 2) {
                B3D_SetModel(model, texDict, slot + 0x16);
            } else {
                B3D_SetModel(model, texDict, 0x19);
            }
        } else {
            B3D_SetModel(model, texDict, 0x19);
        }
        if ((info->unk6[slot] >> 14) != 1) {
            func_0012D4D0(info, slot, part);
        } else if (alt == 1) {
            func_0012D4D0(info, slot, part);
        } else {
            func_0012DC68(slot, part);
        }
    } else {
        B3D_SetModel(model, texDict, slot + 1);
    }
    if (part == 0) {
        cnt->unk1 = 0;
        texDict = slot * 22 + 16;
        modelNo = slot * 6 + 4;
        for (i = 0; i < 3; i++) {
            if (modelId < 0x10C) {
                sub0 = D_00286608[modelId][i];
            } else {
                sub0 = D_00286680[modelId - 0x10C][i];
            }
            if (sub0 != 0) {
                cnt->unk1++;
            }
        }
        for (i = 0; i < 3; i++) {
            if (modelId < 0x10C) {
                sub0 = D_00286608[modelId][i];
            } else {
                sub0 = D_00286680[modelId - 0x10C][i];
            }
            if (sub0 != 0) {
                model = func_0012E288(FIFO_GetAddress(modelHandle), sub0);
                txd = func_0012E288(FIFO_GetAddress(modelHandle), sub0 + 1);
                if (B3D_StreamGetType((B3dStreamData *)txd, &lightType) == 1) {
                    if (lightType != 0x16) {
                        PS2_SysError2("ldms_PartsRegist: Not Txd Data [light(L)] ( %d, %d )\n", modelId, ent->unkF2[part]);
                    }
                } else {
                    PS2_SysError2("ldms_PartsRegist: B3D_StreamGetType error\n");
                }
                B3D_SetTextureDictionary(txd, texDict);
                B3D_SetModel(model, texDict, modelNo);
                if (modelId < 0x10C) {
                    model = func_0012E288(FIFO_GetAddress(modelHandle), sub0 + cnt->unk1 * 2);
                    txd = func_0012E288(FIFO_GetAddress(modelHandle), sub0 + cnt->unk1 * 2 + 1);
                    if (B3D_StreamGetType((B3dStreamData *)txd, &darkType) == 1) {
                        if (darkType != 0x16) {
                            PS2_SysError2("ldms_PartsRegist: Not Txd Data [light(D)] ( %d, %d )\n", modelId, ent->unkF2[part]);
                        }
                    } else {
                        PS2_SysError2("ldms_PartsRegist: B3D_StreamGetType error\n");
                    }
                    B3D_SetTextureDictionary(txd, texDict + cnt->unk1);
                    B3D_SetModel(model, texDict + cnt->unk1, modelNo + cnt->unk1);
                }
                texDict++;
                modelNo++;
            }
        }
    }
    FIFO_UnLockMemory(txdHandle);
    FIFO_OpenMemory(txdHandle);
    ent->unk112[part] = -1;
    FIFO_UnLockMemory(modelHandle);
    FIFO_OpenMemory(modelHandle);
}
