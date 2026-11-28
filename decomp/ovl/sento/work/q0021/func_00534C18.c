#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern s32 D_005DEFE8[11];
extern s32 D_005DF018[2];
extern s32 D_005DF020[2];
extern s32 D_005DF04C;
extern SesAnimSlot D_005E0F38[48];
extern u8 D_00593B48[][3];
extern void SEF_Init(void);
extern void SEF_Main(void);
extern void SEF_WeaponEraseCustomMS(u8 unit, u8 type);
extern void func_0053EF68(SesMainWork *work);
extern void func_005354C8(void);
/* code */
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
