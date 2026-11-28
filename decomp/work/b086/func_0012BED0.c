#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct LdmsFileEntry { u16 fileId; u16 unk2; } LdmsFileEntry;
extern s32 D_004EF780;
extern LdmsFileEntry D_00286080[];
extern LdmsFileEntry D_00286878[];
extern LdmsFileEntry D_00286780[];
extern void func_0012CE20(LdmsTaskState *state, u8 group, u8 part);
/* First index of LdmsSlot.unk2 (model files) and LdmsSlot.unk82 (texture files). */
#define LDMS_CUR 0      /* file in use */
#define LDMS_LOADING 1  /* file being read / read */
#define LDMS_REQ 2      /* requested file */
/* Each part range has its own file table; one call per range. */
#define LDMS_PART_REGIST(slot, part) \
    if ((part) < 6) { \
        (slot)->unk72[part] = _DISC_RegistReadFile(D_00286080[(slot)->unk2[LDMS_REQ][part]].fileId, 4, 0xFFFFFFFF); \
    } else if ((part) < 12) { \
        (slot)->unk72[part] = _DISC_RegistReadFile(D_00286878[(slot)->unk2[LDMS_REQ][part] - 0x19C].fileId, 4, 0xFFFFFFFF); \
    } else { \
        (slot)->unk72[part] = _DISC_RegistReadFile(D_00286780[(slot)->unk2[LDMS_REQ][part] - 0x15F].fileId, 4, 0xFFFFFFFF); \
    }
#define LDMS_PART_HANDLE(handle, part, id) \
    if ((part) < 6) { \
        handle = FIFO_GetHandle(DISC_GetFifoId(D_00286080[id].fileId)); \
    } else if ((part) < 12) { \
        handle = FIFO_GetHandle(DISC_GetFifoId(D_00286878[(id) - 0x19C].fileId)); \
    } else { \
        handle = FIFO_GetHandle(DISC_GetFifoId(D_00286780[(id) - 0x15F].fileId)); \
    }
