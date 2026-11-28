#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; s8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
extern s32 D_00657394;
extern s32 D_00657398;
extern LdmsPartFile D_00599050[];
extern LdmsPartFile D_00599750[];
extern LdmsPartFile D_00599848[];
extern u8 D_005995D8[][3];
extern void func_00571FC8(MakeMsWork *work, u8 part);
extern void func_00572748(MakeMsWork *work, u8 part);
#define MKMS_PART_HANDLE(handle, part, id) if ((part) < 6) { handle = FIFO_GetHandle(DISC_GetFifoId(D_00599050[id].fileId)); } else if ((part) < 12) { handle = FIFO_GetHandle(DISC_GetFifoId(D_00599848[(id) - 0x19C].fileId)); } else { handle = FIFO_GetHandle(DISC_GetFifoId(D_00599750[(id) - 0x15F].fileId)); }
#define MKMS_PART_REGIST(work, part) if ((part) < 6) { (work)->unk78[part] = _DISC_RegistReadFile(D_00599050[(work)->unk8[2][part]].fileId, 4, 0xFFFFFFFF); } else if ((part) < 12) { (work)->unk78[part] = _DISC_RegistReadFile(D_00599848[(work)->unk8[2][part] - 0x19C].fileId, 4, 0xFFFFFFFF); } else { (work)->unk78[part] = _DISC_RegistReadFile(D_00599750[(work)->unk8[2][part] - 0x15F].fileId, 4, 0xFFFFFFFF); }
/* code */
/* MakeMS loader task: loads the build animation and steps the per-part model/texture read state machines; mode 2 cancels the reads and frees the build model. */
void func_00571090(Task *task)
{
    MakeMsWork *work;
    B3dModelParam *model;
    s32 i;
    s32 j;
    s32 k;
    s32 busy;
    s32 ready;
    s32 handle;
    s32 result;
    s32 modelId;
    s32 txdId;
    u8 state;
    u16 req2;
    u8 state2;

    work = (MakeMsWork *)task->state;
    if (work->readId != -0x80 && work->readId != -0x7F) {
        if (work->readId < 0) {
            work->readId = _DISC_RegistReadFile(0x3E58, 4, 0xFFFFFFFF);
        } else if (DISC_ReadEndChk(work->readId) == 1) {
            B3D_SetAnimation(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(0x3E58))), 0x16);
            FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E58)));
            FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(0x3E58)));
            work->readId = -0x80;
        }
    }
    if (work->readId == -0x80) {
        model = (B3dModelParam *)B3D_GetModel(3);
        model->animParam[0] = 0;
        model->animHn[0] = 0x16;
        model->animParam[1] = B3D_GetAnimationDuration(0x16);
        model->animParam[3] = 1.0f;
        model->animParam[2] = 0;
        model->world = D_00657394;
        work->readId = -0x7F;
    }

    if (work->stat == 1) {
        for (j = 0; j < 16; j++) {
            switch (work->unk68[j]) {
            case 0:
            case 3:
                if (work->unk8[2][j] == 0xFFFE) {
                    func_00572748(work, j);
                    work->unk8[2][j] = 0xFFFF;
                    work->unk8[0][j] = 0xFFFF;
                    work->unk68[j] = 0;
                } else if (work->unk8[2][j] != 0xFFFF) {
                    if (work->unk8[0][j] != work->unk8[2][j] || work->unk88[0][j] != work->unk88[2][j]) {
                        MKMS_PART_REGIST(work, j)
                        if (work->unk78[j] >= 0) {
                            work->unk68[j] = 1;
                            work->unk8[1][j] = work->unk8[2][j];
                            work->unk8[2][j] = 0xFFFF;
                        } else {
                            work->unk68[j] = 3;
                        }
                    } else {
                        work->unk8[2][j] = 0xFFFF;
                        work->unk68[j] = 0;
                    }
                }
                break;
            case 1:
                if (DISC_ReadEndChk(work->unk78[j]) == 1) {
                    work->unk68[j] = 4;
                    if (work->unk8[1][j] == work->unk8[2][j]) {
                        work->unk8[2][j] = 0xFFFF;
                    }
                }
                /* fallthrough */
            case 4:
                if (work->unk8[2][j] != 0xFFFF) {
                    if (work->unk8[0][j] != work->unk8[2][j]) {
                        state = work->unk68[j];
                        if (state == 4) {
                            MKMS_PART_HANDLE(handle, j, work->unk8[1][j])
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            work->unk8[1][j] = 0xFFFF;
                            if (work->unk8[2][j] == 0xFFFE) {
                                func_00572748(work, j);
                                work->unk8[2][j] = 0xFFFF;
                                work->unk8[0][j] = 0xFFFF;
                                work->unk68[j] = 0;
                            } else {
                                MKMS_PART_REGIST(work, j)
                                if (work->unk78[j] >= 0) {
                                    work->unk8[1][j] = work->unk8[2][j];
                                    work->unk8[2][j] = 0xFFFF;
                                    work->unk68[j] = 1;
                                } else {
                                    work->unk68[j] = 3;
                                }
                            }
                        } else if (state == 1) {
                            if (work->unk8[1][j] != work->unk8[2][j]) {
                                if (DISC_ReadCancel(work->unk78[j]) == state) {
                                    work->unk68[j] = 2;
                                }
                            } else {
                                work->unk8[2][j] = 0xFFFF;
                            }
                        }
                        break;
                    }
                    if (work->unk8[0][j] != 0xFFFF && work->unk8[1][j] != work->unk8[0][j]) {
                        state = work->unk68[j];
                        if (state == 1) {
                            if (DISC_ReadCancel(work->unk78[j]) == state) {
                                work->unk68[j] = 2;
                            }
                        } else {
                            /* the original reads the requested (not the loading) id for the 6..11 parts here */
                            if (j < 6) {
                                handle = FIFO_GetHandle(DISC_GetFifoId(D_00599050[work->unk8[1][j]].fileId));
                            } else if (j < 12) {
                                handle = FIFO_GetHandle(DISC_GetFifoId(D_00599848[work->unk8[2][j] - 0x19C].fileId));
                            } else {
                                handle = FIFO_GetHandle(DISC_GetFifoId(D_00599750[work->unk8[1][j] - 0x15F].fileId));
                            }
                            FIFO_UnLockMemory(handle);
                            FIFO_OpenMemory(handle);
                            work->unk8[1][j] = 0xFFFF;
                            work->unk68[j] = 0;
                        }
                        break;
                    }
                }
                ready = 0;
                if (work->unk68[j] == 4) {
                    ready = work->unkE8[j] == 4;
                }
                if (ready == 1) {
                    func_00571FC8(work, j);
                    work->unk8[0][j] = work->unk8[1][j];
                    work->unk8[1][j] = 0xFFFF;
                    work->unk88[0][j] = work->unk88[1][j];
                    work->unk88[1][j] = 0xFFFF;
                    work->unk68[j] = 0;
                    work->unkE8[j] = 0;
                    D_00657398 = ready;
                }
                work->unk8[2][j] = 0xFFFF;
                break;
            case 2:
                if (DISC_CancelChk(work->unk78[j]) == 1) {
                    work->unk68[j] = 0;
                    work->unk8[1][j] = 0xFFFF;
                    if (work->unk8[2][j] == 0xFFFE) {
                        func_00572748(work, j);
                        work->unk8[2][j] = 0xFFFF;
                        work->unk8[0][j] = 0xFFFF;
                    } else if (work->unk8[2][j] != 0xFFFF) {
                        MKMS_PART_REGIST(work, j)
                        if (work->unk78[j] >= 0) {
                            work->unk8[1][j] = work->unk8[2][j];
                            work->unk8[2][j] = 0xFFFF;
                            work->unk68[j] = 1;
                        } else {
                            work->unk68[j] = 3;
                        }
                    }
                }
                break;
            }
        }

        for (k = 0; k < 16; k++) {
            switch (work->unkE8[k]) {
            case 0:
            case 3:
                if (work->unk88[2][k] != 0xFFFF) {
                    if (work->unk88[2][k] == 0xFFFE) {
                        work->unk88[2][k] = 0xFFFF;
                        work->unkE8[k] = 0;
                    } else if ((work->unk118[k] = _DISC_RegistReadFile(work->unk88[2][k], 4, 0xFFFFFFFF)) >= 0) {
                        work->unkE8[k] = 1;
                        work->unk88[1][k] = work->unk88[2][k];
                        work->unk88[2][k] = 0xFFFF;
                    } else {
                        work->unkE8[k] = 3;
                    }
                }
                break;
            case 1:
                if (DISC_ReadEndChk(work->unk118[k]) == 1) {
                    work->unkE8[k] = 4;
                }
                /* fallthrough */
            case 4:
                req2 = work->unk88[2][k];
                if (req2 != 0xFFFF) {
                    state2 = work->unkE8[k];
                    if (state2 == 4) {
                        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                        work->unk88[1][k] = 0xFFFF;
                        if (work->unk88[2][k] == 0xFFFE) {
                            work->unk88[2][k] = 0xFFFF;
                            work->unkE8[k] = 0;
                        } else if ((work->unk118[k] = _DISC_RegistReadFile(work->unk88[2][k], 4, 0xFFFFFFFF)) >= 0) {
                            work->unk88[1][k] = work->unk88[2][k];
                            work->unk88[2][k] = 0xFFFF;
                            work->unkE8[k] = 1;
                        } else {
                            work->unkE8[k] = 3;
                        }
                    } else if (state2 == 1) {
                        if (work->unk68[k] == 2 || req2 == 0xFFFE) {
                            if (DISC_ReadCancel(work->unk118[k]) == state2) {
                                work->unkE8[k] = 2;
                            }
                        } else if (work->unk88[1][k] != req2) {
                            if (DISC_ReadCancel(work->unk118[k]) == state2) {
                                work->unkE8[k] = 2;
                            }
                        } else {
                            work->unk88[2][k] = 0xFFFF;
                        }
                    }
                    break;
                }
                if (work->unk68[k] == 4 && work->unkE8[k] == 4) {
                    func_00571FC8(work, k);
                    work->unk8[0][k] = work->unk8[1][k];
                    work->unk88[0][k] = work->unk88[1][k];
                    work->unk8[1][k] = 0xFFFF;
                    work->unk88[1][k] = 0xFFFF;
                    work->unkF8[k] = -1;
                    work->unk68[k] = 0;
                    work->unkE8[k] = 0;
                    D_00657398 = 1;
                }
                work->unk88[2][k] = 0xFFFF;
                break;
            case 2:
                result = DISC_CancelChk(work->unk118[k]);
                if (result == 1) {
                    work->unkE8[k] = 0;
                    work->unk88[1][k] = 0xFFFF;
                    if (work->unk88[2][k] != 0xFFFF) {
                        if (work->unk88[2][k] == 0xFFFE) {
                            work->unk88[2][k] = 0xFFFF;
                        } else if ((work->unk118[k] = _DISC_RegistReadFile(work->unk88[2][k], 4, 0xFFFFFFFF)) >= 0) {
                            work->unk88[1][k] = work->unk88[2][k];
                            work->unk88[2][k] = 0xFFFF;
                            work->unkE8[k] = result;
                        } else {
                            work->unkE8[k] = 3;
                        }
                    }
                }
                break;
            }
        }

        busy = 0;
        for (j = 0; j < 16; j++) {
            if (work->unk68[j] != 0) {
                busy = 1;
                break;
            }
        }
        if (busy == 0) {
            for (k = 0; k < 16; k++) {
                if (work->unkE8[k] != 0) {
                    busy = 1;
                    break;
                }
            }
        }
        if (busy == 0) {
            if (D_00657398 == 1 && work->readId == -0x7F) {
                model = (B3dModelParam *)B3D_GetModel(3);
                model->flags |= 0xE;
                D_00657398 = 0;
                if (D_00657390 != 4) {
                    D_00657390 = 1;
                }
            } else if (D_00657390 != 2 && D_00657390 != 4) {
                D_00657390 = 1;
            }
        } else {
            D_00657390 = 2;
        }
    } else if (work->stat == 2) {
        busy = 0;
        for (j = 0; j < 16; j++) {
            state = work->unk68[j];
            if (state == 1) {
                if (DISC_ReadCancel(work->unk78[j]) == state) {
                    work->unk68[j] = 2;
                }
                busy = 1;
            } else if (state == 2) {
                if (DISC_CancelChk(work->unk78[j]) == 1) {
                    work->unk68[j] = 0;
                } else {
                    busy = 1;
                }
            } else if (state == 4) {
                MKMS_PART_HANDLE(handle, j, work->unk8[1][j])
                FIFO_UnLockMemory(handle);
                FIFO_OpenMemory(handle);
                work->unk68[j] = 0;
            }
        }
        for (k = 0; k < 16; k++) {
            if (work->unkE8[k] == 1) {
                if (DISC_ReadCancel(work->unk118[k]) == 1) {
                    work->unkE8[k] = 2;
                }
                busy = 1;
            } else if (work->unkE8[k] == 2) {
                if (DISC_CancelChk(work->unk118[k]) == 1) {
                    work->unkE8[k] = 0;
                } else {
                    busy = 1;
                }
            } else if (work->unkE8[k] == 4) {
                FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk88[1][k])));
                work->unkE8[k] = 0;
            }
        }
        if (busy == 0) {
            txdId = 0x36;
            modelId = 10;
            for (i = 0; i < 3; i++) {
                if (D_005995D8[work->unk8[0][0]][i] != 0) {
                    B3D_RemoveChildModel(modelId);
                    B3D_DelModel(modelId);
                    modelId++;
                    B3D_DelTextureDictionary(txdId);
                    txdId++;
                }
            }
            B3D_RemoveGeometry(3, -1);
            B3D_DelModel(3);
            work->cloned = 0;
            for (j = 0; j < 16; j++) {
                if (work->unk8[0][j] != 0xFFFF) {
                    B3D_DelTextureDictionary(j + 0x26);
                }
            }
            B3D_DelAnimation(0x16);
            SYS_DelTask(D_0059AB9C);
            D_00657390 = 0;
        }
    }
}
