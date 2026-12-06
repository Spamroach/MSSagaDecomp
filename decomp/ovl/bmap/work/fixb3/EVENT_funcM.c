#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* Stock unit record of the save data: its first 0x12 bytes are the unit name (unk0 = first character). */
typedef struct GlbRecBD8 { union { u8 unk0; char name[0x12]; }; u8 unk12; u8 unk13; u8 unk14; u8 unk15; u16 unk16[5]; u16 unk20[10]; u8 unk34[11]; u8 pad3F; s32 unk40; s32 unk44; } GlbRecBD8;
typedef struct EvfTaskWork { s32 unk0; s32 slot; s32 unk8; s32 unkC; s32 unk10; s32 unk14; s32 unk18; s32 unk1C; } EvfTaskWork;
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
typedef struct BmapUnitTemplate { char name[0x12]; u8 unk12[3]; u8 pad15; u16 sobi[6]; u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 subCol[3]; u8 pad41[3]; s32 unk44[2]; } BmapUnitTemplate;
typedef struct BmapCharaUnit { char name[0x12]; u8 unk12[3]; u8 unk15; u16 unk16[5]; u8 gridW; u8 gridH; GlbPartEntry sobi[6]; GlbPartEntry sobiPos[6]; u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 subCol[3]; u8 pad71[3]; s32 unk74[2]; } BmapCharaUnit;
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; s16 unk20; s16 unk22; u8 pad24[0xC]; } FmapChengInfo;
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
/* Stock unit record (GLB_DATA->unkBD8[], 0x48 bytes). */
typedef struct BmapStockUnit { char name[0x12]; u8 unk12[3]; u8 unk15; u16 unk16[5]; u16 parts[6]; u16 weapons[4]; u8 partCol[6]; u8 weaponCol[2]; u8 subCol[3]; u8 pad3F; s32 unk40[2]; } BmapStockUnit;
/* Treasure box info returned by CMMF_DoEvent_CheckItemBox. */
typedef struct EvtmItemBox { u8 pad0[2]; s8 unk2; u8 pad3; s16 unk4; s16 unk6; s16 unk8; } EvtmItemBox;
/* Entry of the event battle table D_005A0FB8. */
typedef struct EvtmBattleEntry { s16 id; s16 team; } EvtmBattleEntry;
/* Battle setup block at 0x01FEFF50. */
typedef struct EvtmBattleSetup { u8 pad0[2]; u8 tikei; u8 unk3; u16 enemy[5]; u8 unkE; } EvtmBattleSetup;
#define EVTM_BATTLE ((EvtmBattleSetup *)0x01FEFF50)
/* Event/system state in the save work at 0x01FFD000. */
typedef struct EvtmSysWork { u8 pad0[0x236C]; u8 enemyTarget[0x20E]; u16 mapNo; f32 pos[3]; f32 rot[3]; f32 shipX; u8 pad2598[4]; f32 shipZ; u8 pad25A0[0xF]; u8 unk25AF; u8 unk25B0; u8 pad25B1[0x2BF]; u16 unk2870; u8 pad2872[2]; u16 unk2874; u8 pad2876[2]; s32 bgm[0xAD]; s32 visitTown; s32 guideIcon; s32 gmapFlag[0x29][3]; u8 pad2D20; u8 notPlayMapBgm; u8 pad2D22[2]; u16 joinParty; u8 pad2D26[2]; s32 gmapTown; } EvtmSysWork;
#define EVTM_SYS ((EvtmSysWork *)0x01FFD000)
extern void func_00560028(const char *fmt, ...);
extern s32 func_0055FFF0(void);
extern void func_0055E880(Task *task);
extern void func_0055E918(Task *task);
extern void func_0055E988(Task *task);
extern void func_0055E9F8(Task *task);
extern void func_0055EA68(Task *task);
extern void func_0055EAD8(Task *task);
extern void func_0055EBC0(Task *task);
extern void func_0055ECC8(Task *task);
extern void func_0055ED70(Task *task);
extern void func_0055EDF0(Task *task);
extern void func_0055EE78(Task *task);
extern void func_0055EF28(Task *task);
extern void func_0055EF98(Task *task);
extern void func_0055F008(Task *task);
extern void func_0055F408(Task *task);
extern void func_0055F480(Task *task);
extern void func_0055F510(Task *task);
extern void func_0055F588(Task *task);
extern void func_0055F600(Task *task);
extern void func_0055F670(Task *task);
extern void func_0055F6E0(Task *task);
extern void func_0055F758(Task *task);
extern void func_0055F7D0(Task *task);
extern void func_0055F848(Task *task);
extern void func_0055F8C0(Task *task);
extern void func_0055FF10(Task *task);
extern void func_0055FF88(Task *task);
extern void func_0055F938(s32 charaNo, s32 tmplNo);
extern void FMAP_PreloadObj(s16 id, s8 mode);
extern s32 FMAP_CreateObjStatAll(void);
extern void FMAP_CreateObj(s16 id);
extern void FMAP_DeleteObj(s16 id);
extern void FMAP_setSceneModel(s16 id, s16 disp);
extern void FMAP_setLocateModel(s16 id, s16 gate);
extern void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z);
extern void FMAP_setWalkModel(s16 model, s16 gate);
extern void FMAP_setRunModel(s16 model, s16 gate);
extern void *FMAP_getNpcData(s32 a0, s32 a1, s32 a2);
extern s32 FMAP_getNpcRoteto2(void *npc, f32 *rx, f32 *ry, f32 *rz);
extern void FMAP_setTurnModel1(s16 id, s16 target, f32 rate);
extern void FMAP_setTurnModel2(s16 id, s16 target, f32 rate);
extern void FMAP_setTurnModel3(s16 id, s16 deg, f32 rate);
extern void FMAP_setTurnModel4(s16 id, s16 deg, f32 rate);
extern s32 FMAP_setNpcLook(void *npc, f32 rotY, f32 rate);
extern void FMAP_playMotionModel(s16 model, s16 motion);
extern void FMAP_taikiMotionModel(s16 model, s16 motion);
extern void FMAP_setFaceModel(s16 model, s16 face);
extern void FMAP_CameraMode(s32 mode);
extern void FMAP_CameraAngle(s16 dist, s16 angle, s16 speed);
extern void FMAP_CameraAngle2(s16 dist, s16 angle, s16 speed, s16 fov);
extern s32 FMAP_setNpcMoveOFF(void *npc);
extern void FMAP_setNpcMoveAUTO(void *npc);
extern s32 FMAP_setNpcLookAtNpc(void *npc, s16 targetId, f32 rate);
extern void EvList_Open(s32 menu, s32 mode);
extern s32 FMAP_IventMoveElevator(s16 floor);
extern s32 CMMV_hbgm_map;
extern void CPT_SetModel(s32 no, s32 model, s32 subModel);
extern void CPT_OpenCockpitGamen(s32 id0, s32 id1, s32 id2, s32 layout);
extern void CPT_CloseCockpitGamen(void);
extern void CPT_StartShindoCockpit(s32 id, u8 power);
extern void CPT_EndShindoCockpit(s32 id);
extern void CPT_OpenMonitor(s32 id, s32 kind, s32 instant);
extern void CPT_CloseMonitor(s32 id, s32 instant);
extern void CPT_RemoveModel(s32 no);
extern void CPT_SetCameraParam(s32 no, s32 param0, s32 param1);
extern s32 CMMF_DoEvent_CheckItemBox(s16 id);
extern s32 FMAP_IventOpenDoor(s16 id, FmapChengInfo *info);
extern s32 FMAP_IventCloseDoor(s16 id);
extern void EVPF_PachiReset(void);
extern s32 EvtScene_Init(s16 id);
extern void MMSF_MapNameStart(void);
extern void MEFFECT_SozaiRegist(s32 id);
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
extern s32 MEFFECT_EffectStart(u16 id);
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern void MEFFECT_SozaiDel(s32 sozai);
extern s32 D_00597138[5];
extern s32 FMAP_IventChk(FmapIventInfo *info);
extern s32 FMAP_EncountTeam(s16 teamNo, FmapEncountTeam *team);
extern u16 FMAP_GetPlayerTikei(void);
extern EvtmBattleEntry D_005A0FB8[0x144];
extern void FMAP_TaskDispOff(void);
extern void FMAP_TaskDispOn(void);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
extern s32 FMAP_getTargetColor(s16 id);
extern s32 D_00597150;
extern s32 ESEF_ScreenEffectStart(s32 id);
extern void ESEF_ScreenEffectStop(s32 id);
extern void FMAP_DisebleKorijyon(void);
extern void func_6988C0(s16 no, s8 flag1, s8 flag2, s8 flag4);
extern BmapUnitTemplate D_00596DA8[];
extern s32 func_694E28(s32 stockNo, s32 slot, s32 itemNo);
extern void func_694CE0(s32 itemNo, s32 num);
extern void func_699490(s32 stockNo);
extern void FMAP_MoveAutoOFF(void);
extern void FMAP_MoveAutoON(void);
extern void FMAP_playKihonMotionModel(s16 model);
extern void FMAP_worldMoveLimit(s16 id, f32 radius);
extern void FMAP_worldMoveLimitCancel(void);
extern void FMAP_CameraClearColor(u8 r, u8 g, u8 b);
extern void EVMF_SetTrigger(s32 id, s32 value);
extern s32 D_0059714C;
extern void FMAP_setEyeLightModel(s16 msNo, s16 on);
extern void FMAP_playNeckModel(s16 model, s16 motion);
extern void FMAP_IventSetToujyo(s16 msNo);
extern void FMAP_IventSetRiriku(s16 msNo);
extern void FMAP_IventSetTyakuriku(s16 msNo);
extern void FMAP_IventSetOriru(s16 msNo);
extern void FMAP_IventSetUtyuido(s16 msNo);
extern void FMAP_setFlyModel(s16 model, s16 gate);
extern void FMAP_setFlyModel4(s16 model, f32 x, f32 z);
extern void TownNaibu_ShukuhakuShuri(s32 credit);
extern void FMAP_worldTimeLimit(s16 sec);
extern void FMAP_worldTimeLimitCancel(void);
extern FmapPlayerWork *FMAP_PlayerWorkGet(void);
extern void ESEF_LFilterMakeForEventBtl(s32 id);
extern void FMAP_MsReload(void);
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
extern f32 D_0063EE10[];
/* Grabs a free event function slot and registers a 0x20-byte event task in it. */
/* The callers then fetch the task back from the slot table to reach its work area. */
#define EVTM_START_TASK(slot, task, func) \
    slot = func_0055FFF0(); \
    task = SYS_RgstTask(func, 0x20, 0xFF); \
    gEvtFuncInfo[slot].state = 1; \
    gEvtFuncInfo[slot].unk0 = (s32)task