/* code */
/* LDMS loader task: steps the per-part model/texture read state machines of each of the 3 groups. */
void func_0012BED0(Task *task)
{
    LdmsTaskState *work;
    s32 i;
    s32 j;
    s32 k;
    s32 loaded;
    s32 busy;
    s32 ready;
    s32 handle;
    u16 req;
    u16 req2;
    u8 state;
    u8 state2;
    LdmsSlot *slot; /* declared last: needed for the original spill-slot layout */

    work = (LdmsTaskState *)task->state;
    for (i = 0; i < 3; i++) {
        slot = &D_004EF790[i];
        if ((u16)work->mode[i] == 1) {
            loaded = 0;
            for (j = 0; j < 16; j++) {
                switch (slot->unk62[j]) {
                case 0:
                case 3:
                    if (slot->unk2[LDMS_REQ][j] == 0xFFFE) {
                        func_0012DD58((UnitEquipInfo *)work, i, j);
                        slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        slot->unk2[LDMS_CUR][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                    } else if (slot->unk2[LDMS_REQ][j] == 0xFFFD) {
                        slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                    } else if (slot->unk2[LDMS_REQ][j] != 0xFFFF) {
                        if (slot->unk2[LDMS_CUR][j] != slot->unk2[LDMS_REQ][j] && slot->unk2[LDMS_LOADING][j] != slot->unk2[LDMS_REQ][j]) {
                            LDMS_PART_REGIST(slot, j)
                            if (slot->unk72[j] >= 0) {
                                slot->unk62[j] = 1;
                                slot->unk2[LDMS_LOADING][j] = slot->unk2[LDMS_REQ][j];
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            } else {
                                slot->unk62[j] = 3;
                            }
                        } else {
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        }
                    }
                    break;
                case 1:
                    if (DISC_ReadEndChk(slot->unk72[j]) == 1) {
                        slot->unk62[j] = 4;
                        if (slot->unk2[LDMS_LOADING][j] == slot->unk2[LDMS_REQ][j]) {
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                        }
                    }
                    /* fallthrough */
                case 4:
                    req = slot->unk2[LDMS_REQ][j];
                    if (req != 0xFFFF && slot->unk2[LDMS_CUR][j] != req) {
                        state = slot->unk62[j];
                        if (state == 4) {
                            LDMS_PART_HANDLE(handle, j, slot->unk2[LDMS_LOADING][j])
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                            if (slot->unk2[LDMS_REQ][j] == 0xFFFE) {
                                func_0012DD58((UnitEquipInfo *)work, i, j);
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                slot->unk2[LDMS_CUR][j] = 0xFFFF;
                                slot->unk62[j] = 0;
                            } else if (slot->unk2[LDMS_REQ][j] == 0xFFFD) {
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                slot->unk62[j] = 0;
                            } else {
                                LDMS_PART_REGIST(slot, j)
                                if (slot->unk72[j] >= 0) {
                                    slot->unk2[LDMS_LOADING][j] = slot->unk2[LDMS_REQ][j];
                                    slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                    slot->unk62[j] = 1;
                                } else {
                                    slot->unk62[j] = 3;
                                }
                            }
                        } else if (state == 1) {
                            if (slot->unk2[LDMS_LOADING][j] != req) {
                                if (DISC_ReadCancel(slot->unk72[j]) == 1) {
                                    slot->unk62[j] = 2;
                                }
                            } else {
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            }
                        }
                        break;
                    }
                    ready = 0;
                    if (slot->unk62[j] == 4) {
                        ready = slot->unkE2[j] == 4;
                    }
                    if (ready == 1 && work->unkF[i] == 1) {
                        if (slot->unk2[LDMS_LOADING][j] != slot->unk2[LDMS_CUR][j]) {
                            func_0012CE20((void *)work, i, j);
                            slot->unk2[LDMS_CUR][j] = slot->unk2[LDMS_LOADING][j];
                            slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                            slot->unk82[LDMS_CUR][j] = slot->unk82[LDMS_LOADING][j];
                            slot->unk82[LDMS_LOADING][j] = 0xFFFF;
                        } else {
                            LDMS_PART_HANDLE(handle, j, slot->unk2[LDMS_LOADING][j])
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unkF2[j])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unkF2[j])));
                        }
                        slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                        slot->unk82[LDMS_LOADING][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                        slot->unkE2[j] = 0;
                        loaded = 1;
                    } else if (slot->unk62[j] == 4 && work->unkF[i] == 0) {
                        LDMS_PART_HANDLE(handle, j, slot->unk2[LDMS_LOADING][j])
                        FIFO_UnLockMemory(handle);
                        FIFO_OpenMemory(handle);
                        slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                        slot->unk62[j] = 0;
                    }
                    slot->unk2[LDMS_REQ][j] = 0xFFFF;
                    break;
                case 2:
                    if (DISC_CancelChk(slot->unk72[j]) == 1) {
                        slot->unk62[j] = 0;
                        slot->unk2[LDMS_LOADING][j] = 0xFFFF;
                        if (slot->unk2[LDMS_REQ][j] == 0xFFFE) {
                            func_0012DD58((UnitEquipInfo *)work, i, j);
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            slot->unk2[LDMS_CUR][j] = 0xFFFF;
                        } else if (slot->unk2[LDMS_REQ][j] == 0xFFFD) {
                            slot->unk2[LDMS_REQ][j] = 0xFFFF;
                            slot->unk62[j] = 0;
                        } else if (slot->unk2[LDMS_REQ][j] != 0xFFFF) {
                            LDMS_PART_REGIST(slot, j)
                            if (slot->unk72[j] >= 0) {
                                slot->unk2[LDMS_LOADING][j] = slot->unk2[LDMS_REQ][j];
                                slot->unk2[LDMS_REQ][j] = 0xFFFF;
                                slot->unk62[j] = 1;
                            } else {
                                slot->unk62[j] = 3;
                            }
                        }
                    }
                    break;
                }
            }

            for (k = 0; k < 16; k++) {
                switch (slot->unkE2[k]) {
                case 0:
                case 3:
                    if (slot->unk82[LDMS_REQ][k] == 0xFFFD) {
                        if (slot->unk82[LDMS_LOADING][k] != 0xFFFF) {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        }
                        slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        slot->unkE2[k] = 0;
                    } else if (slot->unk82[LDMS_REQ][k] != 0xFFFF) {
                        if (slot->unk82[LDMS_LOADING][k] != 0xFFFF && slot->unk112[k] >= 0) {
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        } else if ((slot->unk112[k] = _DISC_RegistReadFile(slot->unk82[LDMS_REQ][k], 4, 0xFFFFFFFF)) >= 0) {
                            slot->unkE2[k] = 1;
                            slot->unk82[LDMS_LOADING][k] = slot->unk82[LDMS_REQ][k];
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        } else {
                            slot->unkE2[k] = 3;
                        }
                    }
                    break;
                case 1:
                    if (DISC_ReadEndChk(slot->unk112[k]) == 1) {
                        slot->unkE2[k] = 4;
                        if (slot->unk62[k] != 2 && slot->unk82[LDMS_LOADING][k] == slot->unk82[LDMS_REQ][k]) {
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        }
                    }
                    /* fallthrough */
                case 4:
                    req2 = slot->unk82[LDMS_REQ][k];
                    if (req2 != 0xFFFF) {
                        state2 = slot->unkE2[k];
                        if (state2 == 4) {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                            if (slot->unk82[LDMS_REQ][k] == 0xFFFD) {
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                                slot->unkE2[k] = 0;
                            } else if ((slot->unk112[k] = _DISC_RegistReadFile(slot->unk82[LDMS_REQ][k], 4, 0xFFFFFFFF)) >= 0) {
                                slot->unk82[LDMS_LOADING][k] = slot->unk82[LDMS_REQ][k];
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                                slot->unkE2[k] = 1;
                            } else {
                                slot->unkE2[k] = 3;
                            }
                        } else if (state2 == 1) {
                            if (slot->unk62[k] == 2) {
                                if (DISC_ReadCancel(slot->unk112[k]) == 1) {
                                    slot->unkE2[k] = 2;
                                }
                            } else if (slot->unk82[LDMS_LOADING][k] == req2) {
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                            }
                        }
                        break;
                    }
                    if (slot->unk62[k] == 4 && slot->unkE2[k] == 4) {
                        if (work->unkF[i] == 1) {
                            loaded = 1;
                            func_0012CE20((void *)work, i, k);
                            slot->unk2[LDMS_CUR][k] = slot->unk2[LDMS_LOADING][k];
                            slot->unk82[LDMS_CUR][k] = slot->unk82[LDMS_LOADING][k];
                            slot->unkF2[k] = -1;
                        } else {
                            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                            slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                            slot->unk112[k] = -1;
                        }
                        slot->unk2[LDMS_LOADING][k] = 0xFFFF;
                        slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        slot->unk62[k] = 0;
                        slot->unkE2[k] = 0;
                    } else if (slot->unkE2[k] == 4 && work->unkF[i] == 0) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(slot->unk82[LDMS_LOADING][k])));
                        slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        slot->unkE2[k] = 0;
                    }
                    slot->unk82[LDMS_REQ][k] = 0xFFFF;
                    break;
                case 2:
                    if (DISC_CancelChk(slot->unk112[k]) == 1) {
                        slot->unkE2[k] = 0;
                        slot->unk82[LDMS_LOADING][k] = 0xFFFF;
                        if (slot->unk82[LDMS_REQ][k] == 0xFFFD) {
                            slot->unk82[LDMS_REQ][k] = 0xFFFF;
                        } else if (slot->unk82[LDMS_REQ][k] != 0xFFFF) {
                            if ((slot->unk112[k] = _DISC_RegistReadFile(slot->unk82[LDMS_REQ][k], 4, 0xFFFFFFFF)) >= 0) {
                                slot->unk82[LDMS_LOADING][k] = slot->unk82[LDMS_REQ][k];
                                slot->unk82[LDMS_REQ][k] = 0xFFFF;
                                slot->unkE2[k] = 1;
                            } else {
                                slot->unkE2[k] = 3;
                            }
                        }
                    }
                    break;
                }
            }

            busy = 0;
            for (j = 0; j < 16; j++) {
                if (slot->unk62[j] != 0 || slot->unk2[LDMS_REQ][j] != 0xFFFF) {
                    busy = 1;
                    break;
                }
            }
            if (busy == 0) {
                for (k = 0; k < 16; k++) {
                    if (slot->unkE2[k] != 0 || slot->unk82[LDMS_REQ][k] != 0xFFFF) {
                        busy = 1;
                        break;
                    }
                }
            }
            if (busy == 0) {
                if (work->unkF[i] == 1 && loaded == 1) {
                    work->unkC[i] = 3;
                } else if (work->unkF[i] == 0) {
                    work->unkC[i] = 2;
                }
                D_004EF780 = 1;
                work->mode[i] = 0;
            } else {
                D_004EF780 = 2;
            }
        } else if ((u16)work->mode[i] == 2) {
            SYS_DelTask(D_00287BCC);
            D_004EF780 = 0;
            return;
        }
    }
}
