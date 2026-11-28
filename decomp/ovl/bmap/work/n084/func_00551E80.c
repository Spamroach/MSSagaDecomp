#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; u8 pad78[4]; s16 unk7C; u8 pad7E[8]; s16 unk86; u8 pad88[4]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
extern s32 D_00594DB8;
extern s32 CMMV_hbgm_plane;
extern s32 EVMF_ResetMsg(s16 msgNo, s32 mode);
extern s16 func_00551580(s32 map, s16 msgNo);
extern void func_00555440(CmmvMainWork *work);
extern void func_00555658(s16 *arg);
extern void FMAP_TaskDispOn(void);
extern void ESEF_LFilterSetDispChunk(s32 chunk);
extern s32 FMAP_TaskWakeup(void);
extern s32 FMAP_TaskSuspend(void);
extern u16 FMAP_GetPlayerTikei(void);
extern s32 SWEF_BlurStop(u32 type);
extern s32 func_005521A8(CmmvMainWork *work);
extern s32 func_00552360(CmmvMainWork *work);
extern void func_00552110(CmmvMainWork *work);
/* code */
/* Main loop step of the map: shows the entry message, wakes the field map up and then polls events every frame. */
s32 func_00551E80(CmmvMainWork *work)
{
    s32 msgNo;

    work->unk68 = 0;
    switch (work->step) {
    case 1:
    show_msg:
        if (EVMF_ResetMsg(work->unk7C, 1) != 0) {
            break;
        }
        goto msg_done;
    case 0:
        if (!(work->flags & 0x400)) {
            msgNo = func_00551580(D_00594DB8, work->unk7C);
            if (msgNo != work->unk7C) {
                work->unk7C = msgNo;
                work->step = 1;
                goto show_msg;
            }
        }
    msg_done:
        work->flags &= ~0x400;
        work->step = 2;
    case 2:
        if (!(work->flags & 0x2800000)) {
            if ((s32)work->flags < 0) {
                func_00555440(work);
            }
            work->flags &= 0x7FFFFFFF;
        }
        if (work->flags & 0x30000000) {
            if (work->flags & 0x20000000) {
                FMAP_TaskDispOn();
                ESEF_LFilterSetDispChunk(1);
            }
            work->flags &= 0xCFFFFFFF;
        }
        work->step = 3;
        break;
    case 3:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        work->step = 4;
    case 4:
        if (work->flags & 0x2800000) {
            work->step = 5;
            break;
        }
        if (FMAP_TaskWakeup() != 2) {
            return 1;
        }
        if (D_00594DB8 != 1 && !(work->unk64 & 1)) {
            work->unk60 = FMAP_GetPlayerTikei();
            work->unk62 = 0;
            work->unk64 |= 0xDF80;
            func_00555658(&work->unk60);
        }
        if (!(work->unk64 & 1)) {
            ((s32 (*)(s32, s32))SWEF_BlurMake)(3, 1);
        }
        work->unk64 |= 1;
        if (work->flags & 2) {
            SNDDRV_StartSound(CMMV_hbgm_plane);
        }
        work->flags &= ~2;
        work->step = 5;
    case 5:
        if (func_005521A8(work) == 1) {
            FMAP_TaskSuspend();
            SWEF_BlurStop(2);
            return 0;
        }
        if (func_00552360(work) == 1) {
            FMAP_TaskSuspend();
            return 1;
        }
        func_00552110(work);
        break;
    }
    return 1;
}