extern void EVENT_funcM(s32 cmd, s32 *args, s32 argc);
/* code */
/* Map event command handler: runs event script command cmd with its arguments (debug-logs it) and starts a wait task for commands that take time. */
void EVENT_funcM(s32 cmd, s32 *args, s32 argc)
{
    u32 i;

    switch (cmd) {
    case 0x0:
        func_00560028("PRELOAD_OBJ:%d %d \n", args[0], args[1]);
        FMAP_PreloadObj(args[0], args[1]);
        break;
    case 0x1:
        func_00560028("PRELOAD_OBJ_CANCEL_ALL:\n");
        FMAP_PreloadObjCancelAll();
        break;
    case 0x2:
        FMAP_CreateObj(args[0]);
        break;
    case 0x3: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;
        s32 done;

        func_00560028("CREATE_OBJ_WAIT:\n");
        if (FMAP_CreateObjStatAll() == 0) {
            done = SNDDRV_ReadAdxDataEndChk();
            if (done == 1 && MEFFECT_SozaiGetStat(-1) == done) {
                EVPF_PachiReset();
                break;
            }
        }
        EVTM_START_TASK(slot, task, func_0055E880);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x3;
        work->slot = slot;
        break;
    }
    case 0x4:
        FMAP_DeleteObj(args[0]);
        break;
    case 0x5:
        func_00560028("LOCATE_MODEL:%d %d \n", args[0], args[1]);
        FMAP_setSceneModel(args[0], 0);
        FMAP_setLocateModel(args[0], args[1]);
        break;
    case 0x7E:
        func_00560028("LOCATE_MODEL2:%d %d %d %d\n", args[0], args[1], args[2], args[3]);
        FMAP_setSceneModel(args[0], 0);
        FMAP_setLocateModelXYZ(args[0], args[1], args[2], args[3]);
        break;
    case 0x6:
        func_00560028("REMOVE_MODEL:%d \n", args[0]);
        FMAP_setSceneModel(args[0], -1);
        break;
    case 0x7: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("WALK_MODEL: %d %d \n", args[0], args[1]);
        FMAP_setWalkModel(args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055E918);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = args[1];
        break;
    }
    case 0x8: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("RUN_MODEL: %d %d \n", args[0], args[1]);
        FMAP_setRunModel(args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055E918);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = args[1];
        break;
    }
    case 0x74:
        func_00560028("SAVE_NPC_ROTETO %d %d\n", args[0], args[1]);
        FMAP_getNpcRoteto2(FMAP_getNpcData(-1, -1, (s16)args[0]), NULL, &D_0063EE10[args[1]], NULL);
        break;
    case 0x9: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("TURN_MODEL1: %d %d \n", args[0], args[1]);
        FMAP_setTurnModel1(args[0], args[1], 1.0f / 6.0f);
        EVTM_START_TASK(slot, task, func_0055E988);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0xA: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("TURN_MODEL2: %d %d \n", args[0], args[1]);
        FMAP_setTurnModel2(args[0], args[1], 1.0f / 6.0f);
        EVTM_START_TASK(slot, task, func_0055E988);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0xB: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("TURN_MODEL3: %d %d \n", args[0], args[1]);
        FMAP_setTurnModel3(args[0], args[1], 1.0f / 6.0f);
        EVTM_START_TASK(slot, task, func_0055E988);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0xB;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0xC: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("TURN_MODEL4: %d %d \n", args[0], args[1]);
        FMAP_setTurnModel4(args[0], args[1], 1.0f / 6.0f);
        EVTM_START_TASK(slot, task, func_0055E988);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0xC;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x75: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("TURN_MODEL5: %d %d \n", args[0], args[1]);
        FMAP_setNpcLook(FMAP_getNpcData(-1, -1, (s16)args[0]), D_0063EE10[args[1]], 1.0f / 6.0f);
        EVTM_START_TASK(slot, task, func_0055E988);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0xD: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        FMAP_playMotionModel(args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055E9F8);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0xD;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0xE:
        FMAP_taikiMotionModel(args[0], args[1]);
        break;
    case 0xF:
        func_00560028("SET_FACE %d %d \n", args[0], args[1]);
        FMAP_setFaceModel(args[0], args[1]);
        break;
    case 0x10:
        func_00560028("CHANGE_CAMERA: %d \n", args[0]);
        ((void (*)(s8))FMAP_CameraMode)(args[0]);
        break;
    case 0x11:
        func_00560028("SET_CAMERA_PARAM: ");
        if (argc == 3) {
            func_00560028("%d %d %d\n", args[0], args[1], args[2]);
        } else {
            func_00560028("%d %d %d %d\n", args[0], args[1], args[2], args[3]);
        }
        if (argc == 3) {
            FMAP_CameraAngle(args[0], args[1], args[2]);
        } else {
            FMAP_CameraAngle2(args[0], args[1], args[2], args[3]);
        }
        break;
    case 0x12: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;
        void *npc;

        func_00560028("PLAY_NPC_MESSAGE: %d %d\n", args[0], args[1]);
        npc = FMAP_getNpcData(-1, -1, (s16)args[1]);
        FMAP_setNpcMoveOFF(npc);
        FMAP_setNpcLookAtNpc(npc, 1, 1.0f / 6.0f);
        EVTM_START_TASK(slot, task, func_0055EAD8);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x12;
        work->slot = slot;
        work->unk8 = args[1];
        work->unkC = args[0];
        if (args[1] != -1) {
            work->unk10 = 0;
        } else {
            work->unk10 = 1;
        }
        break;
    }
    case 0x65: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("PLAY_CHARA_MESSAGE: %d %d\n", args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055EBC0);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[1];
        work->unkC = args[0];
        work->unk10 = 0;
        break;
    }
    case 0x13: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("PLAY_EVENT_MESSAGE: %d %d\n", args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055EBC0);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = args[1];
        work->unk10 = 0;
        break;
    }
    case 0x14: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("PLAY_PROJECTION_MESSAGE: %d\n", args[0]);
        EVTM_START_TASK(slot, task, func_0055EBC0);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x14;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = -1;
        work->unk10 = 1;
        break;
    }
    case 0x63:
        func_00560028("SET_INSMESSAGEVAL: %d\n", args[0]);
        ((void (*)(s32, s32))EVMF_SetInsVal)(args[0], args[1]);
        break;
    case 0x15: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("OPEN_ELEVATOR_MENU: %d\n", args[0]);
        EvList_Open(args[0], 3);
        EVTM_START_TASK(slot, task, func_0055ECC8);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x15;
        work->slot = slot;
        break;
    }
    case 0x16:
        func_00560028("MOVE_ELEVATOR: %d\n", args[0]);
        FMAP_IventMoveElevator(args[0]);
        break;
    case 0x17: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("PLAY_BGM: %d %d %d %d\n", args[0], args[1], args[2], args[3]);
        if (args[1] < 0) {
            EVTM_SYS->bgm[args[0]] = CMMV_hbgm_map;
        } else {
            EVTM_SYS->bgm[args[0]] = args[1];
        }
        SNDDRV_StartSound(EVTM_SYS->bgm[args[0]]);
        if (args[3] != 0) {
            SNDDRV_SetVolume(args[1], 0);
            task = SYS_RgstTask(func_0055ED70, 0x20, 0xFF);
            work = (EvfTaskWork *)task->state;
            work->unk0 = 0x17;
            work->slot = 0;
            work->unk8 = args[1];
            work->unkC = args[2];
            work->unk10 = args[3];
            work->unk14 = 0;
        } else {
            SNDDRV_SetVolume(args[1], args[2]);
        }
        break;
    }
    case 0x18: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("STOP_BGM: %d %d\n", args[0], args[1]);
        if (args[1] == 0) {
            SNDDRV_StopSound(EVTM_SYS->bgm[args[0]]);
        } else {
            task = SYS_RgstTask(func_0055EDF0, 0x20, 0xFF);
            work = (EvfTaskWork *)task->state;
            work->unk0 = 0x18;
            work->slot = 0;
            work->unk8 = EVTM_SYS->bgm[args[0]];
            work->unkC = args[1];
            work->unk10 = SNDDRV_GetVolume(EVTM_SYS->bgm[args[0]]);
        }
        break;
    }
    case 0x60: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;
        s32 bgm;

        func_00560028("WAIT_BGM: %d\n", args[0]);
        bgm = EVTM_SYS->bgm[args[0]];
        if (SNDDRV_GetStat(bgm) != 4) {
            EVTM_START_TASK(slot, task, func_0055EE78);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = cmd;
            work->slot = slot;
            work->unk8 = bgm;
        }
        break;
    }
    case 0x46:
        func_00560028("NOTPLAY_MAPBGM\n");
        EVTM_SYS->notPlayMapBgm = 1;
        break;
    case 0x44:
        func_00560028("LOAD_SE: %d\n", args[0]);
        SNDDRV_ReadAdxData(args[0]);
        break;
    case 0x68: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("LOADENDCHK_SE\n");
        if (SNDDRV_ReadAdxDataEndChk() == 0) {
            EVTM_START_TASK(slot, task, func_0055EF28);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = cmd;
            work->slot = slot;
        }
        break;
    }
    case 0x19:
        func_00560028("PLAY_SE: %d\n", args[0]);
        if (SNDDRVN_GetPlayFml(args[0]) == 1) {
            SNDDRV_RegistSndData_USR(args[0], 0, 0);
        }
        SNDDRV_StartSound(args[0]);
        break;
    case 0x1A:
        func_00560028("STOP_SE: %d\n", args[0]);
        SNDDRV_StopSound(args[0]);
        break;
    case 0x1B: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("WAIT_SE: %d\n", args[0]);
        if (SNDDRV_GetStat(args[0]) != 4) {
            EVTM_START_TASK(slot, task, func_0055EE78);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = 0x1B;
            work->slot = slot;
            work->unk8 = args[0];
        }
        break;
    }
    case 0x45:
        func_00560028("WAIT_SE:\n");
        SNDDRV_DelAdxData_All();
        break;
    case 0x47:
        func_00560028("DEL_SE: %d\n", args[0]);
        SNDDRV_DelAdxData(args[0]);
        break;
    case 0x80:
        func_00560028("CHENGE_SE_VOL: %d %d\n", args[0], args[1]);
        SNDDRV_SetVolume(args[1], args[2]);
        break;
    case 0x1C:
        func_00560028("SET_COKPIT: %d %d %d\n", args[0], args[1], args[2]);
        CPT_SetModel(args[0], args[1], args[2]);
        break;
    case 0x1D:
        func_00560028("OPEN_COKPIT:: %d %d %d %d\n", args[0], args[1], args[2], args[3]);
        if (argc == 2) {
            CPT_OpenCockpitGamen(args[1], -1, -1, args[0]);
        } else if (argc == 3) {
            CPT_OpenCockpitGamen(args[1], args[2], -1, args[0]);
        } else if (argc == 4) {
            CPT_OpenCockpitGamen(args[1], args[2], args[3], args[0]);
        }
        break;
    case 0x1E:
        func_00560028("CLOSE_COKPIT:\n");
        CPT_CloseCockpitGamen();
        break;
    case 0x4C:
        func_00560028("START_COKPIT_VIBRATION:\n");
        ((void (*)(s32, s32))CPT_StartShindoCockpit)(args[0], args[1]);
        break;
    case 0x4D:
        func_00560028("STOP_COKPIT_VIBRATION:\n");
        CPT_EndShindoCockpit(args[0]);
        break;
    case 0x1F: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("OPEN_MONITOR: %d %d %d\n", args[0], args[1], args[2]);
        CPT_OpenMonitor(args[0], args[1], args[2]);
        if (args[2] == 1) {
            EVTM_START_TASK(slot, task, func_0055EF98);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = 0x1F;
            work->slot = slot;
            work->unk8 = args[0];
        }
        break;
    }
    case 0x20: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("CLOSE_MONITOR: %d %d \n", args[0], args[1]);
        CPT_CloseMonitor(args[0], args[1]);
        if (args[1] == 1) {
            EVTM_START_TASK(slot, task, func_0055EF98);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = 0x20;
            work->slot = slot;
            work->unk8 = args[0];
        }
        break;
    }
    case 0x21:
        func_00560028("REMOVE_COKPIT: %d \n", args[0]);
        CPT_RemoveModel(args[0]);
        break;
    case 0x22:
        func_00560028("SET_COKPIT_CAMERA_PARAM: %d %d %d\n", args[0], args[1], args[2]);
        CPT_SetCameraParam(args[0], args[1], args[2]);
        break;
    case 0x23: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;
        s32 no;
        s32 page;
        s32 idx;
        s32 id;
        EvtmItemBox *box;

        func_00560028("OPEN_TBOX: %d \n", args[0]);
        no = args[0] - 2000;
        page = no / 256;
        idx = no % 256;
        if (page == 0) {
            page = 0x60;
        } else if (page == 1) {
            page = 0x61;
        } else {
            page = 0x62;
        }
        EvtSetHairetsu(page, idx, 1);
        box = (EvtmItemBox *)CMMF_DoEvent_CheckItemBox(args[0]);
        EVTM_START_TASK(slot, task, func_0055F008);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x23;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = box->unk2;
        work->unk10 = box->unk4;
        work->unk14 = box->unk6;
        work->unk18 = 0;
        work->unk1C = box->unk8;
        break;
    }
    case 0x24: {
        FmapChengInfo cheng;

        func_00560028("OPEN_DOOR: %d\n", args[0]);
        FMAP_IventOpenDoor(args[0], &cheng);
        break;
    }
    case 0x25:
        func_00560028("CLOSE_DOOR: %d\n", args[0]);
        FMAP_IventCloseDoor(args[0]);
        break;
    case 0x26: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("START_SCENEEVENT: %d\n", args[0]);
        EVPF_PachiStop();
        EvtScene_Init(args[0]);
        EVTM_START_TASK(slot, task, func_0055F588);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x26;
        work->slot = slot;
        break;
    }
    case 0x27:
        func_00560028("DISP_MAP_NAME:\n");
        MMSF_MapNameStart();
        break;
    case 0x28:
        func_00560028("LOAD_MAPEFFECT:%d\n", args[0]);
        MEFFECT_SozaiRegist(args[0]);
        break;
    case 0x29: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("LOADWAIT_MAPEFFECT:\n");
        if (MEFFECT_SozaiGetStat(-1) == 0) {
            EVTM_START_TASK(slot, task, func_0055F408);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = cmd;
            work->slot = slot;
        }
        break;
    }
    case 0x2A:
        func_00560028("START_MAPEFFECT:%d %d\n", args[0], args[1]);
        D_00597138[args[1]] = ((s32 (*)(s32))MEFFECT_EffectStart)(args[0]);
        break;
    case 0x4A: {
        u8 *p;

        func_00560028("SET_MAPEFFECTWORK: %d %d %d %d\n", args[0], args[1], args[2], args[3]);
        p = (u8 *)MEFFECT_EffectGetWork(D_00597138[args[0]]) + args[1];
        if (args[2] == 1) {
            *p = args[3];
        } else if (args[2] == 2) {
            *(u16 *)p = args[3];
        } else if (args[2] == 4) {
            *(s32 *)p = args[3];
        }
        break;
    }
    case 0x2B: {
        Task *task;
        EvfTaskWork *work;

        func_00560028("STOP_MAPEFFECT:%d\n", args[0]);
        MEFFECT_EffectGetWork(D_00597138[args[0]])->unk0 = 0xFE;
        task = SYS_RgstTask(func_0055F480, 0x20, 0xFF);
        work = (EvfTaskWork *)task->state;
        work->unk0 = cmd;
        work->slot = i;
        work->unk8 = args[0];
        break;
    }
    case 0x4B: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("CHECK_MAPEFFECT_STOP : %d \n", args[0]);
        if (D_00597138[args[0]] != -1) {
            EVTM_START_TASK(slot, task, func_0055F510);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = cmd;
            work->slot = slot;
            work->unk8 = args[0];
        }
        break;
    }
    case 0x2C:
        func_00560028("DEL_MAPEFFECT:%d\n", args[0]);
        MEFFECT_SozaiDel(args[0]);
        break;
    case 0x2D: {
        FmapIventInfo ivent;
        s32 ret;

        func_00560028("CHENGE_AREA1:");
        if ((ret = FMAP_IventChk(&ivent)) == 1) {
            EVTM_SYS->mapNo = ivent.mapNo;
            EVTM_SYS->unk25B0 = 2;
            EVTM_SYS->unk2870 = EVTM_SYS->unk2874 = ivent.unk8;
            EVTM_SYS->pos[0] = ivent.pos[0];
            EVTM_SYS->pos[1] = ivent.pos[1];
            EVTM_SYS->pos[2] = ivent.pos[2];
            EVTM_SYS->rot[0] = ivent.rot[0];
            EVTM_SYS->rot[1] = ivent.rot[1];
            EVTM_SYS->rot[2] = ivent.rot[2];
            EVTM_SYS->unk25AF = 1;
            func_00560028("%d %d \n", ivent.mapNo, ivent.unk8);
        }
        break;
    }
    case 0x2E:
        func_00560028("CHENGE_AREA2: %d %d %d\n", args[0], args[1], args[2]);
        EVTM_SYS->mapNo = args[0];
        if (args[2] == 0) {
            EVTM_SYS->unk25B0 = 3;
        } else {
            EVTM_SYS->unk25B0 = 2;
        }
        EVTM_SYS->unk2870 = args[1];
        if ((u16)(EVTM_SYS->unk2870 - 0xAF0) < 0x3C4) {
            EVTM_SYS->unk2874 = EVTM_SYS->unk2870;
        }
        EVTM_SYS->unk25AF = 1;
        break;
    case 0x2F: {
        FmapEncountTeam team;

        s32 j;

        func_00560028("START_BATTLE: %d\n", args[0]);
        FMAP_EncountTeam(args[0], &team);
        if (args[1] == -1) {
            EVTM_BATTLE->tikei = FMAP_GetPlayerTikei();
        } else {
            EVTM_BATTLE->tikei = args[1];
        }
        EVTM_BATTLE->unk3 = 1;
        for (j = 0; j < 5; j++) {
            EVTM_BATTLE->enemy[j] = team.unk2[j];
        }
        EVTM_BATTLE->unkE = 1;
        EVTM_SYS->unk25AF = 1;
        EVTM_SYS->unk25B0 = 4;
        break;
    }
    case 0x49: {
        FmapEncountTeam team;

        s32 j;
        u32 k;

        func_00560028("START_BATTLE2: %d %d\n", args[0], args[1]);
        for (k = 0; k < 0x144; k++) {
            if (D_005A0FB8[k].id == args[0]) {
                break;
            }
        }
        if (k < 0x144) {
            FMAP_EncountTeam(D_005A0FB8[k].team, &team);
            if (args[1] == -1) {
                EVTM_BATTLE->tikei = FMAP_GetPlayerTikei();
            } else {
                EVTM_BATTLE->tikei = args[1];
            }
            EVTM_BATTLE->unk3 = 1;
            for (j = 0; j < 5; j++) {
                EVTM_BATTLE->enemy[j] = team.unk2[j];
            }
            EVTM_BATTLE->unkE = 1;
            EVTM_SYS->unk25AF = 1;
            EVTM_SYS->unk25B0 = 4;
        }
        break;
    }
    case 0x30:
        func_00560028("ENDING:\n");
        EVTM_SYS->unk25AF = 1;
        EVTM_SYS->unk25B0 = 1;
        break;
    case 0x79:
        func_00560028("STAFFROLL\n");
        EVTM_SYS->unk25AF = 1;
        EVTM_SYS->unk25B0 = 6;
        break;
    case 0x31:
        func_00560028("DISPOFF_MAP:\n");
        FMAP_TaskDispOff();
        ESEF_LFilterSetDispChunk(0);
        break;
    case 0x32:
        func_00560028("DISPON_MAP:\n");
        FMAP_TaskDispOn();
        ESEF_LFilterSetDispChunk(1);
        break;
    case 0x33: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("DISPON_ENEMYTARGET: %d\n", args[0]);
        EVTM_SYS->enemyTarget[args[0]] = 1;
        if (FMAP_getNpcData(-1, -1, (s16)args[0]) != NULL && FMAP_getTargetColor(args[0]) != 0
            && MEFFECT_SozaiGetStat(3) == 0 && D_00597150 == 0) {
            D_00597150 = 1;
            EVTM_START_TASK(slot, task, func_0055FF10);
            work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
            work->unk0 = cmd;
            work->slot = slot;
        }
        break;
    }
    case 0x34:
        func_00560028("DISPOFF_ENEMYTARGET: %d\n", args[0]);
        EVTM_SYS->enemyTarget[args[0]] = 0;
        break;
    case 0x61: {
        s32 no;

        func_00560028("GET_ENEMYTARGETFLAG: %d %d\n", args[0], args[1]);
        no = args[0];
        EvtSetHensu((u16)args[1], EVTM_SYS->enemyTarget[no]);
        break;
    }
    case 0x62:
        func_00560028("GET_ITEMNUM: %d %d\n", args[0], args[1]);
        EvtSetHensu((u16)args[1], (s8)GLB_DATA->unk7B2[args[0]]);
        break;
    case 0x35:
        func_00560028("START_SCREEN_EFFECT: %d\n", args[0]);
        ESEF_ScreenEffectStart(args[0]);
        break;
    case 0x36:
        func_00560028("STOP_SCREEN_EFFECT: %d\n", args[0]);
        ESEF_ScreenEffectStop(args[0]);
        break;
    case 0x37: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("WAIT_SCREEN_EFFECT: %d\n", args[0]);
        EVTM_START_TASK(slot, task, func_0055F600);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = 0x37;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x38:
        func_00560028("STOP_EVENT_TRIGER:\n");
        FMAP_DisebleKorijyon();
        break;
    case 0x39: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("ADD_MEMBER: %d %d %d %d %d\n", args[0], args[1], args[2], args[3], args[4]);
        ((void (*)(s16, s8, s8, s8, s8))func_6984E0)(args[0], args[1], args[2], args[3], args[4]);
        CHARFACE_LoadStart();
        EVTM_START_TASK(slot, task, func_0055F670);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        break;
    }
    case 0x3A:
        func_00560028("REMOVE_MEMBER: %d %d %d %d\n", args[0], args[1], args[2], args[3]);
        func_6988C0(args[0], args[1], args[2], args[3]);
        CHARFACE_DelTexture();
        break;
    case 0x76:
        func_00560028("ADD_STOCKMEMBER: %d\n", args[0]);
        GLB_DATA->unk1880[args[0]].unk76 |= 1;
        break;
    case 0x83:
        func_00560028("DEL_STOCKMEMBER: %d\n", args[0]);
        GLB_DATA->unk1880[args[0]].unk76 &= ~1;
        break;
    case 0x84:
        func_00560028("SET_JOINPARTY: %d\n", args[0]);
        EVTM_SYS->joinParty |= 1 << args[0];
        break;
    case 0x7B:
        func_00560028("ADD_STOCKUNIT : %d %d\n", args[0], args[1]);
        {
        BmapUnitTemplate *tmpl = &D_00596DA8[args[0]];
        BmapStockUnit *unit;
        s32 no = func_694E28(-1, 9, tmpl->parts[0]);

        if (no != -1) {
            func_694CE0(tmpl->parts[0], 1);
            unit = (BmapStockUnit *)GLB_DATA->unkBD8[no].name;
            if (tmpl->parts[1] != 0xFFFF) {
                func_694CE0(tmpl->parts[1], 1);
                func_694E28(no, 4, tmpl->parts[1]);
            }
            if (tmpl->parts[2] != 0xFFFF) {
                func_694CE0(tmpl->parts[2], 1);
                func_694E28(no, 5, tmpl->parts[2]);
            }
            if (tmpl->parts[3] != 0xFFFF) {
                func_694CE0(tmpl->parts[3], 1);
                func_694E28(no, 6, tmpl->parts[3]);
            }
            if (tmpl->parts[4] != 0xFFFF) {
                func_694CE0(tmpl->parts[4], 1);
                func_694E28(no, 7, tmpl->parts[4]);
            }
            if (tmpl->parts[5] != 0xFFFF) {
                func_694CE0(tmpl->parts[5], 1);
                func_694E28(no, 8, tmpl->parts[5]);
            }
            for (i = 0; i < 4; i++) {
                if (tmpl->weapons[i] != 0xFFFF) {
                    func_694CE0(tmpl->weapons[i], 1);
                    func_694E28(no, i, tmpl->weapons[i]);
                }
            }
            for (i = 0; i < 6; i++) {
                if (tmpl->sobi[i] != 0xFFFF && GLB_CheckItemAdd(tmpl->sobi[i]) != 0) {
                    func_694CE0(tmpl->sobi[i], 1);
                }
            }
            strcpy(unit->name, tmpl->name);
            for (i = 0; i < 3; i++) {
                unit->unk12[i] = tmpl->unk12[i];
            }
            func_699490(no);
            unit->partCol[0] = tmpl->partCol[0];
            unit->partCol[1] = tmpl->partCol[1];
            unit->partCol[2] = tmpl->partCol[2];
            unit->partCol[3] = tmpl->partCol[3];
            unit->partCol[4] = tmpl->partCol[4];
            unit->partCol[5] = tmpl->partCol[5];
            for (i = 0; i < 2; i++) {
                unit->weaponCol[i] = tmpl->weaponCol[i];
            }
            unit->subCol[0] = tmpl->subCol[0];
            unit->subCol[1] = tmpl->subCol[1];
            unit->subCol[2] = tmpl->subCol[2];
            for (i = 0; i < 2; i++) {
                unit->unk40[i] |= tmpl->unk44[i];
            }
            EvtSetHensu((u16)args[1], no);
        }
        break;
    }
    case 0x3B: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("GET_ITEM: %d %d %d\n", args[0], args[1], args[2]);
        EVTM_START_TASK(slot, task, func_0055F008);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = -1;
        work->unkC = args[0];
        work->unk10 = args[1];
        work->unk14 = args[2];
        work->unk1C = -1;
        work->unk18 = 0;
        break;
    }
    case 0x3C:
        func_00560028("DEL_ITEM: %d %d %d\n", args[0], args[1], args[2]);
        switch (args[0]) {
        case 4:
            break;
        case 5: {
            s32 money = GLB_DATA->unk0 - args[1];

            if (money < 0) {
                GLB_DATA->unk0 = 0;
            } else {
                GLB_DATA->unk0 = money;
            }
            break;
        }
        default:
            func_694CE0((u16)args[1], -args[2]);
            break;
        }
        break;
    case 0x64: {
        BmapStockUnit *unit;
        BmapCharaUnit *chara;
        s32 no;

        func_00560028("ADD_CHARAUNIT: %d\n", args[0]);
        chara = (BmapCharaUnit *)&GLB_DATA->unk1DA8[args[0]];
        no = func_694E28(-1, 9, chara->parts[0]);
        if (no != -1) {
            func_694CE0(chara->parts[0], 1);
            unit = (BmapStockUnit *)GLB_DATA->unkBD8[no].name;
            if (chara->parts[1] != 0xFFFF) {
                func_694CE0(chara->parts[1], 1);
                func_694E28(no, 4, chara->parts[1]);
            }
            if (chara->parts[2] != 0xFFFF) {
                func_694CE0(chara->parts[2], 1);
                func_694E28(no, 5, chara->parts[2]);
            }
            if (chara->parts[3] != 0xFFFF) {
                func_694CE0(chara->parts[3], 1);
                func_694E28(no, 6, chara->parts[3]);
            }
            if (chara->parts[4] != 0xFFFF) {
                func_694CE0(chara->parts[4], 1);
                func_694E28(no, 7, chara->parts[4]);
            }
            if (chara->parts[5] != 0xFFFF) {
                func_694CE0(chara->parts[5], 1);
                func_694E28(no, 8, chara->parts[5]);
            }
            for (i = 0; i < 4; i++) {
                if (chara->weapons[i] != 0xFFFF) {
                    func_694CE0(chara->weapons[i], 1);
                    func_694E28(no, i, chara->weapons[i]);
                }
            }
            for (i = 0; i < 6; i++) {
                if (chara->sobi[i].type != 0xFFFF && GLB_CheckItemAdd(chara->sobi[i].part) != 0) {
                    func_694CE0(chara->sobi[i].part, 1);
                }
            }
            strcpy(unit->name, chara->name);
            for (i = 0; i < 3; i++) {
                unit->unk12[i] = chara->unk12[i];
            }
            func_699490(no);
            unit->partCol[0] = chara->partCol[0];
            unit->partCol[1] = chara->partCol[1];
            unit->partCol[2] = chara->partCol[2];
            unit->partCol[3] = chara->partCol[3];
            unit->partCol[4] = chara->partCol[4];
            unit->partCol[5] = chara->partCol[5];
            for (i = 0; i < 2; i++) {
                unit->weaponCol[i] = chara->weaponCol[i];
            }
            unit->subCol[0] = chara->subCol[0];
            unit->subCol[1] = chara->subCol[1];
            unit->subCol[2] = chara->subCol[2];
        }
        break;
    }
    case 0x3D:
        func_00560028("OFF_NPCSCRIPT:\n");
        if (args[0] == -1) {
            FMAP_MoveAutoOFF();
        } else {
            FMAP_setNpcMoveOFF(FMAP_getNpcData(-1, -1, (s16)args[0]));
        }
        break;
    case 0x3E:
        func_00560028("ON_NPCSCRIPT:\n");
        if (args[0] == -1) {
            FMAP_MoveAutoON();
        } else {
            FMAP_setNpcMoveAUTO(FMAP_getNpcData(-1, -1, (s16)args[0]));
        }
        break;
    case 0x69:
        func_00560028("PLAY_KIHONMOTION:%d\n", args[0]);
        FMAP_playKihonMotionModel(args[0]);
        break;
    case 0x3F:
        func_00560028("LIMIT_MAP_MOVE: %d %d\n", args[0], args[1]);
        FMAP_worldMoveLimit(args[0], args[1]);
        break;
    case 0x40:
        func_00560028("LIMIT_CANCEL_MAP_MOVE:\n");
        FMAP_worldMoveLimitCancel();
        break;
    case 0x43:
        func_00560028("OPEN_SHOP:\n");
        EVTM_SYS->unk25AF = 1;
        EVTM_SYS->unk25B0 = 5;
        break;
    case 0x48: {
        u8 *camera;

        func_00560028("SET_CLEARCOLOR: %d %d %d\n", args[0], args[1], args[2]);
        camera = B3D_GetCamera(3);
        camera[0x4C] = args[0];
        camera[0x4D] = args[1];
        camera[0x4E] = args[2];
        FMAP_CameraClearColor(args[0], args[1], args[2]);
        break;
    }
    case 0x4E:
        func_00560028("SET_MESSAGETRIGGER_ON:\n");
        EVMF_SetTrigger(0, 0);
        D_0059714C = args[0];
        break;
    case 0x4F:
        func_00560028("SLEEP %d:\n", args[0]);
        EVTHI_SetSleepCnt(args[0]);
        break;
    case 0x50: {
        u8 member;

        func_00560028("GET_PARTYMEMBER %d %d\n", args[0], args[1]);
        member = GLB_DATA->unkB89[args[1]];
        if (member != 0xFF) {
            EvtSetHensu((u16)args[0], GLB_DATA->unkB90[member].unk0);
        } else {
            EvtSetHensu((u16)args[0], 0xFF);
        }
        break;
    }
    case 0x51:
        func_00560028("SET_EYELIGHT %d %d\n", args[0], args[1]);
        FMAP_setEyeLightModel(args[0], args[1]);
        break;
    case 0x52:
        func_00560028("SET_GUIDEMAP_ICON %d %d %d\n", args[0], args[1], args[2]);
        if (args[1] != 0) {
            if (args[0] != 0) {
                EVTM_SYS->guideIcon |= 1 << args[2];
            } else {
                EVTM_SYS->guideIcon &= ~(1 << args[2]);
            }
        } else {
            if (args[0] != 0) {
                EVTM_SYS->gmapTown |= 1 << args[2];
            } else {
                EVTM_SYS->gmapTown &= ~(1 << args[2]);
            }
        }
        break;
    case 0x81:
        func_00560028("SET_VISIT_TOWN %d %d\n", args[0], args[1]);
        if (args[0] != 0) {
            EVTM_SYS->visitTown |= 1 << args[1];
        } else {
            EVTM_SYS->visitTown &= ~(1 << args[1]);
        }
        break;
    case 0x6A:
        func_00560028("CLEAR_VISITTOWN\n");
        EVTM_SYS->visitTown = 0;
        break;
    case 0x6B:
        func_00560028("COPY_GMAP_TOWN\n");
        EVTM_SYS->visitTown = EVTM_SYS->gmapTown;
        break;
    case 0x53: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("PLAY_NECKMOTION %d %d\n", args[0], args[1]);
        FMAP_playNeckModel(args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055EA68);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x54: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("GETON_SHIP %d\n");
        FMAP_IventSetToujyo(args[0]);
        EVTM_START_TASK(slot, task, func_0055F6E0);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x55: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("TAKEOFF_SHIP\n");
        FMAP_IventSetRiriku(args[0]);
        EVTM_START_TASK(slot, task, func_0055F758);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x56: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("LANDING_SHIP %d\n", args[0]);
        FMAP_IventSetTyakuriku(args[0]);
        EVTM_START_TASK(slot, task, func_0055F7D0);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x57: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("GETOFF_SHIP %d\n", args[0]);
        FMAP_IventSetOriru(args[0]);
        EVTM_START_TASK(slot, task, func_0055F848);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x58: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("LAUNCH_SHIP %d\n", args[0]);
        FMAP_IventSetUtyuido(args[0]);
        EVTM_START_TASK(slot, task, func_0055F8C0);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        break;
    }
    case 0x59:
        func_00560028("SET_SHIPTYPE %d %d\n");
        if (args[0] == -1) {
            if (args[1] != 0) {
                GLB_DATA->unkB8F |= 0x80;
            } else {
                GLB_DATA->unkB8F &= 0x7F;
            }
        } else {
            GLB_DATA->unkB8F = (args[1] > 0) ? (args[0] | 0x80) : args[0];
        }
        break;
    case 0x5A: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("MOVE_SHIP1 %d %d\n", args[0], args[1]);
        FMAP_setFlyModel(args[0], args[1]);
        EVTM_START_TASK(slot, task, func_0055E918);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = args[1];
        break;
    }
    case 0x5B: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("MOVE_SHIP2 %d %d %d \n", args[0], args[1], args[2]);
        FMAP_setFlyModel4(args[0], args[1], args[2]);
        EVTM_START_TASK(slot, task, func_0055E918);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        work->unk8 = args[0];
        work->unkC = args[1];
        break;
    }
    case 0x72:
        func_00560028("MOVE_SHIP1_N %d %d\n", args[0], args[1]);
        FMAP_setFlyModel(args[0], args[1]);
        break;
    case 0x73:
        func_00560028("MOVE_SHIP2_N\n");
        FMAP_setFlyModel4(args[0], args[1], args[2]);
        break;
    case 0x5C:
        func_00560028("LOCATE_SHIP\n");
        EVTM_SYS->shipX = args[0];
        EVTM_SYS->shipZ = args[1];
        break;
    case 0x5D:
        func_00560028("HEALING_PTMEMBER\n");
        TownNaibu_ShukuhakuShuri(0);
        break;
    case 0x5E:
        func_00560028("SET_TIMEOUTEVENT\n");
        FMAP_worldTimeLimit(args[0]);
        break;
    case 0x5F:
        func_00560028("DEL_TIMEOUTEVENT\n");
        FMAP_worldTimeLimitCancel();
        break;
    case 0x66: {
        BmapStockUnit *unit;
        BmapCharaUnit *chara;
        BmapUnitTemplate *tmpl;
        s32 found;
        s32 no;

        found = 0;
        i = 0;
        func_00560028("CHARAUNIT_OVERWRITE %d %d %d\n", args[0], args[1]);
        for (; i < 6; i++) {
            no = GLB_DATA->unkB89[i];
            if (no != 0xFF && GLB_DATA->unkB90[no].unk0 == args[0]) {
                found = 1;
                break;
            }
        }
        if (found) {
            chara = (BmapCharaUnit *)&GLB_DATA->unk1DA8[args[0]];
            no = func_694E28(-1, 9, chara->parts[0]);
            if (no != -1) {
                unit = (BmapStockUnit *)GLB_DATA->unkBD8[no].name;
                if (chara->parts[1] != 0xFFFF) {
                    func_694E28(no, 4, chara->parts[1]);
                }
                if (chara->parts[2] != 0xFFFF) {
                    func_694E28(no, 5, chara->parts[2]);
                }
                if (chara->parts[3] != 0xFFFF) {
                    func_694E28(no, 6, chara->parts[3]);
                }
                if (chara->parts[4] != 0xFFFF) {
                    func_694E28(no, 7, chara->parts[4]);
                }
                if (chara->parts[5] != 0xFFFF) {
                    func_694E28(no, 8, chara->parts[5]);
                }
                for (i = 0; i < 4; i++) {
                    if (chara->weapons[i] != 0xFFFF) {
                        func_694E28(no, i, chara->weapons[i]);
                    }
                }
                strcpy(unit->name, chara->name);
                for (i = 0; i < 3; i++) {
                    unit->unk12[i] = chara->unk12[i];
                    chara->unk12[i] = 0;
                }
                func_699490(no);
                unit->partCol[0] = chara->partCol[0];
                unit->partCol[1] = chara->partCol[1];
                unit->partCol[2] = chara->partCol[2];
                unit->partCol[3] = chara->partCol[3];
                unit->partCol[4] = chara->partCol[4];
                unit->partCol[5] = chara->partCol[5];
                for (i = 0; i < 2; i++) {
                    unit->weaponCol[i] = chara->weaponCol[i];
                }
                unit->subCol[0] = chara->subCol[0];
                unit->subCol[1] = chara->subCol[1];
                unit->subCol[2] = chara->subCol[2];
            }
        }
        func_0055F938(args[0], args[1]);
        if (found) {
            tmpl = &D_00596DA8[args[1]];
            func_694CE0(tmpl->parts[0], 1);
            if (tmpl->parts[1] != 0xFFFF) {
                func_694CE0(tmpl->parts[1], 1);
            }
            if (tmpl->parts[2] != 0xFFFF) {
                func_694CE0(tmpl->parts[2], 1);
            }
            if (tmpl->parts[3] != 0xFFFF) {
                func_694CE0(tmpl->parts[3], 1);
            }
            if (tmpl->parts[4] != 0xFFFF) {
                func_694CE0(tmpl->parts[4], 1);
            }
            if (tmpl->parts[5] != 0xFFFF) {
                func_694CE0(tmpl->parts[5], 1);
            }
            for (i = 0; i < 4; i++) {
                if (tmpl->weapons[i] != 0xFFFF) {
                    func_694CE0(tmpl->weapons[i], 1);
                }
            }
            for (i = 0; i < 6; i++) {
                if (tmpl->sobi[i] != 0xFFFF && GLB_CheckItemAdd(tmpl->sobi[i]) != 0) {
                    func_694CE0(tmpl->sobi[i], 1);
                }
            }
        }
        break;
    }
    case 0x6C: {
        GlbRec1DA8 *src;
        GlbRec1DA8 *dst;

        func_00560028("CHARAUNIT_COPY %d %d\n", args[0], args[1]);
        src = &GLB_DATA->unk1DA8[args[0]];
        dst = &GLB_DATA->unk1DA8[args[1]];
        *dst = *src;
        break;
    }
    case 0x67: {
        u32 k;
        u8 member;
        u8 top;

        func_00560028("CHANGE_TAIRETSUTOP %d\n", args[0]);
        member = GLB_DATA->unkB89[0];
        if (GLB_DATA->unkB90[member].unk0 != args[0]) {
            k = 1;
            do {
                member = GLB_DATA->unkB89[k];
                if (GLB_DATA->unkB90[member].unk0 == args[0]) {
                    top = GLB_DATA->unkB89[0];
                    GLB_DATA->unkB89[0] = member;
                    GLB_DATA->unkB89[k] = top;
                    break;
                }
                k++;
            } while (k < 6);
        }
        break;
    }
    case 0x6D:
        func_00560028("GET_STOCKUNIT_BODYNO %d %d\n", args[0], args[1]);
        EvtSetHensu((u16)args[1], GLB_DATA->unkBD8[args[0] - 0x41A].unk20[0]);
        break;
    case 0x6E: {
        u32 k;
        u8 member;

        func_00560028("CHECK_PTMEMBER %d %d\n", args[0], args[1]);
        EvtSetHensu((u16)args[1], 0);
        for (k = 0; k < 6; k++) {
            member = GLB_DATA->unkB89[k];
            if (member != 0xFF && GLB_DATA->unkB90[member].unk0 == args[0]) {
                EvtSetHensu((u16)args[1], 1);
                break;
            }
        }
        break;
    }
    case 0x71: {
        FmapPlayerWork *player;

        func_00560028("GET_PLAYERPOS %d %d %d\n", args[0], args[1], args[3]);
        player = FMAP_PlayerWorkGet();
        EvtSetHensu((u16)args[0], (s16)player->pos[0]);
        EvtSetHensu((u16)args[1], (s16)player->pos[1]);
        EvtSetHensu((u16)args[2], (s16)player->pos[2]);
        break;
    }
    case 0x77: {
        s32 count;
        u8 member;
        u8 chara;

        count = 0;
        i = 0;
        func_00560028("GET_CHENGEKANO_MEMBER\n");
        for (; i < 6; i++) {
            member = GLB_DATA->unkB89[i];
            if (member == 0xFF) {
                break;
            }
            chara = GLB_DATA->unkB90[member].unk0;
            if (GLB_DATA->unk1880[chara].unk76 & 1) {
                EvtSetHairetsu(0x5D, count++, chara);
            }
        }
        EvtSetHensu(0x1D, count);
        break;
    }
    case 0x78: {
        s32 count;
        u32 k;
        u8 member;

        count = 0;
        k = 0;
        func_00560028("GET_PTMEMBER\n");
        for (; k < 6; k++) {
            member = GLB_DATA->unkB89[k];
            if (member == 0xFF) {
                break;
            }
            EvtSetHairetsu(0x5D, count++, GLB_DATA->unkB90[member].unk0);
        }
        EvtSetHensu(0x1D, count);
        break;
    }
    case 0x7A:
        func_00560028("GET_CHARATYPE %d %d\n", args[0], args[1]);
        EvtSetHensu((u16)args[1], GLB_DATA->unk1880[args[0]].unkF);
        break;
    case 0x7F:
        func_00560028("MAKE_LFILETER %d \n", args[0]);
        ESEF_LFilterMakeForEventBtl(args[0]);
        break;
    case 0x82: {
        Task *task;
        EvfTaskWork *work;
        s32 slot;

        func_00560028("MS_RELOAD \n");
        FMAP_MsReload();
        EVTM_START_TASK(slot, task, func_0055FF88);
        work = (EvfTaskWork *)((Task *)gEvtFuncInfo[slot].unk0)->state;
        work->unk0 = cmd;
        work->slot = slot;
        break;
    }
    case 0x85: {
        s16 fmapNo;
        s16 areaNo;

        func_00560028("GMAP_SET_FLAG %d \n", args[0]);
        FMAP_getMapAreaNo(args[0], &fmapNo, &areaNo, NULL);
        fmapNo--;
        areaNo--;
        EVTM_SYS->guideIcon |= 1 << fmapNo;
        EVTM_SYS->gmapFlag[fmapNo][areaNo / 32] |= 1 << areaNo;
        break;
    }
    case 0x86: {
        s32 complete;
        s32 k;

        complete = 1;
        func_00560028("MSZUKAN_IS_COMPLETE %d \n", args[0]);
        for (k = 0; k < 0x100; k++) {
            if (EvtGetHairetsu(0x67, k) == 0) {
                complete = 0;
                break;
            }
        }
        if (complete) {
            for (k = 0; k < 0xE; k++) {
                if (EvtGetHairetsu(0x68, k) == 0) {
                    complete = 0;
                    break;
                }
            }
        }
        EvtSetHensu((u16)args[0], complete);
        break;
    }
    default:
        func_00560028("funcNo %d\n", cmd);
        break;
    }
}
