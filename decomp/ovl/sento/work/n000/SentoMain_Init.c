#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GlbRec1BAE8 { u8 unk0; u8 pad1[0x11]; s8 unk12; u8 unk13; s32 unk14; u16 unk18[4]; u16 unk20; GlbPartEntry unk22[6]; u16 unk3A[10]; u8 unk4E[11]; u8 pad59[3]; s32 unk5C; s32 unk60; } GlbRec1BAE8;
typedef struct SentoMainWork { u8 state; u8 unk1; u8 unk2; u8 result; u8 unk4; u8 pad5[7]; u16 unkC[3]; u16 unk12[3]; s32 unk18; s32 unk1C; u8 pad20[4]; s16 unk24[5]; s16 unk2E[5]; s16 turn; u8 pad3A[4]; u8 unk3E; u8 pad3F; u8 unk40; u8 pad41[0x1F]; } SentoMainWork;
extern Task *D_005DD800;
extern s8 winPoseFlag;
extern s8 sentoKekka;
extern void SentoNaibu_Init(void);
extern s32 SentoNaibu_SetMaxCharge(u8 id, u8 charge);
extern void func_0051D7E0(Task *task);
extern void SNTALLW_Init(void);
extern void SEM_InitSentoEnshutsu(void);
extern void SEM_LoadSentoData(void);
extern void EVMF_InitMsg(s32 msgNo);
extern s32 EVENT_funcS(s32 arg);
/* code */
/* Sets up a battle: enemy records, party charge, the main battle task, its windows and the event handler. */
void SentoMain_Init(void)
{
    s8 unusedTbl[8] = { -1, -1, -1, -1, -1, -1, -1, -1 };
    SentoMainWork *work;
    s32 i;
    s8 pose;
    s8 charge;

    SentoNaibu_Init();
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F54[i] == 0xFFFF) {
            GLB_DATA->unk12F60[i].unk0 = 0xFFFF;
        } else {
            GLB_DATA->unk12F60[i].unk0 = GLB_DATA->unk12F54[i];
            GLB_DATA->unk12F60[i].unk4 = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk14;
            GLB_DATA->unk12F60[i].unk2 = GLB_DATA->unk144C8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk4].unk10[0];
            charge = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk13;
            if (charge > 10) {
                SentoNaibu_SetMaxCharge(i + 6, charge);
            }
            GLB_DATA->unk12F60[i].unk8 = charge;
            GLB_DATA->unk12F60[i].unkC = 0;
            GLB_DATA->unk12F60[i].unkA = 0;
        }
    }
    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk1 = GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk15;
        }
    }
    D_005DD800 = SYS_RgstTask(func_0051D7E0, 0x60, 0xFF);
    work = (SentoMainWork *)D_005DD800->state;
    work->state = 0;
    work->turn = 0;
    work->unk1 = 0;
    work->unk2 = 0;
    work->result = 0;
    work->unk18 = 0;
    work->unk1C = 0;
    work->unk3E = 0;
    for (i = 0; i < 3; i++) {
        work->unkC[i] = 0xFFFF;
        work->unk12[i] = 0xFFFF;
    }
    for (i = 0; i < 5; i++) {
        work->unk24[i] = -1;
        work->unk2E[i] = -1;
    }
    winPoseFlag = 0;
    for (i = 0; i < 5; i++) {
        if (GLB_DATA->unk12F54[i] != 0xFFFF) {
            pose = GLB_DATA->unk1BAE8[GLB_DATA->unk12FB0[GLB_DATA->unk12F60[i].unk0].unk2].unk12;
            if (pose != 0) {
                winPoseFlag |= pose;
            }
        }
    }
    work->unk40 = *(u8 *)0x01FFF878;
    work->unk4 = 0;
    sentoKekka = 0;
    INFOW_Init();
    SNTZENEIW_Init();
    SNTKOEIW_Init();
    SNTALLW_Init();
    SEM_InitSentoEnshutsu();
    SEM_LoadSentoData();
    EVMF_InitMsg(0x637D);
    EvtSet_EvtFunc(EVENT_funcS);
}
