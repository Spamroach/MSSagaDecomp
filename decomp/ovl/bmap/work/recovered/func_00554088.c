#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */

/* code */
/* Map entry sequence: fades in, shows the entry message with blur and sound, then leaves for the destination map. */
s32 func_00554088(CmmvMainWork *work)
{
    f32 blend;
    u32 flags;

    switch (work->step) {
    case 0:
        if (work->flags & 0x80000) {
            work->step = 3;
            goto leave;
        }
        work->unkC = func_005544E0();
        FMAP_TaskDispOn();
        ESEF_LFilterSetDispChunk(1);
        work->flags &= ~0x20000000;
        SWEF_FadeIn(0x30, 1, 0);
        if (D_6C2B18.unkA >= 0) {
            EVMF_SetInsVal(D_6C2B18.unkA, 0);
        }
        EVMF_SetInsVal(D_6C2B18.unk2, 1);
        if (D_6C2B18.unk8 >= 0 && SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1) {
            SNDDRV_ReadAdxData(D_6C2B18.unk8);
        }
        work->step++;
        break;
    case 1:
        if (SWEF_FadeSync() != 0) {
            return 1;
        }
        if (D_6C2B18.unk8 >= 0 && SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1 && SNDDRV_ReadAdxDataEndChk() == 0) {
            break;
        }
        {
            register s32 alternate __asm__("$5") = 0x127A;

            if (EVMF_SetMsg(D_6C2B18.unk0 == 1 ? 0x1279 : alternate) == 1) {
                return 1;
            }
        }
        if (work->unkC < 0) {
            goto jump;
        }
        SWEF_BlurStart(work->unkC);
        if (D_6C2B18.unk8 >= 0) {
            if (SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1) {
                SNDDRV_RegistSndData_USR(D_6C2B18.unk8, 0, 0);
            }
            SNDDRV_StartSound(D_6C2B18.unk8);
        }
        work->unk90 = 8;
        work->step++;
        break;
    case 2:
        if (work->unk90 != 0) {
            work->unk90--;
            break;
        }
        blend = D_002859E8[work->unkC - 9].unk2C + 0.3f;
        if (blend < SWEF_BlurParam_GetBlend()) {
            return 1;
        }
        if (D_6C2B18.unk8 >= 0) {
            SNDDRV_StopSound(D_6C2B18.unk8);
            work->step = 6;
            break;
        }
    jump:
        if (func_00554598(&work->ivent) == 1) {
            work->flags |= 0x40000;
        }
        work->step = 0;
        work->unk0 = 7;
        work->flags |= 0x80000;
        return 0;
    case 3:
    leave:
        if (work->flags & 0x40000) {
            if (EvtGetHensu(0x4D) == 1) {
                EVMF_SetInsVal(D_6C2B18.unk2, 0);
                work->step = 5;
                break;
            }
            func_00555348(&work->ivent);
            EvtSetHensu(0x13, *(u16 *)0x01FFF57A);
            ESEF_ScreenEffectStart(0xB);
            work->flags &= ~0xC0000;
            work->step++;
            break;
        }
        flags = work->flags;
    cancel:
        work->unk0 = 2;
        work->step = 0;
        work->flags = flags & ~0xC0000;
        return 0;
    case 4:
        if (ESEF_ScreenEffectQuery(0xB) != 0) {
            return 1;
        }
        if (work->ivent.kind == D_00594DB8) {
            if (D_00594DBC != *(u16 *)0x01FFF57A) {
                work->flags |= 0x10000;
            }
            work->step = 0;
            work->unk0 = 10;
        } else {
            ESEF_LFilterSetDispChunk(0);
            FMAP_TaskDispOff();
            if (work->ivent.kind == 0) {
                work->mode = 4;
            } else if (work->ivent.kind == 1) {
                work->mode = 5;
            } else {
                work->mode = 6;
            }
            work->step = 0;
            work->unk0 = 1;
        }
        break;
    case 5:
        if (EVMF_SetMsg(D_6C2B18.unk0 == 1 ? 0x1280 : 0x127F) == 1) {
            return 1;
        }
        flags = work->flags;
        goto cancel;
    case 6:
        if (D_6C2B18.unk8 >= 0) {
            if ((u32)(SNDDRV_GetStat(D_6C2B18.unk8) - 1) < 2) {
                return 1;
            }
            if (SNDDRVN_GetPlayFml(D_6C2B18.unk8) == 1) {
                SNDDRV_DelAdxData(D_6C2B18.unk8);
            }
        }
        goto jump;
    }
    return 1;
}
