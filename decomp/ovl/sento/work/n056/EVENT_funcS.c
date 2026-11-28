#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
/* Event/system state in the save work at 0x01FFD000. */
typedef struct SentoEvtSysWork { u8 pad0[0x236C]; u8 enemyTarget[0x20E]; u16 mapNo; u8 pad257C[0x32]; u8 unk25AE; u8 unk25AF; u8 unk25B0; u8 pad25B1[0x2BF]; u16 unk2870; u8 pad2872[6]; s32 bgm[0xAD]; } SentoEvtSysWork;
#define SENTO_EVT_SYS ((SentoEvtSysWork *)0x01FFD000)
extern void func_005539B8(Task *task);
extern s32 func_00553A28(void);
extern void func_00553A60(Task *task);
extern void func_00553AE0(Task *task);
extern void func_00553B68(Task *task);
extern void Sento_SkipWinPose(void);
/* code */
/* Battle event command handler: runs event script command cmd with its arguments and starts a wait task for commands that take time. */
void EVENT_funcS(s32 cmd, s32 *args, s32 argc)
{
    switch (cmd) {
    case 0x41: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        slot = func_00553A28();
        task = SYS_RgstTask(func_005539B8, 0x20, 0xFF);
        gEvtFuncInfo[slot].state = 1;
        gEvtFuncInfo[slot].unk0 = (s32)task;
        work = (EvfTaskWork *)task->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x42:
        SENTO_EVT_SYS->mapNo = args[0];
        SENTO_EVT_SYS->unk25AE = args[2];
        SENTO_EVT_SYS->unk25B0 = 2;
        SENTO_EVT_SYS->unk2870 = args[1];
        SENTO_EVT_SYS->unk25AF = 1;
        break;
    case 0x17:
        if (args[1] != -1) {
            SENTO_EVT_SYS->bgm[args[0]] = args[1];
        }
        SNDDRV_StartSound(SENTO_EVT_SYS->bgm[args[0]]);
        if (args[3] == 0) {
            SNDDRV_SetVolume(args[1], args[2]);
        } else {
            EvfTaskWork *work;

            SNDDRV_SetVolume(args[1], 0);
            work = (EvfTaskWork *)SYS_RgstTask(func_00553A60, 0x20, 0xFF)->state;
            work->unk0 = 0x17;
            work->slot = 0;
            work->unk8 = args[1];
            work->unkC = args[2];
            work->unk10 = args[3];
            work->unk14 = 0;
        }
        break;
    case 0x18:
        if (args[1] == 0) {
            SNDDRV_StopSound(SENTO_EVT_SYS->bgm[args[0]]);
        } else {
            EvfTaskWork *work;

            work = (EvfTaskWork *)SYS_RgstTask(func_00553AE0, 0x20, 0xFF)->state;
            work->unk0 = 0x18;
            work->slot = 0;
            work->unk8 = SENTO_EVT_SYS->bgm[args[0]];
            work->unkC = args[1];
            work->unk10 = SNDDRV_GetVolume(SENTO_EVT_SYS->bgm[args[0]]);
        }
        break;
    case 0x60: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;
        s32 bgm;

        printf("WAIT_BGM: %d\n", args[0]);
        bgm = SENTO_EVT_SYS->bgm[args[0]];
        if (SNDDRV_GetStat(bgm) != 4) {
            slot = func_00553A28();
            task = SYS_RgstTask(func_00553B68, 0x20, 0xFF);
            gEvtFuncInfo[slot].state = 1;
            gEvtFuncInfo[slot].unk0 = (s32)task;
            work = (EvfTaskWork *)task->state;
            work->unk0 = cmd;
            work->slot = slot;
            work->unk8 = bgm;
        }
        break;
    }
    case 0x33:
        SENTO_EVT_SYS->enemyTarget[args[0]] = 1;
        break;
    case 0x34:
        SENTO_EVT_SYS->enemyTarget[args[0]] = 0;
        break;
    case 0x6F: {
        GlbRec12F60 *teki;
        GlbRec1BAE8 *ms;
        u32 i;
        u16 enemy;
        s32 tp;

        for (i = 0; i < 5; i++) {
            teki = &GLB_DATA->unk12F60[i];
            if (teki->unk0 != 0xFFFF) {
                enemy = GLB_DATA->unk12FB0[teki->unk0].unk2;
                if (enemy == args[0]) {
                    ms = &GLB_DATA->unk1BAE8[enemy];
                    tp = ms->unk14;
                    EvtSetHensu((u16)args[1], (teki->unk4 * 100 + tp - 1) / tp);
                    break;
                }
            }
        }
        break;
    }
    case 0x70:
        Sento_SkipWinPose();
        break;
    case 0x6E: {
        u32 i;
        u8 member;

        EvtSetHensu((u16)args[1], 0);
        for (i = 0; i < 6; i++) {
            member = GLB_DATA->unkB89[i];
            if (member != 0xFF && GLB_DATA->unkB90[member].unk0 == args[0]) {
                EvtSetHensu((u16)args[1], 1);
                break;
            }
        }
        break;
    }
    case 0x7C: {
        GlbRec12F60 *teki;
        u32 i;

        EvtSetHensu((u16)args[1], 0);
        for (i = 0; i < 5; i++) {
            teki = &GLB_DATA->unk12F60[i];
            if (teki->unk0 != 0xFFFF && GLB_DATA->unk12FB0[teki->unk0].unk2 == args[0]) {
                EvtSetHensu((u16)args[1], 1);
                break;
            }
        }
        break;
    }
    case 0x7D:
        EvtSetHensu((u16)args[1], GLB_DATA->unk1880[args[0]].unkE);
        break;
    }
}
