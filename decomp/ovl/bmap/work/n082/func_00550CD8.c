#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; u8 pad70[4]; s32 unk74; u8 pad78[2]; s16 msgNo; s16 unk7C; s16 bgFileId; s16 sceneFileId; s16 bgReadId; s16 sceneReadId; s16 unk86; u16 loadFlags; u8 pad8A[2]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; } FmapChengInfo;
extern s32 D_00594DB8;
extern s32 D_00596288[];
extern s32 CMMV_hbgm_map;
extern s32 func_00551D68(CmmvMainWork *work);
extern s32 func_00551E10(CmmvMainWork *work);
extern s32 func_00550F18(CmmvMainWork *work, s32 kind);
extern s32 func_00550FF0(CmmvMainWork *work);
extern void SUBGAMEN_LoadStart(void);
extern s32 func_00551390(s32 kind);
extern s32 EVMF_InitMsg(s16 msgNo);
extern s32 func_00551580(s32 map, s32 prevId);
extern s32 EVMF_InitNpcMsg(s16 msgNo);
extern s32 EVMF_IsUseMsg(void);
extern s32 func_00551710(s32 kind);
extern void MEFFECT_Init(void);
extern s32 EVENT_funcM(s32 arg);
extern void LFaceAnimInit(void);
extern void MNMF_MapMenuMsgInit(void);
extern void func_005555B8(void);
extern void func_00555270(FmapChengInfo *info, s32 kind);
extern void FMAP_ChengSet(FmapChengInfo *info);
extern s32 func_00551150(s32 kind, s32 checkFlag);
/* code */
/* Loading task of the field map: loads the DLL, map files, sub game data and messages, then sets up the map. */
s32 func_00550CD8(CmmvMainWork *work)
{
    FmapChengInfo *cheng;

    switch (work->step) {
    case 0:
        SYS_RgstDLL(D_00596288, 1, 0);
        work->bgFileId = -1;
        work->sceneFileId = -1;
        work->bgReadId = -1;
        work->sceneReadId = -1;
        work->loadFlags = 0;
        work->step = 1;
        break;
    case 1:
        if (!SYS_IsReadyDLL(D_00596288, 1)) {
            break;
        }
        work->step = 2;
    case 2:
        func_00551D68(work);
        work->step = 3;
        break;
    case 3:
        if (!func_00551E10(work)) {
            break;
        }
        work->step = 4;
    case 4:
        if (func_00550F18(work, D_00594DB8)) {
            work->step = 5;
        }
        break;
    case 5:
        if (!func_00550FF0(work)) {
            break;
        }
        work->step = 6;
    case 6:
        SUBGAMEN_LoadStart();
        work->step = 7;
        break;
    case 7:
        if (!SUBGAMEN_IsEndLoad()) {
            break;
        }
        work->step = 8;
    case 8:
        work->msgNo = func_00551390(D_00594DB8);
        if (!EVMF_InitMsg(work->msgNo)) {
            break;
        }
        work->step = 9;
    case 9:
        work->unk7C = func_00551580(D_00594DB8, -1);
        if (EVMF_InitNpcMsg(work->unk7C)) {
            work->step = 10;
        }
        break;
    case 10:
        if (!EVMF_IsUseMsg()) {
            break;
        }
        work->step = 11;
    case 11:
        cheng = (FmapChengInfo *)&work->ivent.kind;
        func_00551710(D_00594DB8);
        MEFFECT_Init();
        EvtSet_EvtFunc(EVENT_funcM);
        LFaceAnimInit();
        MNMF_MapMenuMsgInit();
        func_005555B8();
        func_00555270(cheng, D_00594DB8);
        FMAP_ChengSet(cheng);
        EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
        work->flags |= 0x80000000;
        work->flags |= 0x06000000;
        CMMV_hbgm_map = func_00551150(D_00594DB8, 0);
        work->unk0 = 7;
        work->step = 0;
        return 0;
    }
    return 1;
}
