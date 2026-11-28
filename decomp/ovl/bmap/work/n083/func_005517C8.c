#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvMainWork { u8 pad0[2]; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; u8 pad14[0x4C]; s16 unk60; s16 unk62; u32 unk64; } CmmvMainWork;
extern s32 D_00594DB8;
extern s32 D_00596288[];
extern void func_00555500(CmmvMainWork *work);
extern void ESEF_ScreenEffectStop(s32 id);
extern void ESEF_LFilterRemove(void);
extern void func_69F8A0(void);
extern u16 *CMMF_GetSwEffectInfo(void);
extern s32 FMAP_TaskClose(void);
extern void func_00555770(void);
extern void func_00555658(s16 *arg);
extern void func_00551BE0(CmmvMainWork *work);
extern void func_00551BA8(CmmvMainWork *work);
extern void FMAP_MS_close(void);
extern void FMAP_sakiyomi_close(void);
/* code */
/* Closing sequence of the common map main task: stops sounds and effects, runs the exit wipe, closes the field map and deletes the task. */
s32 func_005517C8(CmmvMainWork *work)
{
    s32 i;
    s32 wipe;
    s32 state;

    wipe = 0;
    if (work->mode == 0 || work->mode == 7) {
        wipe = 1;
    }
    switch (work->step) {
    case 0:
        if (*(u8 *)0x01FFFD21 == 0) {
            for (i = 0; i < 2; i++) {
                if (EvtGetHairetsu(0x66, i) == 0 && SWEF_SwEffectState() == 5 && ((s32 *)0x01FFF878)[i] >= 0) {
                    SNDDRV_StopSound(((s32 *)0x01FFF878)[i]);
                }
            }
        }
        if (SWEF_SwEffectState() == 5) {
            SND_StopAllSE();
        }
        func_00555500(work);
        if (wipe && SWEF_SwEffectState() == 5) {
            SWEF_BlurRemove();
        }
        ESEF_ScreenEffectStop(-1);
        func_69F8A0();
        work->step = 1;
        break;
    case 1:
        if (wipe) {
            SWEF_SwEffectBoot(CMMF_GetSwEffectInfo());
        } else {
            SWEF_FadeCancel();
            work->flags &= ~0x00100000;
        }
        work->step = 2;
    case 2:
        if (wipe) {
            state = SWEF_SwEffectState();
            if (state != 4 && (u32)(state - 1) >= 2) {
                break;
            }
            if (FMAP_TaskClose() != 0) {
                break;
            }
            if (SWEF_SwEffectState() != 2) {
                break;
            }
            func_00555770();
            work->unk60 = *(u8 *)0x01FEFF52;
            work->unk62 = 1;
            work->unk64 |= 0xFFC0;
            func_00555658(&work->unk60);
        } else {
            if (SWEF_FadeSync() != 0) {
                break;
            }
            SWEF_BlurRemove();
            func_005556E0();
        }
        ESEF_LFilterRemove();
        ESEF_ScreenEffectStop(0x1B);
        func_00551BE0(work);
        work->step = 3;
        break;
    case 3:
        if (FMAP_TaskClose() != 0) {
            break;
        }
        work->step = 4;
    case 4:
        if (wipe) {
            if (func_005556D0() == 1) {
                break;
            }
            if (SWEF_SwEffectState() < 4) {
                break;
            }
        } else {
            FMAP_MS_close();
        }
        FMAP_sakiyomi_close();
        work->step = 5;
        break;
    case 5:
        if (FMAP_sakiyomi_closeIsEnd() == 0) {
            break;
        }
        func_00551BA8(work);
        work->step = 6;
        break;
    case 6:
        switch (work->mode) {
        case 0:
        case 7:
            *(u8 *)0x01FFF5AE = 5;
            break;
        case 1:
        case 4:
        case 8:
            *(u8 *)0x01FFF5AE = 2;
            break;
        case 2:
        case 5:
        case 9:
            *(u8 *)0x01FFF5AE = 3;
            break;
        case 3:
        case 6:
        case 10:
            *(u8 *)0x01FFF5AE = 4;
            if (D_00594DB8 == 0 && EvtGetHensu(0x22) == 1) {
                if (*(s16 *)0x01FFF870 >= 0) {
                    *(u16 *)0x01FFF872 = *(u16 *)0x01FFF870;
                } else {
                    *(u16 *)0x01FFF872 = *(u16 *)0x01FFF874;
                }
            }
            break;
        case 11:
            *(u8 *)0x01FFF5AE = 0;
            break;
        case 13:
            *(u8 *)0x01FFF5AE = 6;
            break;
        case 12:
            *(u8 *)0x01FFF5AE = 1;
            break;
        }
        SYS_DelDLL(D_00596288, 1);
        SYS_DelTask(CMMV_taskcmain);
        CMMV_taskcmain = NULL;
        break;
    }
    return 1;
}
